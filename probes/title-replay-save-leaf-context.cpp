#include "TitleNameEntry.hpp"
#include "ReplayPauseStates.hpp"

extern "C" int __stdcall TitleReplaySaveLeafProbe(int operation,
    TitleSceneView *scene, ReplaySessionView *replay)
{
    if (operation == 0) return UpdateTitleState15(scene);
    DeleteReplayMenuSlot(replay);
    return 0;
}
