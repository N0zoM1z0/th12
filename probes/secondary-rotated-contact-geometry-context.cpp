#include "SecondaryRotatedContactGeometry.hpp"

// Preserve the explicit owner and the independent global-owner geometry path.
extern "C" int __stdcall SecondaryRotatedContactGeometryProbe(
    SecondaryActorReferencesView *owner, const CameraVector *position,
    float angle, float width, float length, int centered)
{
    if (centered)
        return ClassifyCenteredSecondaryContact(owner, position, angle, width, length);
    return ClassifyRotatedSecondaryContactGeometry(position, angle, width, length);
}
