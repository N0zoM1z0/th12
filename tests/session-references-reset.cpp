#include "SessionReferencesReset.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionOwner43e4;
SessionSettingsPrefixView g_SessionSettings;
float g_AnimationTimeScale=1.0f;

namespace
{
struct EmitterFields
{
    unsigned char unknown000[0xb8];
    unsigned int firstId,secondId;
    unsigned char unknown0c0[0xe4-0xc0];
};
SessionReferencesLifetimePrefixView *owners[2],*expected;
SessionHostStorageView *hosts[3];
unsigned char *ownerStorage[2],*expectedStorage,*otherSnapshot;
float oldScale=2.0f;
int calls,uiCalls,releases,refreshes,settingsLives,settingsFragments;
bool mutate,throwRefresh,resetting;
unsigned int expectedIds[16],initialFlags;

unsigned int &Word(SessionReferencesLifetimePrefixView *p,size_t offset)
{return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(p)+offset);}
float &Scale(SessionReferencesLifetimePrefixView *p)
{return *reinterpret_cast<float *>(p->emitters[0].unknown000+4);}
EmitterFields *Emitters(SessionReferencesLifetimePrefixView *p)
{return reinterpret_cast<EmitterFields *>(p->emitters);}
void ExpectedTimers()
{
    StageTimerView *timers[]={&expected->timeC420,&expected->contactTime,&expected->secondaryTime};
    for(int i=0;i<3;++i)
    {
        if(!(timers[i]->flags&1)) {timers[i]->flags|=1;timers[i]->scale=&g_AnimationTimeScale;}
        timers[i]->current=i?0:-1;timers[i]->fraction=i?0.0f:-1.0f;timers[i]->previous=i?-1:-2;
    }
}
void __fastcall UiCallback(AnimationEventVmView *vm,int event)
{
    int host=mutate?1:0;
    assert(uiCalls<8 && vm==reinterpret_cast<AnimationEventVmView *>(&hosts[host]->primaryVms[uiCalls]));
    int active=settingsLives>0?settingsLives:0;
    int wanted=uiCalls<active?2:uiCalls==active?static_cast<short>(settingsFragments+7):3;
    assert(event==wanted && !vm->event);vm->event=777;
    assert(calls==0 && releases==1 && Word(owners[0],0x8258)==0);
    if(mutate)g_SessionOwner43e4=hosts[2];
    ++uiCalls;
}
void Setup(int timers,bool mutations,bool throwing,bool isReset,int lives,int fragments)
{
    for(int i=0;i<2;++i)
    {
        memset(ownerStorage[i],0xa5,sizeof(*owners[i])+32);
        owners[i]=reinterpret_cast<SessionReferencesLifetimePrefixView *>(ownerStorage[i]+16);
    }
    for(int i=0;i<3;++i)
    {
        memset(hosts[i],0,sizeof(*hosts[i]));
        for(int j=0;j<8;++j)hosts[i]->primaryVms[j].callback=UiCallback;
    }
    StageTimerView *times[]={&owners[0]->timeC420,&owners[0]->contactTime,&owners[0]->secondaryTime};
    for(int i=0;i<3;++i)
    {
        times[i]->flags=0x20u|((timers==1 || (timers==2 && i==1))?1u:0u);
        times[i]->scale=&oldScale;times[i]->current=37;times[i]->fraction=37.5f;times[i]->previous=36;
    }
    owners[0]->flags=initialFlags=0x123456ff;owners[0]->unknownc418=0x11223344;
    Word(owners[0],0x8258)=17;Scale(owners[0])=0.25f;
    for(int i=0;i<8;++i)
    {
        Emitters(owners[0])[i].firstId=expectedIds[2*i]=isReset?100+2*i:0;
        Emitters(owners[0])[i].secondId=expectedIds[2*i+1]=isReset?101+2*i:0;
    }
    memcpy(expectedStorage,owners[0],sizeof(*owners[0]));expected=reinterpret_cast<SessionReferencesLifetimePrefixView *>(expectedStorage);
    memcpy(otherSnapshot,owners[1],sizeof(*owners[1]));
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(owners[0]);
    g_SessionOwner43e4=hosts[0];
    memset(&g_SessionSettings,0,sizeof(g_SessionSettings));
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x58)=lives;
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x5c)=fragments;
    calls=uiCalls=releases=refreshes=0;mutate=mutations;throwRefresh=throwing;resetting=isReset;
    settingsLives=mutate?2:lives;settingsFragments=mutate?3:fragments;
}
void Check(bool caught)
{
    assert(calls==16 && uiCalls==(resetting?8:0) && releases==(resetting?1:0) && refreshes==(resetting?1:0));
    assert(caught==throwRefresh);
    expected->flags=(initialFlags&~(resetting?15u:8u))|(mutate?8u:0u);expected->unknownc418=0;
    if(resetting)
    {
        expected->state=1;ExpectedTimers();Word(expected,0xa20)=0;Word(expected,0xa24)=0;
        Word(expected,0x8258)=0;Scale(expected)=caught?3.0f:1.0f;
    }
    assert(!memcmp(owners[0],expected,sizeof(*expected)));
    assert(!memcmp(owners[1],otherSnapshot,sizeof(*owners[1])));
    for(int i=0;i<2;++i)
        for(int j=0;j<16;++j)assert(ownerStorage[i][j]==0xa5 && ownerStorage[i][16+sizeof(*owners[i])+j]==0xa5);
    if(resetting)
    {
        int active=settingsLives>0?settingsLives:0;
        for(int i=0;i<8;++i)
        {
            short wanted=static_cast<short>(i<active?2:i==active?settingsFragments+7:3);
            assert(hosts[mutate?1:0]->primaryVms[i].event==wanted);
        }
    }
}
void ResetCase(int timers,bool mutations,bool throwing,int lives,int fragments)
{
    Setup(timers,mutations,throwing,true,lives,fragments);bool caught=false;
    try {ResetScriptViewerReferences();} catch(int value) {assert(value==19);caught=true;}
    Check(caught);
}
}

void __stdcall ReleaseSecondaryAnimation(AnimationVmId id)
{
    assert(resetting && id.value==17 && !calls && !uiCalls && !refreshes && !releases++);
    assert(owners[0]->state==1 && !(owners[0]->flags&7));
    assert(owners[0]->timeC420.current==-1 && owners[0]->timeC420.fraction==-1.0f && owners[0]->timeC420.previous==-2);
    assert(!owners[0]->contactTime.current && !owners[0]->contactTime.fraction && owners[0]->contactTime.previous==-1);
    assert(!owners[0]->secondaryTime.current && !owners[0]->secondaryTime.fraction && owners[0]->secondaryTime.previous==-1);
    assert(!Word(owners[0],0xa20) && !Word(owners[0],0xa24));
    Word(owners[0],0x8258)=777;
    if(mutate)
    {
        g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(owners[1]);
        g_SessionOwner43e4=hosts[1];
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x58)=settingsLives;
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x5c)=settingsFragments;
    }
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(calls<16 && id.value==expectedIds[calls] && event==2);
    assert(owners[0]->unknownc418==0x11223344 && !refreshes);
    if(!calls)assert(!(owners[0]->flags&8));
    if(mutate)
    {
        if(!calls)
        {
            Emitters(owners[0])[0].secondId=Emitters(expected)[0].secondId=901;expectedIds[1]=901;
            Emitters(owners[0])[1].firstId=Emitters(expected)[1].firstId=902;expectedIds[2]=902;
        }
        if(calls==15) {owners[0]->flags|=8;owners[0]->unknownc418=999;}
    }
    ++calls;
}
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *self)
{
    assert(resetting && self==reinterpret_cast<SecondaryActorReferencesView *>(owners[0]));
    assert(calls==16 && uiCalls==8 && releases==1 && !refreshes++ && !owners[0]->unknownc418);
    assert(Scale(owners[0])==0.25f);
    if(mutate)assert(g_SecondaryActorReferences!=self && g_SessionOwner43e4==hosts[2]);
    Scale(owners[0])=3.0f;
    if(throwRefresh)throw 19;
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<2;++i) {ownerStorage[i]=static_cast<unsigned char *>(malloc(sizeof(SessionReferencesLifetimePrefixView)+32));assert(ownerStorage[i]);}
    expectedStorage=static_cast<unsigned char *>(malloc(sizeof(SessionReferencesLifetimePrefixView)));
    otherSnapshot=static_cast<unsigned char *>(malloc(sizeof(SessionReferencesLifetimePrefixView)));assert(expectedStorage && otherSnapshot);
    for(int i=0;i<3;++i) {hosts[i]=static_cast<SessionHostStorageView *>(malloc(sizeof(SessionHostStorageView)));assert(hosts[i]);}
    ResetCase(0,false,false,1,4);ResetCase(1,false,false,8,6);
    ResetCase(2,true,false,1,4);ResetCase(2,true,true,1,4);ResetCase(0,false,false,-2,-8);
    Setup(0,false,false,false,0,0);ClearSessionReferenceEmitterAnimations(owners[0]);Check(false);
    Setup(0,true,false,false,0,0);ClearSessionReferenceEmitterAnimations(owners[0]);Check(false);
    for(int i=0;i<3;++i)free(hosts[i]);
    for(int i=0;i<2;++i)free(ownerStorage[i]);free(expectedStorage);free(otherSnapshot);
    puts("Reference reset timer/ID/event/host/global-reload/exception protocols passed");
    return 0;
}
