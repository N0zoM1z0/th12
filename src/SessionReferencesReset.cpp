#include "SessionReferencesReset.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AnimationVmBindings.hpp"
#include "SecondaryItemPowerPickup.hpp"

void __stdcall UpdateSessionHostLives(void *host,int active,int fragments);

namespace
{
struct ReferenceResetFields
{
    unsigned char unknown000[0xa20];
    unsigned int first,second;
};
struct ReferenceResetSettings
{
    unsigned char unknown000[0x58];
    int lives,fragments;
};
struct PrimaryEmitterState
{
    unsigned int animationId;
    float scale;
};
struct EmitterAnimationPrefix
{
    unsigned char unknown000[0xb8];
    unsigned int firstId;
};
typedef char ReferenceResetLayout[(
    sizeof(ReferenceResetFields)==offsetof(SessionReferencesLifetimePrefixView,state) &&
    offsetof(ReferenceResetSettings,lives)==0x58 &&
    offsetof(ReferenceResetSettings,fragments)==0x5c &&
    sizeof(PrimaryEmitterState)==8 &&
    offsetof(EmitterAnimationPrefix,firstId)==0xb8 &&
    sizeof(EmitterAnimationPrefix)==offsetof(SessionReferenceEmitterStorage,animationId))?1:-1];

// Ordinary StageTimer value assignment; the two contact timers below use the
// distinct established SceneVmTimer::SetFrame operation instead.
__forceinline void SetResetTimerValue(StageTimerView *timer,int frame)
{
    if(!(timer->flags&1u))
    {
        timer->fraction=0.0f;timer->current=0;timer->previous=-999999;
        timer->scale=&g_AnimationTimeScale;timer->flags|=1u;
    }
    timer->current=frame;
    timer->previous=static_cast<int>(static_cast<unsigned int>(frame)-1u);
    timer->fraction=static_cast<float>(frame);
}
}

void __stdcall ClearSessionReferenceEmitterAnimations(SessionReferencesLifetimePrefixView *self)
{
    self->flags&=~8u;
    SessionReferenceEmitterStorage *emitter=self->emitters;
    for(int index=0;index<8;++index,++emitter)
    {
        EmitterAnimationPrefix &fields=*reinterpret_cast<EmitterAnimationPrefix *>(emitter);
        SignalSecondaryAnimationEvent(AnimationVmId(fields.firstId),2);
        SignalSecondaryAnimationEvent(AnimationVmId(emitter->animationId),2);
    }
    self->unknownc418=0;
}

void __cdecl ResetScriptViewerReferences()
{
    SessionReferencesLifetimePrefixView *self=
        reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences);
    self->state=1;
    SetResetTimerValue(&self->timeC420,-1);
    self->contactTime.SetFrame(-1);
    self->secondaryTime.SetFrame(-1);
    self->flags&=~7u;
    ReferenceResetFields &fields=*reinterpret_cast<ReferenceResetFields *>(self);
    fields.first=0;fields.second=0;
    PrimaryEmitterState &primary=*reinterpret_cast<PrimaryEmitterState *>(self->emitters[0].unknown000);
    ReleaseSecondaryAnimation(AnimationVmId(primary.animationId));
    primary.animationId=0;
    ReferenceResetSettings &settings=*reinterpret_cast<ReferenceResetSettings *>(&g_SessionSettings);
    UpdateSessionHostLives(g_SessionOwner43e4,settings.lives,settings.fragments);
    ClearSessionReferenceEmitterAnimations(self);
    RefreshSecondaryReferenceEmitters(reinterpret_cast<SecondaryActorReferencesView *>(self));
    primary.scale=1.0f;
}
