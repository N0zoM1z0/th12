#include "TitleAnimationSlotCreation.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationVm.hpp"

void __stdcall CreateTitleAnimationSlot(TitleSceneView *scene, int slot)
{
    AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(slot, 0, 23, 0);
    reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot] = id.value;
}
