#include "SecondaryShotBeamUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SessionHostLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
typedef char BeamSoundBufferLayout[(
    offsetof(SoundManagerQueueView, unknown1988) +
    21 * sizeof(SoundEffectRuntimeView) + offsetof(SoundEffectRuntimeView, buffer) == 0x1b80 &&
    offsetof(SessionReferencesLifetimePrefixView, timeC420) +
        offsetof(SceneVmTimer, current) == 0xc424 &&
    offsetof(SessionReferencesLifetimePrefixView, unknownc41c) == 0xc41c) ? 1 : -1];
}

// The real update-table slot supplies ECX owner and EDX shot. The beam
// follows the global reference, including while its release script runs.
int __fastcall UpdateSecondaryBeamShot(SecondaryActorReferencesView *, SecondaryShotView *shot)
{
    SecondaryActorReferencesView *reference = g_SecondaryActorReferences;
    SecondaryShotEmitterView &emitter = SecondaryShotEmitter(reference, shot->descriptor->emitter);
    CameraVector position = {static_cast<float>(emitter.x * (1.0 / 128.0)),
        static_cast<float>(emitter.y * (1.0 / 128.0)), 0.0f};
    shot->motion.position = position;
    if (shot->state == 2) return 0;

    SoundEffectRuntimeView *effects =
        reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
    effects[21].buffer->SetPan(static_cast<LONG>(
        reinterpret_cast<SecondaryReferenceStateView *>(reference)->position.x * 1000.0 / 192.0));
    if (shot->height < 448.0)
        shot->height = static_cast<float>(shot->height + 28.0);
    if (shot->state == 1)
    {
        SessionReferencesLifetimePrefixView *live =
            reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences);
        if (live->timeC420.current < 0 ||
            shot->descriptor->emitter - 1 >= static_cast<int>(live->unknownc41c) ||
            (g_SessionOwner43e4 && static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations) ||
            !g_SecondaryMaster)
        {
            AnimationVmId animation(shot->animationId);
            shot->state = 2;
            SignalSecondaryAnimationEvent(animation, 1);
            SignalSecondaryAnimationEvent(AnimationVmId(shot->auxiliaryAnimationId), 1);
            const SecondaryShotDescriptor *descriptor = shot->descriptor;
            SecondaryShotBeamActive(g_SecondaryActorReferences, descriptor->emitter) = 0;
            RequestSoundEffectStop(21);
        }
    }
    if (!shot->hit && shot->state == 1 && shot->signaled == 1)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(shot->animationId), 3);
        shot->signaled = 0;
    }
    return 0;
}
