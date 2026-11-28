#include "SecondaryContactClassification.hpp"
#include "SecondaryContact.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"

// Axis-aligned sibling of ClassifySecondaryContact (00437980), used by the
// record update for non-circular records. The owner's hit box is the min/max
// pair at 9CCh/9D8h; the near box is a fixed square around the position.
struct SecondaryContactBoxFieldsView
{
    unsigned char unknown000[0x9cc];
    CameraVector minimum, maximum;
};
struct SecondaryContactExtent
{
    float width, height;
};

int ClassifySecondaryContactRectangle(const CameraVector *position,
    const SecondaryContactExtent *extent)
{
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    SecondaryContactBoxFieldsView *box = reinterpret_cast<SecondaryContactBoxFieldsView *>(owner);
    double halfWidth = extent->width * 0.5;
    float left = static_cast<float>(position->x - halfWidth);
    double halfHeight = extent->height * 0.5;
    float top = static_cast<float>(position->y - halfHeight);
    float right = static_cast<float>(position->x + halfWidth);
    float bottom = static_cast<float>(position->y + halfHeight);
    if (right > box->minimum.x && bottom > box->minimum.y &&
        left < box->maximum.x && top < box->maximum.y)
    {
        if (g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
            return 0;
        if (self->state == 2 || self->state == 4 || self->state == 3) return 0;
        if (self->flags & 2) return 0;
        if (self->graceTime.current <= 0) EnterSecondaryContactState(owner);
        return 1;
    }
    left = static_cast<float>(position->x - 24.0);
    top = static_cast<float>(position->y - 24.0);
    right = static_cast<float>(position->x + 24.0);
    bottom = static_cast<float>(position->y + 24.0);
    if (right > box->minimum.x && bottom > box->minimum.y &&
        left < box->maximum.x && top < box->maximum.y)
        return 2;
    return 0;
}
