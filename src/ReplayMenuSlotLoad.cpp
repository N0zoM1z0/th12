#include "ReplayPauseStates.hpp"
#include "ReplaySessionPreparation.hpp"

// Reviewed native stack owner/filename, RET8. File parsing remains a separate owner.
int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay,const char *filename);

ReplaySessionView *__stdcall LoadReplayMenuSlot(const char *filename)
{
    ReplaySessionView *replay=new ReplaySessionView;
    reinterpret_cast<ReplayPreparationFieldsView *>(replay)->mode=2;
    if(ReadReplayMenuSlot(replay,filename))
    {
        delete replay;
        return 0;
    }
    return replay;
}
