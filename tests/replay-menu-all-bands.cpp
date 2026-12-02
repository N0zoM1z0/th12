#define REPLAY_STATE_ACTUAL_EXIT
#include "replay-menu-state-fixture.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SoundQueue.hpp"

SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner43e4;
unsigned int g_RuntimeSceneLoading;
SoundManagerQueueView g_SoundManagerQueue;
extern const char g_ReplayEndMenuPauseCommand[]="Pause";
extern const char g_ReplayMenuResumeCommand[]="UnPause";

namespace
{
RuntimeSessionUpdateView sessions[2];
ChainElement gates[2];
unsigned char host[0x6d50];
int updates,scenarios;
void Timers(int first,int second)
{
    E().firstTime.previous=first-1;E().firstTime.current=first;E().firstTime.fraction=static_cast<float>(first);
    E().secondTime.previous=second-1;E().secondTime.current=second;E().secondTime.fraction=static_cast<float>(second);
}
void Frame(int frame)
{F().firstTime.previous=4;F().firstTime.current=frame;F().firstTime.fraction=static_cast<float>(frame);}
void SetupDispatcher(unsigned int mode,int frame=10)
{
    Setup(mode,frame);memset(sessions,0,sizeof(sessions));memset(gates,0,sizeof(gates));memset(host,0xa5,sizeof(host));
    F().secondTime.previous=-1;F().secondTime.current=0;F().secondTime.fraction=0;
    F().secondTime.scale=&g_AnimationTimeScale;F().secondTime.flags=1;
    F().savedTimeScale=1.0f;F().savedLoading=123;
    gates[0].flags=2;sessions[0].updateChain=&gates[0];
    sessions[0].flags=2;sessions[0].time.current=30;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[0]);
    g_SessionOwner43e4=host;At<void *>(host,0x6d44)=F().animationFile;
    At<void *>(&g_MainRuntime,0x588)=F().animationFile;
    g_RuntimeSceneLoading=999;g_SessionOwner4510=Self();
    ++scenarios;
}
void Dispatch()
{
    unsigned int mode=F().mode;
    ++updates;assert(Self()->UpdateReplayMenu()==1);
    for(unsigned int i=0;i<sizeof(expected.bytes);++i)
        if(expected.bytes[i]!=owners[0].bytes[i])
        {fprintf(stderr,"scenario %d update %d mode %u owner offset %X: %02X expected %02X\n",scenarios,updates,mode,i,owners[0].bytes[i],expected.bytes[i]);break;}
    Check();
}
void PauseAndRestore()
{
    SetupDispatcher(0,30);g_AnimationTimeScale=0.5f;g_RuntimeSceneLoading=123;g_InputState.pressed=0x100;
    Snapshot();E().mode=1;E().menuId.value=E().backgroundId.value=51;E().savedTimeScale=0.5f;Timers(1,1);
    Dispatch();assert(count==7 && sessions[0].flags==0x12 && g_AnimationTimeScale==1.0f && !g_RuntimeSceneLoading);
    Op(0,'C',0x4b);Op(1,'A',51);Op(2,'C',0x66);Op(3,'E',51,3);Op(4,'s');Op(5,'S',14);Op(6,'Q',6,0);
    g_InputState.pressed=0;
    for(int frame=2;frame<=10;++frame){Snapshot();Timers(frame,frame);Dispatch();assert(count==7 && F().mode==1);}
    Snapshot();E().mode=3;E().first.position.count=4;E().first.position.current=0;E().endMenu=0;Timers(11,11);
    Dispatch();assert(count==8);Op(7,'E',51,7);
    g_InputState.pressed=1;Snapshot();E().first.position.previous=0;E().mode=4;Timers(1,12);
    Dispatch();assert(count==11);Op(8,'S',7);Op(9,'E',51,1);Op(10,'E',51,1);
    Frame(12);g_InputState.pressed=0;Snapshot();E().mode=0;
    E().firstTime.previous=12;E().firstTime.current=12;E().firstTime.fraction=12.5f;
    E().secondTime.previous=12;E().secondTime.current=12;E().secondTime.fraction=12.5f;
    Dispatch();assert(count==13 && sessions[0].flags==2 && g_AnimationTimeScale==0.5f && g_RuntimeSceneLoading==123);
    Op(11,'r');Op(12,'Q',7,0);
}
void MiddleNameToMenu()
{
    SetupDispatcher(12);g_InputState.pressed=1;Snapshot();E().mode=13;Timers(1,1);Dispatch();
    assert(count==2);Op(0,'S',7);Op(1,'E',41,2);
    Frame(10);g_InputState.pressed=0;Snapshot();E().mode=18;Timers(1,2);Dispatch();
    assert(count==5);Op(2,'P');Op(3,'I');Op(4,'B',41);
    Frame(10);g_InputState.pressed=1;Snapshot();E().second.position.previous=0;E().name[0]='A';E().nameLength=1;Timers(11,3);Dispatch();
    assert(count==6);Op(5,'S',7);
    Frame(10);F().second.position.current=90;Snapshot();E().second.position.previous=90;
    int offset=(g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection)*0x45f4+0x1e+g_SecondaryActorDifficulty*10*0x1c;
    memcpy(expectedWorkspaces[0]+offset,"A       ",9);memcpy(expectedWorkspaces[0]+0x1e9c0,"A       ",9);
    E().menuId.value=51;E().mode=14;E().first.position.count=4;E().first.position.current=0;Timers(11,4);Dispatch();
    assert(count==10);Op(6,'C',0x6f);Op(7,'b',51);Op(8,'E',51,3);Op(9,'E',51,7);
}
void FinalFailureCrossBand()
{
    SetupDispatcher(21);initResult=1;Snapshot();E().unknown1f8=1;E().menuId.value=51;E().mode=14;E().first.position.current=0;Timers(1,1);Dispatch();
    assert(count==5);Op(0,'P');Op(1,'I');Op(2,'C',0x6f);Op(3,'E',51,3);Op(4,'E',51,7);
    g_InputState.pressed=1;Snapshot();E().first.position.previous=0;E().mode=19;Timers(1,2);Dispatch();
    assert(count==9);Op(5,'L',51,0x6b);Op(6,'E',0x106b,6);Op(7,'S',7);Op(8,'P');
    Frame(12);g_InputState.pressed=0;Snapshot();E().mode=27;Timers(1,3);Dispatch();
    assert(count==11 && At<int>(&g_MainRuntime,0x558)==14);Op(9,'E',43,1);Op(10,'E',51,1);
}
void FinalNormal(bool completed,unsigned int flags)
{
    SetupDispatcher(20);F().recordingCompleted=completed;g_MainRuntime.flags=flags;g_InputState.pressed=1;
    Snapshot();E().mode=21;Timers(1,1);Dispatch();assert(count==2);
    Frame(10);g_InputState.pressed=0;g_StageResourceFlags=0x10;Snapshot();
    At<int>(expectedWorkspaces[0],BestOffset())=655;E().menuId.value=51;E().mode=22;E().first.position.current=0;Timers(11,2);Dispatch();
    assert(count==6);Op(2,'P');Op(3,'C',completed?0x74:0x75);Op(4,'E',51,3);Op(5,'E',51,7);
    g_InputState.pressed=1;Snapshot();E().first.position.previous=0;E().mode=26;Timers(1,3);Dispatch();
    assert(count==11);Op(6,'L',51,0x6b);Op(7,'E',0x106b,6);Op(8,'S',7);Op(9,'P');Op(10,'S',7);
    Frame(12);g_InputState.pressed=0;Snapshot();E().mode=27;Timers(1,4);Dispatch();
    assert(count==13 && At<int>(&g_MainRuntime,0x558)==((flags&0x2000u)?2:4));
    assert(g_StageVariant==3 && g_NextStageVariant==99 && g_SessionHostAssetTable==g_SessionHostAssetTables[2]);
}
void ExitMutation()
{
    SetupDispatcher(26,12);changeExitEvent=true;exitItem=2;exitCompleted=0;g_MainRuntime.flags=0x2000;
    Snapshot();E().mode=27;E().first.position.current=2;E().menuId.value=61;E().savedTimeScale=0.5f;
    E().firstTime.previous=0;E().firstTime.current=0;E().firstTime.fraction=0.5f;
    E().secondTime.previous=0;E().secondTime.current=0;E().secondTime.fraction=0.5f;
    Dispatch();assert(count==2);Op(0,'E',43,1);Op(1,'E',61,1);
    assert(g_StageVariant==7 && g_NextStageVariant==7 && g_SessionHostAssetTable==g_SessionHostAssetTables[7]);
    assert(At<int>(&g_MainRuntime,0x558)==10 && g_AnimationTimeScale==0.5f && g_SessionOwner4510==owners[1].bytes);
}
void HandlerException(unsigned int mode,int event)
{
    SetupDispatcher(mode);g_InputState.pressed=1;eventFailure=event;Snapshot();
    if(mode==20)E().mode=21;else E().first.position.previous=0;
    ++updates;bool caught=false;try{Self()->UpdateReplayMenu();}catch(int code){assert(code==event);caught=true;}
    assert(caught && count==2);Check();
    if(mode==20){Op(0,'S',7);Op(1,'E',41,2);}else{Op(0,'L',41,0x6b);Op(1,'E',0x106b,6);}
}
void GateNegative(bool missing)
{
    SetupDispatcher(0,30);g_InputState.pressed=0x100;
    if(missing)sessions[0].updateChain=0;else gates[0].flags=0;
    Snapshot();Timers(31,1);Dispatch();
    assert(!count && sessions[0].flags==2 && g_AnimationTimeScale==1.0f && g_RuntimeSceneLoading==999);
}
void Ordinary(unsigned int mode)
{
    SetupDispatcher(mode,30);Snapshot();Timers(31,1);Dispatch();assert(!count);
}
}

// Observed audio/capture boundaries. Actual entry, three bands, exit helper,
// pause restoration, dialogue query, selections and both timers execute.
void __cdecl StopSessionSoundEffects(){Add('s');}
void __cdecl ResumeSessionSoundEffects(){assert(!(sessions[0].flags&0x10u));Add('r');}
void __stdcall PrepareReplayMenuAnimation(AnimationVmId id){Add('A',id.value);}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue,int opcode,int value,const char *text)
{
    assert(queue==&g_SoundManagerQueue && !value && !strcmp(text,opcode==6?"Pause":"UnPause"));Add('Q',opcode,value);
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    PauseAndRestore();MiddleNameToMenu();FinalFailureCrossBand();FinalNormal(false,0);FinalNormal(true,0x2000);
    ExitMutation();GateNegative(false);GateNegative(true);HandlerException(20,2);HandlerException(22,6);Ordinary(0);Ordinary(11);Ordinary(15);Ordinary(27);Ordinary(0xffffffffu);
    Release();printf("Replay all-band dispatcher protocols passed (%d scenarios, %d updates)\n",scenarios,updates);return 0;
}
