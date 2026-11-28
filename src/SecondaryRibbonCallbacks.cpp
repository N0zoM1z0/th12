#include "SecondaryRibbonCallbacks.hpp"

// Six distinct native descriptor entries. VM removal owns generated storage;
// these actual draw/release/event hooks have no additional behavior.
int __fastcall DrawSecondaryRibbonEffect(SceneAnimationVmView *)
{
    return 0;
}
int __fastcall ReleaseSecondaryRibbonEffect(SceneAnimationVmView *)
{
    return 0;
}
int __fastcall HandleSecondaryRibbonEvent(AnimationEventVmView *, int)
{
    return 0;
}
int __fastcall DrawSecondaryRibbonEmitter(SceneAnimationVmView *)
{
    return 0;
}
int __fastcall ReleaseSecondaryRibbonEmitter(SceneAnimationVmView *)
{
    return 0;
}
int __fastcall HandleSecondaryRibbonEmitterEvent(AnimationEventVmView *, int)
{
    return 0;
}
