#include "TitleNameEntry.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "ReplayPauseStates.hpp"

extern "C" int __stdcall TitleNameEntryProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int id, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, const char *filename,
    const char *name, ReplaySessionView *replay)
{
    switch (operation)
    {
    case 0: return UpdateTitleState14(scene);
    case 1: return UpdateTitleState15(scene);
    case 2: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 3: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 4: return reinterpret_cast<int>(LoadReplayMenuSlot(filename));
    case 5: DeleteReplayMenuSlot(replay); return 0;
    default: return SaveReplayMenuSlot(filename, name, script);
    }
}
