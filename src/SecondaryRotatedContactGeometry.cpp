#include "SecondaryRotatedContactGeometry.hpp"
#include "SecondaryContact.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include <math.h>

namespace
{
struct ReferenceContactExtents
{
    unsigned char unknown000[0x9e4];
    float x, y;
};
typedef char ReferenceContactExtentsLayout[
    (offsetof(ReferenceContactExtents, x) == 0x9e4 &&
     offsetof(ReferenceContactExtents, y) == 0x9e8) ? 1 : -1];

__forceinline void RotateContactPoint(CameraVector &point, const SecondaryContactOwnerView *self,
    const CameraVector *position, float angle)
{
    point.x = self->position.x - position->x;
    point.y = self->position.y - position->y;
    // The native negative-angle and trigonometric results pass through
    // single-precision local storage before the two products.
    __declspec(align(8)) volatile float negativeAngle = -angle;
    float sine = sin(negativeAngle);
    float cosine = cos(negativeAngle);
    float x = point.x;
    point.x = static_cast<float>(static_cast<double>(point.x) * cosine - static_cast<double>(sine) * point.y);
    point.y = static_cast<float>(static_cast<double>(x) * sine + static_cast<double>(point.y) * cosine);
}
}

int __stdcall ClassifyRotatedSecondaryContactGeometry(const CameraVector *position,
    float angle, float width, float length)
{
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    ReferenceContactExtents &extents = *reinterpret_cast<ReferenceContactExtents *>(owner);
    CameraVector point, lower, upper;
    RotateContactPoint(point, self, position, angle);
    upper.x = static_cast<float>(extents.x * 16.0);
    upper.y = static_cast<float>(extents.y * 16.0);
    lower.x = point.x - upper.x;
    lower.y = point.y - upper.y;
    upper.x = point.x + upper.x;
    upper.y = point.y + upper.y;
    // Both rectangles reject ordered separations only. Grazing is reported
    // independently of contact grace, host state or side effects.
    if (length < lower.x || lower.y > width * 0.5 || upper.x < 0.0 || upper.y < -width * 0.5)
        return 0;
    lower.x = point.x - extents.x;
    lower.y = point.y - extents.y;
    upper.x = point.x + extents.x;
    upper.y = point.y + extents.y;
    if (lower.x > length || lower.y > width * 0.5 || upper.x < 0.0 || upper.y < -width * 0.5)
        return 2;
    return 1;
}

int __stdcall ClassifyCenteredSecondaryContact(SecondaryActorReferencesView *owner,
    const CameraVector *position, float angle, float width, float length)
{
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    ReferenceContactExtents &extents = *reinterpret_cast<ReferenceContactExtents *>(owner);
    CameraVector point, lower, upper;
    RotateContactPoint(point, self, position, angle);
    upper.x = static_cast<float>(extents.x * 16.0);
    upper.y = static_cast<float>(extents.y * 16.0);
    lower.x = point.x - upper.x;
    lower.y = point.y - upper.y;
    upper.x = point.x + upper.x;
    upper.y = point.y + upper.y;
    if (lower.x > length * 0.5 || lower.y > width * 0.5 || upper.x < -length * 0.5 || upper.y < -width * 0.5)
        return 0;
    lower.x = point.x - extents.x;
    lower.y = point.y - extents.y;
    upper.x = point.x + extents.x;
    upper.y = point.y + extents.y;
    if (lower.x > length * 0.5 || lower.y > width * 0.5 || upper.x < -length * 0.5 || upper.y < -width * 0.5)
        return 2;
    if (g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
        return 0;
    if (self->state == 2 || self->state == 4 || self->state == 3 || (self->flags & 2))
        return 0;
    if (self->graceTime.current > 0)
        return 0;
    EnterSecondaryContactState(owner);
    return 1;
}
