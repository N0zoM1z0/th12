#include "TitleAnimationSlotLookup.hpp"
#include "AnimationVmScriptLookup.hpp"

// Independent slot, mutable ID and renderer inputs retain the real helpers.
// The original incoming reference for the title wrapper remains open.
extern "C" unsigned int __stdcall TitleAnimationSlotLookupProbe(int kind, TitleSceneView *scene,
    int slot, int script, unsigned int *id, RenderBatchView *renderer)
{
    if (kind == 0) return FindTitleAnimationSlotScript(slot, scene, script).value;
    if (kind == 1) return FindSecondaryAnimationByScript(id, script).value;
    return reinterpret_cast<unsigned int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
}
