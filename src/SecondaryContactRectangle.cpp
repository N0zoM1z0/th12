#include "SecondaryContactClassification.hpp"
#include "SecondaryContactRectangle.hpp"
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
int ClassifySecondaryContactRectangle(const CameraVector *position,
    const SecondaryContactExtent *extent)
{
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    SecondaryContactOwnerView *self = reinterpret_cast<SecondaryContactOwnerView *>(owner);
    SecondaryContactBoxFieldsView *box = reinterpret_cast<SecondaryContactBoxFieldsView *>(owner);
    struct RectangleEdges { float right, bottom, left, top; } edges;
    edges.left = static_cast<float>(position->x - extent->width * 0.5);
    edges.top = static_cast<float>(position->y - extent->height * 0.5);
    edges.right = static_cast<float>(position->x + extent->width * 0.5);
    edges.bottom = static_cast<float>(position->y + extent->height * 0.5);
    // Reject only on an ordered separation. Touching and unordered XY edges
    // do not separate the boxes in the native x87 comparisons.
    if (!(box->minimum.x > edges.right || box->minimum.y > edges.bottom ||
          box->maximum.x < edges.left || box->maximum.y < edges.top))
    {
        if (g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
            return 0;
        if (self->state == 2 || self->state == 4 || self->state == 3) return 0;
        if (self->flags & 2) return 0;
        if (self->graceTime.current <= 0) EnterSecondaryContactState(owner);
        return 1;
    }
    edges.left = static_cast<float>(position->x - 24.0);
    edges.top = static_cast<float>(position->y - 24.0);
    edges.right = static_cast<float>(position->x + 24.0);
    edges.bottom = static_cast<float>(position->y + 24.0);
    if (!(box->minimum.x > edges.right || box->minimum.y > edges.bottom ||
          box->maximum.x < edges.left || box->maximum.y < edges.top))
        return 2;
    return 0;
}
