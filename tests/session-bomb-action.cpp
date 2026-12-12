#include "SessionBombAction.hpp"
#include "SessionDistortion.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner43c4;
StageDistortionGateView *g_StageDistortionGate;
SecondaryActorReferencesView *g_SecondaryActorReferences;
float g_AnimationTimeScale=1;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
SoundManagerQueueView g_SoundManagerQueue;

namespace
{
SessionVmOwner43c4View *owner;
SessionDistortionFields *gate;
SessionReferencesLifetimePrefixView *references;
int calls, selected;
float otherScale=0.5f;
int &DistortionActive()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(owner)+0x51c);
}
void Record(SessionVmOwner43c4View *input,int mode)
{
    assert(input==owner && owner->selectionGate==1);
    assert(owner->firstTime.current==0 && owner->firstTime.previous==-1);
    assert(g_SoundManagerQueue.effects.ids[0]==46);
    ++calls; selected=mode;
}
void Reset()
{
    memset(owner,0,sizeof(*owner)); memset(gate,0,sizeof(*gate));
    memset(references,0,sizeof(*references));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    g_SoundEffectEnqueueDescriptors[46].enqueueValue=7;
    g_SessionHostPrimarySelection=0; g_SessionHostSecondarySelection=0;
    references->position.x=-96.0f;
    calls=0; selected=-1;
}
}

void __fastcall StartSessionBombMode0(SessionVmOwner43c4View *input){Record(input,0);}
int __stdcall StartSessionBombMode1(SessionVmOwner43c4View *input){Record(input,1);return 9;}
int __stdcall StartSessionBombMode2(SessionVmOwner43c4View *input){Record(input,2);return 9;}
int __stdcall StartSessionBombMode3(SessionVmOwner43c4View *input){Record(input,3);return 9;}
int __stdcall StartSessionBombMode4(SessionVmOwner43c4View *input){Record(input,4);return 9;}
int __stdcall StartSessionBombMode5(SessionVmOwner43c4View *input){Record(input,5);return 9;}

int main()
{
    owner=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*owner)));
    gate=static_cast<SessionDistortionFields *>(calloc(1,sizeof(*gate)));
    references=static_cast<SessionReferencesLifetimePrefixView *>(calloc(1,sizeof(*references)));
    assert(owner && gate && references);
    g_SessionOwner43c4=owner;
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(gate);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references);
    for(int mode=0;mode<6;++mode)
    {
        Reset();
        g_SessionHostPrimarySelection=mode/2; g_SessionHostSecondarySelection=mode%2;
        gate->flags=1; gate->time.current=60;
        assert(BeginSessionBombAction()==0 && calls==1 && selected==mode);
        assert(DistortionActive()==1 && owner->firstTime.flags==1 &&
            owner->firstTime.scale==&g_AnimationTimeScale && owner->firstTime.fraction==0);
        assert(g_SoundManagerQueue.effects.counts[0]==1 &&
            g_SoundManagerQueue.effects.pans[0][0]==-500);
        SoundEffectRuntimeView *effects=reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
        assert(effects[46].unknown004==7);
        owner->firstTime.current=12;
        assert(BeginSessionBombAction()==-1 && calls==1 &&
            owner->firstTime.current==12 && g_SoundManagerQueue.effects.counts[0]==1);
    }
    Reset(); gate->flags=1; gate->time.current=59;
    owner->firstTime.flags=5; owner->firstTime.scale=&otherScale;
    owner->firstTime.fraction=20;
    assert(BeginSessionBombAction()==0 && DistortionActive()==0);
    assert(owner->firstTime.flags==5 && owner->firstTime.scale==&otherScale &&
        owner->firstTime.fraction==0);
    Reset(); gate->flags=0; gate->time.current=60;
    assert(BeginSessionBombAction()==0 && DistortionActive()==0);
    Reset(); g_SessionHostPrimarySelection=3;
    assert(BeginSessionBombAction()==0 && !calls && owner->selectionGate==1 &&
        g_SoundManagerQueue.effects.counts[0]==1);
    free(references);free(gate);free(owner);
    return 0;
}
