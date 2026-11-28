#include "SessionDistortion.hpp"
#include "SessionScore.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "SessionHostEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageSceneStorage.hpp"

void __cdecl EndSessionDistortion()
{
    SessionDistortionFields *self = reinterpret_cast<SessionDistortionFields *>(g_StageDistortionGate);
    if (!(self->flags & 1)) return;
    reinterpret_cast<StageSceneStorageView *>(g_StagePrimary)->scriptFlags |= 1;
    SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[0]), 1);
    SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[1]), 1);
    SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[2]), 1);
    self->flags &= ~1u;
    ReleaseSecondaryAnimation(AnimationVmId(self->primaryId));
    self->primaryId = 0;
    self->flags &= ~0x20u;
    ReleaseSecondaryAnimation(AnimationVmId(self->positionId));
    self->positionId = 0;
    if (self->flags & 2)
    {
        reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->AddRawScore(self->rawScore);
        DispatchSessionHostEvent(static_cast<SessionHostStorageView *>(g_SessionOwner43e4),
            0, self->rawScore);
        if (*reinterpret_cast<int *>(g_ReplaySession->unknown010) != 1)
        {
            unsigned char *records = reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace);
            int index = self->index * 0x90;
            SessionDistortionRecord *selected = reinterpret_cast<SessionDistortionRecord *>(records +
                (g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2) * 0x45f4 + index + 0x66c);
            if (selected->clears < 99999) ++selected->clears;
            SessionDistortionRecord *combined = reinterpret_cast<SessionDistortionRecord *>(records + index + 0x1aa24);
            if (combined->clears < 99999) ++combined->clears;
        }
        QueueMenuSound(0x30);
    }
    else
        DispatchSessionHostEvent(static_cast<SessionHostStorageView *>(g_SessionOwner43e4), 1, 0);
}
