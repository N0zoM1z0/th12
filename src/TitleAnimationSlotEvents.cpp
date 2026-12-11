#include "TitleAnimationSlotEvents.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "AnimationVmBindings.hpp"

namespace
{
__forceinline unsigned int &AnimationSlot(TitleSceneView *scene, int slot)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot];
}
}

void __stdcall SignalTitleRootRelatedAnimation(TitleSceneView *scene, int script)
{
    unsigned int &id = AnimationSlot(scene, 0);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!root) id = 0;
    SceneAnimationVmView *vm = FindRelatedAnimationVmByScript(root, script);
    vm->Notify(29);
}

void __stdcall SignalAndExecuteTitleSlotRelatedAnimation(TitleSceneView *scene, int slot,
    int script, short event)
{
    unsigned int &id = AnimationSlot(scene, slot);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!root) id = 0;
    SceneAnimationVmView *vm = FindRelatedAnimationVmByScript(root, script);
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
