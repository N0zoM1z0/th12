#include "SessionDistortion.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AnimationVmBindings.hpp"

// Real inputs remain independent; this linked address-anchor image is not run.
extern "C" void __stdcall SessionDistortionStartProbe(int kind, int index,
    const char *name, int duration, void *file, int script,
    SceneAnimationVmView *vm, int font, const CameraVector *position,
    unsigned int flags, COLORREF foreground, COLORREF shadow,
    unsigned int spacing, RenderBatchView *renderer)
{
    if (kind == 1) { CreateSceneAnimationVmId(file, script, index, position, flags); return; }
    if (kind == 2) { vm->FormatRightAlignedText(foreground, shadow, font, spacing, name, index); return; }
    if (kind == 3) { QueueMenuSound(index); return; }
    if (kind == 4) { FindAnimationVmById(renderer, AnimationVmId(flags)); return; }
    StartSessionDistortion(index, name, duration);
}
