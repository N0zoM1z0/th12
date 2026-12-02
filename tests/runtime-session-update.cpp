#include "RuntimeSessionUpdate.hpp"
#include "ScriptViewerUpdate.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryActorFactory.hpp"
#include "AsciiSceneLifetime.hpp"
#include "InputBackend.hpp"
#include "StageSceneControl.hpp"
#include "SceneTransitionCreation.hpp"
#include "RuntimeSceneOwners.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

MainRuntimeView g_MainRuntime;
SessionSettingsPrefixView g_SessionSettings;
unsigned int g_SessionTransitionValue0,g_SessionTransitionValue1,g_RuntimeSceneLoading,g_StageResourceFlags;
void *g_SessionOwner43e4,*g_SessionOwner4510,*g_SessionOwner44f4,*g_SessionOwner43d4,*g_SessionOwner43c4,*g_SessionOwner4524;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
StageResourceView *g_StagePrimary,*g_StageSecondary;
AsciiSceneView *g_AsciiScene;
ScriptViewerStartupView *g_ScriptViewer;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
InputStateView g_InputState;
float g_AnimationTimeScale=1.0f;

namespace
{
enum Event { HostReset,Activate,RetainedFade,PrimaryFade,HostSignal,FilesReset,ReferencesReset,
    PoolReset,MasterPrepare,NodeRelease,ReplayPrepare,ActorCreate,HostSuspend,Pause4510,
    ReferenceRefresh,MasterPause,DistortionPause,Owner4534Pause,Music,Dummy,AsciiSignal,
    AsciiRelease,WorkerClose,StageDelete,Transition,Score };
std::vector<int> events;
RuntimeSessionUpdateView session;
SessionHostStorageView *hosts[2];
unsigned char replayBytes[sizeof(ReplaySessionView)],asciiBytes[sizeof(AsciiSceneView)];
unsigned char viewerBytes[sizeof(ScriptViewerStartupView)],recordBytes[0x45f4*7];
unsigned char listBytes[2][sizeof(SessionListOwner44f4PrefixView)];
SessionTaskChainsPrefixView owners[9];ChainElement chains[18];
int signalCalls,musicIndex,waitCalls,cases;
bool mutate,mutateNodes,failActor,throwActor,deleteSetsFlag;
StageSceneStorageView *retained;

void Push(int value){events.push_back(value);}
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
RuntimeWorkerView *Worker(){return reinterpret_cast<RuntimeWorkerView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x7f0);}
int &Mode(){return At<int>(&g_MainRuntime,0x558);}
int &RecordedFrames(int index){return At<int>(recordBytes,index*0x45f4+0x594);}
SessionOwnedNodeView *Head(int index)
{return reinterpret_cast<SessionOwnedNodeView *>(listBytes[index]+0x10);}
struct Node
{
    virtual void Unused0(){assert(false);}virtual void Unused1(){assert(false);}
    virtual void Unused2(){assert(false);}virtual void Unused3(){assert(false);}
    virtual void Release();
    SessionOwnedNodeView *previous,*next;
    int number;
};
Node extraNode;
void Node::Release()
{
    Push(NodeRelease);
    if(mutateNodes && number==1)
    {
        previous=Head(1);next=reinterpret_cast<SessionOwnedNodeView *>(&extraNode);
        g_SessionOwner44f4=listBytes[1];
    }
    if(mutateNodes && number==2){previous=Head(0);next=0;}
}
void AddNode(int number)
{
    Node *node=new Node;node->number=number;node->previous=Head(0);
    node->next=Head(0)->next;Head(0)->next=reinterpret_cast<SessionOwnedNodeView *>(node);
    if(node->next)node->next->previous=reinterpret_cast<SessionOwnedNodeView *>(node);
}
void Setup(int phase=1,unsigned int flags=0)
{
    assert(!retained);
    memset(&session,0,sizeof(session));session.flags=flags;
    session.time.current=phase;session.time.previous=phase-1;session.time.fraction=static_cast<float>(phase);
    session.time.scale=&g_AnimationTimeScale;session.time.flags=1;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));Mode()=77;
    memset(&g_SessionSettings,0,sizeof(g_SessionSettings));At<int>(&g_SessionSettings,0x50)=1;At<int>(&g_SessionSettings,0x54)=1;
    memset(&g_InputState,0,sizeof(g_InputState));memset(replayBytes,0,sizeof(replayBytes));
    memset(asciiBytes,0,sizeof(asciiBytes));memset(viewerBytes,0,sizeof(viewerBytes));
    memset(recordBytes,0,sizeof(recordBytes));memset(listBytes,0,sizeof(listBytes));
    memset(chains,0,sizeof(chains));memset(owners,0,sizeof(owners));
    for(int i=0;i<9;++i){owners[i].updateChain=&chains[i*2];owners[i].drawChain=&chains[i*2+1];}
    for(int i=0;i<2;++i){memset(hosts[i],0,sizeof(*hosts[i]));hosts[i]->transitionIds[0]=91+i;}
    g_SessionOwner43e4=hosts[0];g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(&owners[0]);
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(&owners[1]);
    g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(&owners[2]);
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(&owners[3]);
    g_SessionOwner44f4=listBytes[0];g_SessionOwner43d4=&owners[5];g_SessionOwner43c4=&owners[6];g_SessionOwner4524=&owners[7];
    // The intrusive head occupies the list owner's opaque words10..1B.
    At<ChainElement *>(listBytes[0],8)=&chains[8];At<ChainElement *>(listBytes[0],12)=&chains[9];
    g_StagePrimary=0;g_StageSecondary=0;g_ReplaySession=reinterpret_cast<ReplaySessionView *>(replayBytes);
    g_AsciiScene=reinterpret_cast<AsciiSceneView *>(asciiBytes);g_AsciiScene->unknown18fb8=71;
    g_ScriptViewer=reinterpret_cast<ScriptViewerStartupView *>(viewerBytes);At<int>(viewerBytes,0x34)=19;
    g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(recordBytes);
    g_StageResourceFlags=g_RuntimeSceneLoading=0;g_SessionTransitionValue0=7;g_SessionTransitionValue1=8;
    At<unsigned int>(&g_SessionSettings,0x20)=9;
    signalCalls=musicIndex=waitCalls=0;mutate=mutateNodes=failActor=throwActor=deleteSetsFlag=false;events.clear();
}
void Trace(const int *wanted,size_t count)
{assert(events.size()==count);for(size_t i=0;i<count;++i)assert(events[i]==wanted[i]);}
int Run(){++cases;return RuntimeSessionUpdateCallback(&session);}
void Counts(bool recorded=true)
{
    assert(g_SessionTransitionValue0==8 && g_SessionTransitionValue1==9 && At<unsigned int>(&g_SessionSettings,0x20)==10);
    assert(RecordedFrames(3)==(recorded?1:0));
}
void AddRetained(bool marked)
{
    retained=static_cast<StageSceneStorageView *>(::operator new(sizeof(StageSceneStorageView)));
    memset(retained,0,sizeof(*retained));retained->scriptFlags=marked?8:0;
    g_StageSecondary=reinterpret_cast<StageResourceView *>(retained);
}
void DropRetained(){if(retained){::operator delete(retained);retained=0;g_StageSecondary=0;}}
}

void __cdecl ResetSessionHostTimedAnimations(){Push(HostReset);}
void __cdecl ActivateStageSceneStorage(){Push(Activate);}
void __cdecl BeginRetainedStageSceneTransition(){Push(RetainedFade);}
void __cdecl BeginPrimaryStageSceneTransition(){Push(PrimaryFade);if(mutate)g_SessionOwner43e4=hosts[1];}
void __cdecl ResetSessionActorFiles(){Push(FilesReset);assert(!(session.flags&0x800));}
void __cdecl ResetScriptViewerReferences(){Push(ReferencesReset);}
void __cdecl ResetSessionRetainedPool(){Push(PoolReset);}
void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *p){assert(p==g_SecondaryMaster);Push(MasterPrepare);}
void __cdecl PrepareRuntimeSessionReplay(){Push(ReplayPrepare);assert(!g_SessionTransitionValue0 && !g_SessionTransitionValue1);}
SecondaryActorConstructionView *__stdcall CreateSecondaryActor(const char *name,const SecondaryActorCreationParameters *p)
{
    Push(ActorCreate);assert(!strcmp(name,"main"));
    for(size_t i=0;i<sizeof(*p);++i)assert(!reinterpret_cast<const unsigned char *>(p)[i]);
    if(throwActor)throw 23;
    return failActor?0:reinterpret_cast<SecondaryActorConstructionView *>(&owners[0]);
}
void __cdecl SuspendScriptViewerHost(){Push(HostSuspend);}
void __cdecl PauseSessionOwner4510Chains(){Push(Pause4510);if(mutate)g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(&owners[8]);}
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *p)
{
    Push(ReferenceRefresh);int i=mutate?8:0;assert(p==reinterpret_cast<SecondaryActorReferencesView *>(&owners[i]));
    assert(chains[2*i].flags==2 && chains[2*i+1].flags==2);
}
void __cdecl PauseSecondaryMasterChains(){Push(MasterPause);chains[4].flags|=2;chains[5].flags|=2;}
void __cdecl PauseSessionDistortionGateChains(){Push(DistortionPause);}
void __cdecl PauseSessionOwner4534Chains(){Push(Owner4534Pause);if(mutate)At<int>(viewerBytes,0x34)=27;}
int __stdcall PlaySessionMusic(int track,int index){assert(!track);Push(Music);musicIndex=index;return -1;}
int __cdecl QueueSessionDummyMusic(){Push(Dummy);return -1;}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(event==1);++signalCalls;
    if(id.value==71)Push(AsciiSignal);
    else {assert(id.value==static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->transitionIds[0]);Push(HostSignal);}
}
void __cdecl ReleaseAsciiTransition(){Push(AsciiRelease);}
StageSceneStorageView::~StageSceneStorageView()
{
    assert(this==retained);Push(StageDelete);retained=0;g_StageSecondary=0;
    if(deleteSetsFlag)session.flags|=4;
}
void *__stdcall CreateStageTransition(int kind,int duration,int a,int b,int c,int priority)
{assert(kind==5 && duration==60 && !a && !b && !c && priority==59);Push(Transition);return 0;}
void __cdecl UpdateRuntimeSessionScore(){Push(Score);}
extern "C" DWORD WINAPI FixtureWaitForSingleObject(HANDLE,DWORD timeout)
{assert(timeout==200);return waitCalls++?WAIT_OBJECT_0:WAIT_TIMEOUT;}
extern "C" void WINAPI FixtureSleep(DWORD delay){assert(delay==1);}
extern "C" BOOL WINAPI FixtureCloseHandle(HANDLE)
{Push(WorkerClose);if(mutate)g_MainRuntime.flags|=0x2000u;return FALSE;}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<2;++i){hosts[i]=static_cast<SessionHostStorageView *>(malloc(sizeof(*hosts[i])));assert(hosts[i]);}
    Setup();hosts[0]->flags=0x200;hosts[0]->time.current=119;assert(Run()==1 && events.empty() && session.time.current==1);
    Setup();hosts[0]->flags=0x200;hosts[0]->time.current=120;assert(Run()==1);Counts();assert(session.time.current==2);
    for(int protectedMode=0;protectedMode<2;++protectedMode)
    {
        Setup(0,8);mutate=protectedMode!=0;Worker()->thread=reinterpret_cast<HANDLE>(1);
        assert(Run()==1 && Mode()==(protectedMode?2:3) && !Worker()->thread && Worker()->stopRequested==1 && waitCalls==2);
        const int expected[]={HostReset,WorkerClose};Trace(expected,2);assert(g_SessionTransitionValue0==7 && session.time.current==0);
    }
    Setup(0,4);AddRetained(false);mutate=true;assert(Run()==1 && session.flags==(4|0x80|0x800));
    {const int e[]={HostReset,Activate,RetainedFade,PrimaryFade,HostSignal};Trace(e,5);}DropRetained();
    Setup(0);AddNode(1);mutate=true;failActor=true;assert(Run()==1 && session.time.current==1 && musicIndex==27);
    {const int e[]={HostReset,Activate,FilesReset,ReferencesReset,PoolReset,MasterPrepare,NodeRelease,ReplayPrepare,ActorCreate,HostSuspend,Pause4510,ReferenceRefresh,MasterPause,DistortionPause,Owner4534Pause,Music,AsciiSignal,AsciiRelease,Score};Trace(e,19);}
    assert(!Head(0)->next && !chains[0].flags);for(int i=1;i<8;++i)assert(chains[2*i].flags==2 && chains[2*i+1].flags==2);
    assert(g_SessionTransitionValue0==1 && g_SessionTransitionValue1==1);
    Setup(0);throwActor=true;bool caught=false;try{Run();}catch(int value){assert(value==23);caught=true;}assert(caught && events.back()==ActorCreate && session.time.current==0);
    Setup(30,0x800);assert(Run()==1 && session.time.current==1 && session.time.previous==0 && musicIndex==19);
    assert(events[0]==FilesReset && events[events.size()-4]==Dummy && events[events.size()-3]==Music && events.back()==Score);
    Setup(30);assert(Run()==1 && session.time.current==31);{const int e[]={Score};Trace(e,1);}Counts();
    Setup(5);assert(Run()==1 && g_RuntimeSceneLoading==2 && session.time.current==6);Counts();
    Setup();AddRetained(true);deleteSetsFlag=true;assert(Run()==1 && session.flags==(4|0x80) && !retained);{const int e[]={StageDelete};Trace(e,1);}
    Setup(1,4);Worker()->thread=reinterpret_cast<HANDLE>(1);assert(Run()==1 && session.flags==0x84 && Worker()->thread);assert(events.empty());Worker()->thread=0;
    Setup();g_StageResourceFlags=0x20;g_InputState.current=0x10000;assert(Run()==1 && Mode()==77);Counts();
    Setup();g_StageResourceFlags=0x20;g_InputState.current=0x100;assert(Run()==1 && Mode()==4);Counts();
    Setup(3540);g_StageResourceFlags=0x20;assert(Run()==1 && session.time.current==3541);{const int e[]={Transition,Score};Trace(e,2);}
    Setup(3600);g_StageResourceFlags=0x20;g_MainRuntime.flags=0x2000;assert(Run()==1 && Mode()==2 && session.time.current==3601);
    for(unsigned int bit=0x10;bit<=0x40;bit<<=1)
    {
        Setup(1,bit);g_StageResourceFlags=0x20;assert(Run()==3 && Mode()==4 && session.time.current==1 && g_SessionTransitionValue0==7);{const int e[]={Score};Trace(e,1);}
    }
    Setup();At<int>(replayBytes,0x10)=1;assert(Run()==1);Counts(false);
    Setup();RecordedFrames(3)=0x0cdfe5fe;assert(Run()==1 && RecordedFrames(3)==0x0cdfe5ff);
    Setup();RecordedFrames(3)=0x0cdfe5ff;At<unsigned int>(&g_SessionSettings,0x20)=0xffffffffu;assert(Run()==1 && RecordedFrames(3)==0x0cdfe5ff && !At<unsigned int>(&g_SessionSettings,0x20));
    Setup();ClearSessionOwnedNodes();assert(events.empty());
    Setup();AddNode(2);AddNode(1);mutateNodes=true;ClearSessionOwnedNodes();
    assert(events.size()==2 && !Head(0)->next && Head(1)->next==reinterpret_cast<SessionOwnedNodeView *>(&extraNode) && extraNode.previous==Head(1));
    for(int i=0;i<2;++i)free(hosts[i]);
    printf("Runtime session update protocols passed (%d update cases plus empty/mutating node lists)\n",cases);
    return 0;
}
