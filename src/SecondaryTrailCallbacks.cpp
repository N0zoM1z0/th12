#include "SecondaryTrailCallbacks.hpp"

// These are the actual separate three-byte descriptor callbacks at 4105C0
// and 4105D0. VM removal owns the generated allocation independently.
int __fastcall ReleaseSecondaryTrailEffect(SceneAnimationVmView *)
{
    return 0;
}

int __fastcall HandleSecondaryTrailEvent(AnimationEventVmView *,int)
{
    return 0;
}
