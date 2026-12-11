#include "TitleHistoryPage.hpp"
#include "TitleCardPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "StoredCardCategoryCount.hpp"

extern "C" int __stdcall TitleHistoryPageProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int id, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, unsigned char *keys)
{
    switch (operation)
    {
    case 0: return UpdateTitleState10(scene);
    case 1: RefreshTitleCardPage(scene); break;
    case 2: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 3: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 4: return ReadMenuKeyboardSnapshot(keys);
    default: return CountStoredCardCategory(script);
    }
    return 0;
}
