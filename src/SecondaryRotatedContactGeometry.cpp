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

struct ContactPoint
{
    float x, y;
};

__forceinline ContactPoint RotateContactPoint(const SecondaryContactOwnerView *self,
    const CameraVector *position, float angle)
{
    float dx = self->position.x - position->x;
    float dy = self->position.y - position->y;
    float negativeAngle = -angle;
    float sine = sin(negativeAngle);
    float cosine = cos(negativeAngle);
    ContactPoint result;
    result.x = static_cast<float>(static_cast<double>(dx) * cosine - static_cast<double>(sine) * dy);
    result.y = static_cast<float>(static_cast<double>(dx) * sine + static_cast<double>(dy) * cosine);
    return result;
}
}

int __stdcall ClassifyRotatedSecondaryContactGeometry(const CameraVector *position,
    float angle, float width, float length)
{
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    ReferenceContactExtents &extents = *reinterpret_cast<ReferenceContactExtents *>(owner);
    ContactPoint point = RotateContactPoint(self, position, angle);
    float marginX = static_cast<float>(extents.x * 16.0);
    float marginY = static_cast<float>(extents.y * 16.0);
    float lowerX = point.x - marginX, lowerY = point.y - marginY;
    float upperX = point.x + marginX, upperY = point.y + marginY;
    double halfWidth = width * 0.5;
    // Both rectangles reject ordered separations only. Grazing is reported
    // independently of contact grace, host state or side effects.
    if (length < lowerX || lowerY > halfWidth || upperX < 0.0 || upperY < -halfWidth)
        return 0;
    lowerX = point.x - extents.x;
    lowerY = point.y - extents.y;
    upperX = point.x + extents.x;
    upperY = point.y + extents.y;
    if (lowerX > length || lowerY > halfWidth || upperX < 0.0 || upperY < -halfWidth)
        return 2;
    return 1;
}

int __stdcall ClassifyCenteredSecondaryContact(SecondaryActorReferencesView *owner,
    const CameraVector *position, float angle, float width, float length)
{
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    ReferenceContactExtents &extents = *reinterpret_cast<ReferenceContactExtents *>(owner);
    ContactPoint point = RotateContactPoint(self, position, angle);
    float marginX = static_cast<float>(extents.x * 16.0);
    float marginY = static_cast<float>(extents.y * 16.0);
    float lowerX = point.x - marginX, lowerY = point.y - marginY;
    float upperX = point.x + marginX, upperY = point.y + marginY;
    double halfLength = length * 0.5;
    double halfWidth = width * 0.5;
    if (lowerX > halfLength || lowerY > halfWidth || upperX < -halfLength || upperY < -halfWidth)
        return 0;
    lowerX = point.x - extents.x;
    lowerY = point.y - extents.y;
    upperX = point.x + extents.x;
    upperY = point.y + extents.y;
    if (lowerX > halfLength || lowerY > halfWidth || upperX < -halfLength || upperY < -halfWidth)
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
