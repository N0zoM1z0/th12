#include "ReplayTimestamp.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "StageSceneLifecycle.hpp"

__time64_t __stdcall WriteReplayTimestamp(__time64_t *timestamp)
{
    return _time64(timestamp);
}

int __stdcall CaptureReplaySaveTimestamp(int extraSelection)
{
    ReplaySessionView *replay = g_ReplaySession;
    _time64(&static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->timestamp);
    int variant = extraSelection + 7;
    if (!extraSelection)
        variant = static_cast<int>(g_StageVariant);
    static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->variant = variant;
    return 0;
}
