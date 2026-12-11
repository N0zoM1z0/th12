#include "TitleAnimationSlotCreation.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"

void __stdcall CreateTitleAnimationSlot(TitleSceneView *scene, int slot)
{
    AnimationVmId id = CreateSceneAnimationVmId(scene->menuFile, slot, 23, 0, 0);
    reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot] = id.value;
}
