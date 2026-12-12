#include "SecondaryEndingItemPickup.hpp"

#include "SecondaryEndingItemPickup.hpp"

// Independent dynamic inputs until the retained-item worker is reconstructed.
// This link context is for comparison only, not a runnable item update.
extern "C" float __stdcall SecondaryEndingItemPickupProbe(int operation,
    const CameraVector *position, int type)
{
    if (operation == 0) return SecondaryEndingItemAngle(position);
    CollectSecondaryEndingItem(type);
    return 0.0f;
}
