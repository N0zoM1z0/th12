#include "ReplayPauseDrawing.hpp"

int __fastcall SessionReplayOwnerDrawCallback(void *context)
{
    return DrawReplayPauseMenu(static_cast<SessionReplayOwnerView *>(context));
}
