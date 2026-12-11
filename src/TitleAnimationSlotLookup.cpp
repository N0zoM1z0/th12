#include "TitleAnimationSlotLookup.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmScriptLookup.hpp"

AnimationVmId __stdcall FindTitleAnimationSlotScript(int slot, TitleSceneView *scene, int script)
{
    unsigned int *ids = reinterpret_cast<unsigned int *>(scene->unknown2c8);
    return FindSecondaryAnimationByScript(&ids[slot], script);
}
