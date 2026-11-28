#include "SessionDistortion.hpp"
#include "SessionScore.hpp"
#include "SessionHostEvents.hpp"
#include "SoundEffectEnqueue.hpp"

// Independent actual service inputs retain their real receiver/event contracts.
// Diagnostic address anchors are not executed.
extern "C" int __stdcall SessionDistortionEndProbe(int kind, SessionScoreView *score,
    int amount, AnimationVmId id, short event, SessionHostStorageView *host,
    int code, RenderBatchView *renderer)
{
    if (kind == 1) { score->AddRawScore(amount); return 0; }
    if (kind == 2) { SignalSecondaryAnimationEvent(id, event); return 0; }
    if (kind == 3) { DispatchSessionHostEvent(host, code, amount); return 0; }
    if (kind == 4) return GetAnimationVmOffset(renderer, id) != 0;
    if (kind == 5) { QueueMenuSound(amount); return 0; }
    EndSessionDistortion();
    return 0;
}
