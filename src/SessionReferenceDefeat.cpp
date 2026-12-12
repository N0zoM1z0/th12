#include "SessionReferenceActive.hpp"
#include "RuntimeSessionStart.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionDistortion.hpp"
#include "AnimationVmEvents.hpp"

void __stdcall UpdateSessionHostLives(void *, int, int);

void __stdcall BeginReferenceDefeatState(SessionReferencesLifetimePrefixView *self)
{
    RuntimeSessionStartSettingsView &settings =
        *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings);
    if (--settings.lives >= 0)
        UpdateSessionHostLives(g_SessionOwner43e4, settings.lives, settings.lifeFragments);
    self->state = 2;
    self->contactTime.SetFrame(-1);
    if (!(self->graceTime.flags & 1))
    {
        self->graceTime.fraction = 0.0f;
        self->graceTime.current = 0;
        self->graceTime.previous = -999999;
        self->graceTime.scale = &g_AnimationTimeScale;
        self->graceTime.flags |= 1;
    }
    self->graceTime.current = 180;
    self->graceTime.previous = 179;
    self->graceTime.fraction = 180.0f;
    reinterpret_cast<SceneAnimationFileView *>(self->file)->BindScript(&self->primaryVm, 0);

    ReferenceActiveEmitter *emitter = reinterpret_cast<ReferenceActiveEmitter *>(
        reinterpret_cast<unsigned char *>(self->emitters) + 8);
    for (int remaining = 8; remaining > 0; --remaining, ++emitter)
    {
        emitter->active = 0;
        SignalSecondaryAnimationEvent(AnimationVmId(emitter->animationId), 1);
        SignalSecondaryAnimationEvent(AnimationVmId(emitter->auxiliaryAnimationId), 1);
    }

    SessionDistortionFields *gate = reinterpret_cast<SessionDistortionFields *>(g_StageDistortionGate);
    self->unknownc41c = 0;
    if (gate->flags & 1)
    {
        if (gate->time.current >= 60)
        {
            gate->rawScore = 0;
            gate->flags &= ~0x22u;
        }
        else if (static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
            gate->flags |= 0x20;
    }
    settings.adjustment -= 1024;
    if (settings.adjustment > 1024) settings.adjustment = 1024;
    else if (settings.adjustment < -1024) settings.adjustment = -1024;
}
