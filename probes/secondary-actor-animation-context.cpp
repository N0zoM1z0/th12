#include "SecondaryActorAnimation.hpp"

// Actual logical file/script/layer inputs; the by-value ID is copied into the
// caller's destination. This address-anchor diagnostic is never executed.
extern "C" void __stdcall SecondaryActorAnimationProbe(SceneAnimationFileView *file,
    int script, int layer, AnimationVmId *output)
{
    *output = CreateActorAnimationVmId(file, script, layer);
}
