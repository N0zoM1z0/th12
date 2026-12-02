#include "ReplayPauseMenu.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "InputBackend.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
SoundManagerQueueView g_SoundManagerQueue;
InputStateView g_InputState;
float g_AnimationTimeScale;
unsigned int g_RuntimeSceneLoading,g_StageResourceFlags;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner4510,*g_SessionOwner43e4;
extern const char g_ReplayEndMenuPauseCommand[]="Pause";

namespace
{
union OwnerStorage { double alignment;unsigned char bytes[0x2e0]; } owners[2];
struct FileSource { unsigned char unknown[0x6d44];void *file; } sources[2];
struct QueryState { unsigned int unknown,flags; } states[2];
RuntimeSessionUpdateView sessions[2],expectedSessions[2];
unsigned char expectedOwners[2][0x2e0],expectedRuntime[sizeof(g_MainRuntime)];
InputStateView expectedInput;SoundManagerQueueView expectedSound;
float customScales[2]={2.0f,0.5f};
const unsigned int backgroundId=0x10203040u,menuId=0x50607080u;
int cases,pauseOrder,createCalls,bandCalls,lastBand,throwCreation;
bool mutate,throwBand,wantPause;
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
SessionReplayOwnerView *Owner(int i=0){return reinterpret_cast<SessionReplayOwnerView *>(owners[i].bytes);}
SessionReplayOwnerView *Expected(int i=0){return reinterpret_cast<SessionReplayOwnerView *>(expectedOwners[i]);}
ReplayEndMenuFieldsView &Fields(){return *reinterpret_cast<ReplayEndMenuFieldsView *>(owners[0].bytes);}
void Setup()
{
    memset(owners,0xa5,sizeof(owners));memset(sessions,0xa5,sizeof(sessions));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(&g_InputState,0x33,sizeof(g_InputState));
    memset(&g_SoundManagerQueue,0x55,sizeof(g_SoundManagerQueue));
    for(int i=0;i<2;++i)
    {
        Owner(i)->unknown004=0;
        Owner(i)->firstTime.previous=3;Owner(i)->firstTime.current=11;Owner(i)->firstTime.fraction=11;
        Owner(i)->firstTime.scale=&g_AnimationTimeScale;Owner(i)->firstTime.flags=0x21;
        Owner(i)->secondTime.previous=8;Owner(i)->secondTime.current=17;Owner(i)->secondTime.fraction=17;
        Owner(i)->secondTime.scale=&g_AnimationTimeScale;Owner(i)->secondTime.flags=0x41;
        states[i].flags=2;
        sessions[i].updateChain=reinterpret_cast<ChainElement *>(&states[i]);
        sessions[i].time.current=30;At<int>(&sessions[i],0x74)=i?0:1;
    }
    sources[0].file=reinterpret_cast<void *>(0x11110000);sources[1].file=reinterpret_cast<void *>(0x22220000);
    At<void *>(&g_MainRuntime,0x588)=reinterpret_cast<void *>(0x33330000);
    g_SessionOwner4510=Owner(1);g_SessionOwner43e4=&sources[0];
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[0]);
    g_AnimationTimeScale=1;g_RuntimeSceneLoading=0xabcdef01;g_StageResourceFlags=0x20;g_InputState.pressed=0;
    pauseOrder=createCalls=bandCalls=lastBand=throwCreation=0;mutate=throwBand=wantPause=false;
}
void Snapshot()
{
    memcpy(expectedOwners,owners,sizeof(owners));memcpy(expectedSessions,sessions,sizeof(sessions));
    memcpy(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime));expectedInput=g_InputState;expectedSound=g_SoundManagerQueue;
}
void Check()
{
    assert(!memcmp(expectedOwners,owners,sizeof(owners)) && !memcmp(expectedSessions,sessions,sizeof(sessions)));
    assert(!memcmp(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime)) && !memcmp(&expectedInput,&g_InputState,sizeof(g_InputState)));
    assert(!memcmp(&expectedSound,&g_SoundManagerQueue,sizeof(g_SoundManagerQueue)));
}
void ExpectedReset(SceneVmTimer &time)
{
    if(!(time.flags&1u)){time.scale=&g_AnimationTimeScale;time.flags|=1u;}
    time.previous=-1;time.current=0;time.fraction=0;
}
void ExpectedPause(bool completed,bool second)
{
    Expected()->unknown004=1;ExpectedReset(Expected()->firstTime);ExpectedReset(Expected()->secondTime);
    expectedSessions[0].flags|=0x10u;
    ReplayEndMenuFieldsView &fields=*reinterpret_cast<ReplayEndMenuFieldsView *>(expectedOwners[0]);
    if(second){fields.backgroundId.value=backgroundId;fields.animationFile=sources[mutate?1:0].file;}
    if(completed)
    {
        fields.menuId.value=menuId;fields.savedTimeScale=mutate?-0.0f:0.25f;
        fields.savedLoading=mutate?0x55667788u:0xabcdef01u;
    }
}
int Invoke(bool callback)
{
    if(!callback)return Owner()->UpdateReplayMenu();
    ChainElement chain;memset(&chain,0xa5,sizeof(chain));chain.SetCallback(SessionReplayOwnerUpdateCallback);chain.context=Owner();
    return chain.callback(chain.context);
}
void DirectPause(int selector,unsigned int firstFlags,unsigned int secondFlags,bool change,int failure=0)
{
    Setup();At<int>(&sessions[0],0x74)=selector;mutate=change;throwCreation=failure;wantPause=true;
    Owner()->firstTime.flags=firstFlags;Owner()->secondTime.flags=secondFlags;
    Owner()->firstTime.scale=&customScales[0];Owner()->secondTime.scale=&customScales[1];
    g_AnimationTimeScale=0.25f;Snapshot();ExpectedPause(!failure,failure!=1);++cases;
    bool caught=false;try{Owner()->OpenPauseMenu();}catch(const std::bad_alloc &){caught=true;}
    assert(caught==(failure!=0) && createCalls==(failure==1?1:2));
    assert(pauseOrder==(failure==1?1:failure==2?3:7));Check();
    assert(g_AnimationTimeScale==(failure?0.25f:1.0f));
    assert(g_RuntimeSceneLoading==(failure?0xabcdef01u:0));
}
void Mode(unsigned int mode)
{
    Setup();Owner()->unknown004=mode;Snapshot();++cases;
    int band=mode>=1 && mode<=11?1:mode>=12 && mode<=19?2:mode>=20 && mode<=26?3:0;
    if(band){Expected()->unknown004=100+band;Expected()->stateFlags^=0x10u;}
    Expected()->firstTime.previous=11;Expected()->firstTime.current=12;Expected()->firstTime.fraction=12;
    Expected()->secondTime.previous=17;Expected()->secondTime.current=18;Expected()->secondTime.fraction=18;
    assert(Invoke((mode&1)!=0)==1 && bandCalls==(band?1:0) && lastBand==band && !createCalls);Check();
}
void Gate(int kind)
{
    Setup();g_StageResourceFlags=0;g_InputState.pressed=0x100;
    switch(kind)
    {
    case 0:g_StageResourceFlags=0x20;g_SecondaryDialogueSession=0;break;
    case 1:g_InputState.pressed=0;g_SecondaryDialogueSession=0;break;
    case 2:sessions[0].updateChain=0;break;
    case 3:states[0].flags=4;break;
    case 4:sessions[0].time.current=29;break;
    case 5:break;
    case 6:g_InputState.pressed=0;g_MainRuntime.flags=0x10;break;
    case 7:g_InputState.pressed=0;g_MainRuntime.flags=0x20;g_SecondaryDialogueSession=0;break;
    case 8:g_InputState.pressed=0x200;g_SecondaryDialogueSession=0;break;
    case 9:sessions[0].time.current=-1;break;
    case 10:g_StageResourceFlags=0x40;break;
    }
    wantPause=kind==5 || kind==6 || kind==10;g_AnimationTimeScale=wantPause?0.25f:1.0f;
    Snapshot();if(wantPause)ExpectedPause(true,true);
    Expected()->firstTime.previous=wantPause?0:11;Expected()->firstTime.current=wantPause?1:12;Expected()->firstTime.fraction=wantPause?1.0f:12.0f;
    Expected()->secondTime.previous=wantPause?0:17;Expected()->secondTime.current=wantPause?1:18;Expected()->secondTime.fraction=wantPause?1.0f:18.0f;
    ++cases;assert(Invoke((kind&1)!=0)==1 && !bandCalls && createCalls==(wantPause?2:0) && pauseOrder==(wantPause?7:0));Check();
}
void Band(SessionReplayOwnerView *self,int band)
{
    assert(self==Owner() && !pauseOrder && self->firstTime.current==11 && self->secondTime.current==17);
    ++bandCalls;lastBand=band;if(throwBand)throw std::bad_alloc();
    self->unknown004=100+band;self->stateFlags^=0x10u;g_SessionOwner4510=Owner(1);
}
}

AnimationVmId __stdcall CreateReplayMenuAnimation(void *file,int script)
{
    assert(wantPause && Owner()->unknown004==1 && Owner()->firstTime.previous==-1 && Owner()->secondTime.previous==-1);
    assert(sessions[0].flags==(0xa5a5a5a5u|0x10u));++createCalls;
    if(createCalls==1)
    {
        assert(!pauseOrder && script==0x4b && file==reinterpret_cast<void *>(0x33330000));pauseOrder=1;
        if(throwCreation==1)throw std::bad_alloc();return AnimationVmId(backgroundId);
    }
    int selected=At<int>(mutate?static_cast<void *>(&sessions[1]):static_cast<void *>(&sessions[0]),0x74)?0x67:0x66;
    assert(pauseOrder==2 && script==selected && file==sources[mutate?1:0].file && Fields().animationFile==file);pauseOrder=3;
    if(throwCreation==2)throw std::bad_alloc();return AnimationVmId(menuId);
}
void __stdcall PrepareReplayMenuAnimation(AnimationVmId id)
{
    assert(pauseOrder==1 && id.value==backgroundId && Fields().backgroundId.value==backgroundId);pauseOrder=2;
    if(mutate){g_SessionOwner43e4=&sources[1];g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[1]);g_SessionOwner4510=Owner(1);}
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{assert(pauseOrder==3 && id.value==menuId && Fields().menuId.value==menuId && event==3);pauseOrder=4;}
void __cdecl StopSessionSoundEffects(){assert(pauseOrder==4);pauseOrder=5;}
void __stdcall QueueMenuSound(int sound)
{assert(pauseOrder==5 && sound==14);pauseOrder=6;if(mutate){g_AnimationTimeScale=-0.0f;g_RuntimeSceneLoading=0x55667788u;}}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *self,int opcode,int value,const char *text)
{
    assert(pauseOrder==6 && self==&g_SoundManagerQueue && opcode==6 && !value && text==g_ReplayEndMenuPauseCommand && !strcmp(text,"Pause"));
    assert(Fields().savedLoading==0xa5a5a5a5u);pauseOrder=7;
}
void __stdcall UpdateReplayMenuModes1To11(SessionReplayOwnerView *self){Band(self,1);}
void __stdcall UpdateReplayMenuModes12To19(SessionReplayOwnerView *self){Band(self,2);}
void __stdcall UpdateReplayMenuModes20To26(SessionReplayOwnerView *self){Band(self,3);}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    DirectPause(0,0x20,0x40,false);DirectPause(1,0x21,0x40,false);
    DirectPause(-1,0x20,0x41,false);DirectPause(0,0x21,0x41,false);DirectPause(1,0x20,0x40,true);
    DirectPause(1,0x20,0x40,false,1);DirectPause(1,0x20,0x40,false,2);
    for(unsigned int mode=0;mode<=30;++mode)Mode(mode);Mode(0xffffffffu);
    for(int kind=0;kind<=10;++kind)Gate(kind);
    Setup();Owner()->unknown004=1;throwBand=true;Snapshot();bool caught=false;++cases;
    try{Owner()->UpdateReplayMenu();}catch(const std::bad_alloc &){caught=true;}
    assert(caught && bandCalls==1 && lastBand==1);Check();
    Setup();Owner()->unknown004=27;Owner()->firstTime.scale=&Owner()->secondTime.fraction;Owner()->secondTime.scale=&Owner()->firstTime.fraction;Snapshot();++cases;
    Expected()->firstTime.previous=11;Expected()->firstTime.current=28;Expected()->firstTime.fraction=28;
    Expected()->secondTime.previous=17;Expected()->secondTime.current=45;Expected()->secondTime.fraction=45;
    assert(Owner()->UpdateReplayMenu()==1 && !bandCalls && !createCalls);Check();
    printf("Replay pause gate/mode-map/owner/reload/timer/exception protocols passed (%d cases)\n",cases);
    return 0;
}
