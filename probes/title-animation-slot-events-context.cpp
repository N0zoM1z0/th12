#include "TitleAnimationSlotEvents.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmRelatedScript.hpp"

// Dynamic renderer and root inputs retain the real independent helper ABIs.
extern "C" int __stdcall TitleAnimationSlotEventsProbe(int kind, TitleSceneView *scene,
    int slot, int script, short event, RenderBatchView *renderer, SceneAnimationVmView *root,
    unsigned int id)
{
    switch (kind)
    {
    case 0: SignalTitleRootRelatedAnimation(scene, script); break;
    case 1: SignalAndExecuteTitleSlotRelatedAnimation(scene, slot, script, event); break;
    case 2: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 3: return reinterpret_cast<int>(FindRelatedAnimationVmByScript(root, script));
    }
    return 0;
}
