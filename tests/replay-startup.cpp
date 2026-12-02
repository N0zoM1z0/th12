#include "ReplayStartup.hpp"
#include "ReplayInputRecording.hpp"
#include "ReplayInputPlayback.hpp"
#include "ReplayPresentation.hpp"
#include "AnimationVmEvents.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <limits.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ReplaySessionView *g_ReplaySession;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
MainRuntimeView g_MainRuntime;
RandomStateView g_TextRandomState;
JoystickBindingsView g_JoystickBindings;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection,g_SecondaryActorDifficulty;
unsigned int g_StageVariant,g_StageResourceFlags;
char g_ReplaySessionFilename[256];
void *g_SessionOwner43e4;
namespace
{
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
struct SettingsStorage {unsigned char before[16];ReplayStartupSettingsView value;unsigned char after[16];} settings,wantedSettings;
union ReplayStorage {double align;unsigned char bytes[sizeof(ReplaySessionView)];} owners[2],wantedOwners[2];
union SessionStorage {double align;unsigned char bytes[0x78];} session,wantedSession;
struct Slot {AnimationEventVmView vm;unsigned char rest[0x4b4-0x498];};
struct AnimationHost {unsigned char before[0x54b8];Slot slots[4];int cursor;} host,wantedHost;
ReplayStartupPayloadView loaded,wantedLoaded;
ReplayStartupStageView stages[8],wantedStages[8];
ReplayLinkView<ReplayInputChunkView> link;
struct Allocation {void *pointer;size_t size;bool deleted;} allocations[24];
int allocationCount,allocationCalls,failAllocation,registrationCalls,failRegistration;
int clearCalls,allocateCalls,readCalls,cursorCtors,cursorDtors,destructors,cases,executions;
int readResult,failService,stageAfterClear,stageAfterAllocate,stageAfterRead,stageAfterRegister,stageOnAllocation;
bool tracking,factory,mutateQueue,throwAnimation,replaceSingleton;
ReplaySessionView *target;int operation;unsigned int expectedCursorStage;
unsigned char beforeRuntime[sizeof(MainRuntimeView)];RandomStateView beforeRandom;
JoystickBindingsView beforeBindings;unsigned int beforeResource;
int beforeSelections[3];
ReplaySessionView *Owner(int i){return reinterpret_cast<ReplaySessionView *>(owners[i].bytes);}
ReplayPreparationFieldsView &Fields(ReplaySessionView *p){return *reinterpret_cast<ReplayPreparationFieldsView *>(p);}
ReplayPlaybackCursorView &Cursor(ReplaySessionView *p,int stage)
{return reinterpret_cast<ReplayInputPlaybackView *>(p)->cursors[stage];}
void Cleanup()
{
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i].pointer);
    allocationCount=allocationCalls=0;g_ReplaySession=0;
}
void Setup(int mode)
{
    Cleanup();memset(owners,0xa5,sizeof(owners));memset(&settings,0xa5,sizeof(settings));
    memset(&session,0xa5,sizeof(session));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&host,0xa5,sizeof(host));host.cursor=0;
    for(int i=0;i<4;++i)host.slots[i].vm.callback=0;
    g_SessionOwner43e4=&host;g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(session.bytes);
    g_StageVariant=1;g_StageResourceFlags=0x10;g_TextRandomState.seed=0x9876;g_TextRandomState.unknown02=0x4567;g_TextRandomState.calls=99;
    memset(&g_JoystickBindings,0x3c,sizeof(g_JoystickBindings));
    g_SessionHostPrimarySelection=2;g_SessionHostSecondarySelection=3;g_SecondaryActorDifficulty=4;
    strcpy(g_ReplaySessionFilename,"fixture.rep");g_ReplaySession=Owner(1);target=Owner(0);operation=mode;
    settings.value.score=0x12345678;settings.value.power=0x1234ffff;settings.value.value38=-17;
    settings.value.values.values[0]=4;settings.value.values.values[1]=5;settings.value.values.values[2]=6;
    settings.value.lives=0x12348000;settings.value.lifeFragments=-3;settings.value.bombs=0x4567ffff;settings.value.bombFragments=0x12340002;
    settings.value.adjustment=-91;settings.value.continueCount=7;settings.value.value9c=101;
    settings.value.powerLimit=400;settings.value.step=100;settings.value.extendIndex=-5;
    memset(&loaded,0x6c,sizeof(loaded));loaded.primarySelection=7;loaded.secondarySelection=8;loaded.difficulty=9;
    for(int i=0;i<8;++i)
    {
        memset(&stages[i],0x73+i,sizeof(stages[i]));stages[i].seed=0x1234+i;
        stages[i].power=250;stages[i].lives=-32768;stages[i].lifeFragments=-1;stages[i].bombs=32767;stages[i].bombFragments=-3;
        stages[i].value20=4;stages[i].value24=4;stages[i].value28=4;stages[i].extendIndex=20+i;
        Owner(0)->channelBuffers[i]=&stages[i];
        ReplayPlaybackCursorView &cursor=Cursor(Owner(0),i);
        cursor.recordStart=reinterpret_cast<ReplayInputRecordView *>(0x100000+0x100*i);cursor.record=0;
        cursor.sampleStart=reinterpret_cast<unsigned char *>(0x200000+0x100*i);cursor.sample=0;
        cursor.header=reinterpret_cast<ReplayPlaybackHeaderView *>(&stages[i]);cursor.index=99;
    }
    Owner(0)->payload=&loaded;Fields(Owner(0)).frameCounter=87;Fields(Owner(0)).completed=19;
    failAllocation=failRegistration=registrationCalls=clearCalls=allocateCalls=readCalls=executions=0;
    failService=readResult=0;stageAfterClear=stageAfterAllocate=stageAfterRead=stageAfterRegister=stageOnAllocation=-1;
    cursorCtors=cursorDtors=destructors=0;factory=mutateQueue=throwAnimation=replaceSingleton=false;tracking=false;
}
void Snapshot()
{
    memcpy(wantedOwners,owners,sizeof(owners));wantedSettings=settings;wantedSession=session;wantedHost=host;
    memcpy(wantedStages,stages,sizeof(stages));memcpy(&wantedLoaded,&loaded,sizeof(loaded));
    memcpy(beforeRuntime,&g_MainRuntime,sizeof(g_MainRuntime));beforeRandom=g_TextRandomState;beforeBindings=g_JoystickBindings;
    beforeResource=g_StageResourceFlags;beforeSelections[0]=g_SessionHostPrimarySelection;beforeSelections[1]=g_SessionHostSecondarySelection;beforeSelections[2]=g_SecondaryActorDifficulty;
}
void Unchanged()
{
    assert(!memcmp(owners,wantedOwners,sizeof(owners)) && !memcmp(&settings,&wantedSettings,sizeof(settings)));
    assert(!memcmp(&session,&wantedSession,sizeof(session)) && !memcmp(&host,&wantedHost,sizeof(host)));
    assert(!memcmp(stages,wantedStages,sizeof(stages)) && !memcmp(&loaded,&wantedLoaded,sizeof(loaded)));
    assert(!memcmp(beforeRuntime,&g_MainRuntime,sizeof(g_MainRuntime)) && !memcmp(&g_JoystickBindings,&beforeBindings,sizeof(beforeBindings)));
    assert(g_StageResourceFlags==beforeResource);
}
void ExpectedChain(ChainElement *element,ChainCallback callback)
{
    ChainElement expected;memset(&expected,0xa5,sizeof(expected));expected.flags=0xa5a5a5a5u&~2u;
    expected.flags|=1;expected.callback=callback;expected.unknown0c=expected.auxiliaryCallback=0;
    expected.priority=0;expected.link.element=element;expected.link.next=expected.link.previous=0;expected.context=target;
    assert(!memcmp(&expected,element,sizeof(expected)));
}
void ExpectedOwnerChain(ReplaySessionView *expected,int successful)
{
    int first=factory?4:3;
    if(successful>0)expected->updateChain=static_cast<ChainElement *>(allocations[first].pointer);
    if(successful>1)expected->auxiliaryChain=static_cast<ChainElement *>(allocations[first+1].pointer);
    if(successful>2)expected->drawChain=static_cast<ChainElement *>(allocations[first+2].pointer);
}
void Record(bool noSession=false,unsigned int runtimeFlags=0,bool create=false,bool mutateStage=false,unsigned int resource=0x10)
{
    Setup(0);factory=create;g_StageResourceFlags=resource;if(mutateStage){stageAfterClear=2;stageAfterAllocate=3;stageOnAllocation=5;stageAfterRegister=4;}if(noSession)g_SecondaryDialogueSession=0;At<unsigned int>(&g_MainRuntime,0x564)=runtimeFlags;
    Snapshot();tracking=true;ReplaySessionView *result=0;
    if(create)result=CreateReplaySession(0);else assert(StartReplaySession(target,0,"unused")==0);
    tracking=false;if(create){assert(result==target);assert(cursorCtors==8);}
    int first=create?1:0;assert(allocationCount==first+6 && clearCalls==1 && allocateCalls==1 && registrationCalls==3 && !readCalls);
    ReplayStorage expected;if(create)memset(&expected,0,sizeof(expected));else expected=wantedOwners[0];
    ReplaySessionView *wanted=reinterpret_cast<ReplaySessionView *>(expected.bytes);Fields(wanted).mode=0;
    wanted->metadata=allocations[first].pointer;wanted->payload=allocations[first+1].pointer;
    wanted->channelBuffers[mutateStage?5:1]=allocations[first+2].pointer;Fields(wanted).currentFrameLink=&link;
    ExpectedOwnerChain(wanted,3);Fields(wanted).activeStage=mutateStage?4:1;Fields(wanted).frameCounter=static_cast<unsigned int>(-1);
    assert(!memcmp(target,&expected,sizeof(expected)));assert(!memcmp(&owners[1],&wantedOwners[1],sizeof(owners[1])));
    if(create)assert(!memcmp(owners,wantedOwners,sizeof(owners)));
    else memcpy(wantedOwners,owners,sizeof(owners));
    unsigned char wantedMetadata[0x24];memset(wantedMetadata,0,sizeof(wantedMetadata));
    At<unsigned int>(wantedMetadata,0)=0x72323174;At<unsigned short>(wantedMetadata,4)=4;At<unsigned int>(wantedMetadata,0x10)=0x100;
    assert(!memcmp(allocations[first].pointer,wantedMetadata,sizeof(wantedMetadata)));
    unsigned char payload[0x70];memset(payload,0,sizeof(payload));
    At<int>(payload,0x5c)=2;At<int>(payload,0x60)=3;At<int>(payload,0x64)=4;payload[0x0a]=static_cast<unsigned char>((resource>>4)&1);
    if(!noSession)memcpy(payload+0x18,session.bytes+0x24,0x3c);At<int>(payload,0x6c)=7;
    assert(!memcmp(allocations[first+1].pointer,payload,sizeof(payload)));
    unsigned char stage[0xa0];memset(stage,0,sizeof(stage));At<unsigned short>(stage,0)=mutateStage?5:1;At<unsigned short>(stage,2)=0x9876;
    const int copies[][2]={{4,0x0c},{0x38,0x14},{0x0c,0x20},{0x10,0x24},{0x14,0x28},{0x8c,0x2c},{0x84,0x38},{0x9c,0x44}};
    const int halves[][2]={{8,0x10},{0x58,0x18},{0x5c,0x1a},{0x60,0x1c},{0x64,0x1e}};
    for(int i=0;i<8;++i)At<int>(stage,copies[i][1])=At<int>(&settings.value,copies[i][0]);
    for(int i=0;i<5;++i)At<unsigned short>(stage,halves[i][1])=static_cast<unsigned short>(At<int>(&settings.value,halves[i][0]));
    for(unsigned int i=0;i<20;++i)At<unsigned int>(stage,0x4c+4*i)=0u-i*0x21522153u;
    At<unsigned int>(stage,0x9c)=runtimeFlags&1;
    assert(!memcmp(allocations[first+2].pointer,stage,sizeof(stage)));
    for(int i=0;i<3;++i)ExpectedChain(static_cast<ChainElement *>(allocations[first+3+i].pointer),i==0?ReplayInputRecordingCallback:i==1?ReplayAuxiliaryUpdateCallback:ReplayFpsDrawCallback);
    assert(g_TextRandomState.seed==0x9876 && g_TextRandomState.unknown02==0x4567 && !g_TextRandomState.calls && g_ReplaySession==target);
    assert(!memcmp(&settings,&wantedSettings,sizeof(settings)) && !memcmp(&session,&wantedSession,sizeof(session)) && !memcmp(stages,wantedStages,sizeof(stages)));
    ++cases;
}
void Playback(short power,int upper,int lower,int expected,bool rotate=false)
{
    Setup(1);stages[1].power=power;settings.value.powerLimit=upper;settings.value.step=lower;
    memset(&settings.value.values,0,sizeof(settings.value.values));settings.value.values.lastMatch=123;
    if(rotate){stages[1].value20=4;stages[1].value24=5;stages[1].value28=4;mutateQueue=true;replaceSingleton=true;}
    Snapshot();tracking=true;assert(StartReplaySession(target,1,"fixture.rep")==0);tracking=false;
    assert(readCalls==1 && registrationCalls==3 && allocationCount==3 && !clearCalls && !allocateCalls);
    ReplaySessionView *wanted=reinterpret_cast<ReplaySessionView *>(wantedOwners[0].bytes);Fields(wanted).mode=1;
    ReplayPlaybackCursorView &cursor=Cursor(wanted,1);cursor.record=cursor.recordStart;cursor.sample=cursor.sampleStart;cursor.index=-1;
    wanted->updateChain=static_cast<ChainElement *>(allocations[0].pointer);wanted->auxiliaryChain=static_cast<ChainElement *>(allocations[1].pointer);wanted->drawChain=static_cast<ChainElement *>(allocations[2].pointer);Fields(wanted).activeStage=static_cast<unsigned int>(-1);
    memcpy(wantedSession.bytes+0x24,&loaded.settings,0x3c);
    wantedSettings.value.score=stages[1].score;wantedSettings.value.power=expected;wantedSettings.value.value38=stages[1].value14;
    wantedSettings.value.lives=stages[1].lives;wantedSettings.value.lifeFragments=stages[1].lifeFragments;wantedSettings.value.bombs=stages[1].bombs;wantedSettings.value.bombFragments=stages[1].bombFragments;
    SessionValueQueueView &queue=wantedSettings.value.values;
    if(rotate)
    {
        queue.values[0]=99;queue.values[1]=4;queue.values[2]=0;queue.count=2;queue.phase=4;queue.lastMatch=456;
        wantedHost.slots[1].vm.event=9;wantedHost.slots[2].vm.event=7;wantedHost.slots[3].vm.event=8;wantedHost.cursor=1;
    }
    else {queue.values[0]=queue.values[1]=queue.values[2]=4;queue.count=queue.phase=3;queue.lastMatch=4;}
    wantedSettings.value.adjustment=stages[1].value2c;wantedSettings.value.continueCount=stages[1].continueCount;wantedSettings.value.extendIndex=stages[rotate?2:1].extendIndex;wantedSettings.value.value9c=stages[1].value44;
    for(int i=0;i<3;++i)ExpectedChain(static_cast<ChainElement *>(allocations[i].pointer),i==0?ReplayInputPlaybackCallback:i==1?ReplayAuxiliaryUpdateCallback:ReplayFpsDrawCallback);
    Unchanged();assert(g_TextRandomState.seed==stages[1].seed && g_TextRandomState.unknown02==0x4567 && !g_TextRandomState.calls);
    assert(g_SessionHostPrimarySelection==7 && g_SessionHostSecondarySelection==8 && g_SecondaryActorDifficulty==9);
    assert(g_ReplaySession==Owner(rotate?1:0) && g_StageVariant==(rotate?2u:1u));++cases;
}
void OtherMode(int mode,int result=0,bool fail=false)
{
    Setup(mode);readResult=result;if(fail)failService=3;Snapshot();tracking=true;
    bool caught=false;int value=0;try{value=StartReplaySession(target,mode,"fixture.rep");}catch(int code){assert(code==103);caught=true;}
    tracking=false;Fields(reinterpret_cast<ReplaySessionView *>(wantedOwners[0].bytes)).mode=mode;
    Unchanged();assert(!memcmp(&g_TextRandomState,&beforeRandom,sizeof(beforeRandom)));
    assert(g_ReplaySession==Owner(mode==1?0:1));assert(caught==fail);if(!caught)assert(value==(result?-1:0));
    assert(readCalls==(mode==1 || mode==2) && !allocationCount && !registrationCalls);++cases;
}
void PlaybackThrow()
{
    Setup(1);memset(&settings.value.values,0,sizeof(settings.value.values));settings.value.values.lastMatch=123;
    stages[1].value24=5;throwAnimation=true;Snapshot();tracking=true;
    bool caught=false;try{StartReplaySession(target,1,"fixture.rep");}catch(int code){assert(code==401);caught=true;}
    tracking=false;assert(caught && !registrationCalls && !allocationCount && executions==1);
    ReplaySessionView *wanted=reinterpret_cast<ReplaySessionView *>(wantedOwners[0].bytes);Fields(wanted).mode=1;
    ReplayPlaybackCursorView &cursor=Cursor(wanted,1);cursor.record=cursor.recordStart;cursor.sample=cursor.sampleStart;cursor.index=-1;
    memcpy(wantedSession.bytes+0x24,&loaded.settings,0x3c);
    wantedSettings.value.score=stages[1].score;wantedSettings.value.power=250;wantedSettings.value.value38=stages[1].value14;
    wantedSettings.value.lives=stages[1].lives;wantedSettings.value.lifeFragments=stages[1].lifeFragments;
    wantedSettings.value.bombs=stages[1].bombs;wantedSettings.value.bombFragments=stages[1].bombFragments;
    SessionValueQueueView &queue=wantedSettings.value.values;
    queue.values[0]=4;queue.values[1]=5;queue.values[2]=4;queue.count=queue.phase=3;
    wantedHost.slots[1].vm.event=9;Unchanged();
    assert(g_ReplaySession==target && g_TextRandomState.seed==stages[1].seed && !g_TextRandomState.calls);++cases;
}
void Prefix(int allocation,int registration,int service)
{
    Setup(0);failAllocation=allocation;failRegistration=registration;failService=service;Snapshot();tracking=true;
    bool caught=false;try{StartReplaySession(target,0,"unused");}catch(int){caught=true;}tracking=false;assert(caught);
    ReplaySessionView *expected=reinterpret_cast<ReplaySessionView *>(wantedOwners[0].bytes);Fields(expected).mode=0;
    if(service!=1 && service!=2)Fields(expected).currentFrameLink=&link;
    if(allocation>1 || registration)expected->metadata=allocations[0].pointer;
    if(allocation>2 || registration)expected->payload=allocations[1].pointer;
    if(allocation>3 || registration)expected->channelBuffers[1]=allocations[2].pointer;
    int successful=registration?registration-1:allocation>4?allocation-4:0;
    ExpectedOwnerChain(expected,successful);
    assert(!memcmp(owners,wantedOwners,sizeof(owners)));assert(g_ReplaySession==target);
    assert(!memcmp(&settings,&wantedSettings,sizeof(settings)) && !memcmp(&session,&wantedSession,sizeof(session)));
    assert(Fields(target).frameCounter==87 && Fields(target).completed==19);++cases;
}
void Factory(int mode,int result,bool throwing)
{
    Setup(mode);factory=true;readResult=result;if(throwing)failService=3;Snapshot();tracking=true;
    ReplaySessionView *returned=0;bool caught=false;try{returned=CreateReplaySession(mode);}catch(int code){assert(code==103);caught=true;}
    tracking=false;assert(caught==throwing && cursorCtors==8 && allocationCount==1);
    if(throwing){assert(!destructors && !cursorDtors && !allocations[0].deleted && g_ReplaySession==target);}
    else if(result){assert(!returned && destructors==1 && cursorDtors==8 && allocations[0].deleted && !g_ReplaySession);}
    else {assert(returned==target && !destructors && !cursorDtors && !allocations[0].deleted);}
    assert(!memcmp(owners,wantedOwners,sizeof(owners)));++cases;
}
}
SessionSettingsPrefixView *GetReplayStartupSettings(){return reinterpret_cast<SessionSettingsPrefixView *>(&settings.value);}
void *operator new(size_t size)
{
    if(tracking)
    {
        ++allocationCalls;if(allocationCalls==failAllocation)throw 201;
        assert(allocationCount<24);
    }
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    if(tracking)
    {
        allocations[allocationCount].pointer=p;allocations[allocationCount].size=size;allocations[allocationCount++].deleted=false;
        if(size==0xa0 && stageOnAllocation>=0)g_StageVariant=stageOnAllocation;
        if(factory && size==sizeof(ReplaySessionView)){target=static_cast<ReplaySessionView *>(p);assert(allocationCount==1);}
    }
    return p;
}
void operator delete(void *p)
{
    if(!p)return;for(int i=0;i<allocationCount;++i)if(allocations[i].pointer==p){assert(!allocations[i].deleted);allocations[i].deleted=true;return;}
    free(p);
}
// Explicit input, file, registration and lifetime observation boundaries.
ReplayFrameCursorView::ReplayFrameCursorView(){++cursorCtors;memset(this,0,sizeof(*this));}
ReplayFrameCursorView::~ReplayFrameCursorView(){++cursorDtors;}
ReplaySessionView::~ReplaySessionView(){++destructors;if(g_ReplaySession==this)g_ReplaySession=0;}
void ReplaySessionView::ClearInputChannel(int index)
{
    assert(this==target && g_ReplaySession==target && index==1);++clearCalls;
    if(failService==1)throw 101;if(stageAfterClear>=0)g_StageVariant=stageAfterClear;
}
ReplayLinkView<ReplayInputChunkView> *ReplaySessionView::AllocateInputChunk(int index)
{
    assert(this==target && g_ReplaySession==target && index==(stageAfterClear>=0?stageAfterClear:1));++allocateCalls;
    if(failService==2)throw 102;if(stageAfterAllocate>=0)g_StageVariant=stageAfterAllocate;return &link;
}
int __stdcall ReadReplayMenuSlot(ReplaySessionView *self,const char *filename)
{
    assert(self==target && !strcmp(filename,"fixture.rep"));assert(g_ReplaySession==Owner(operation==2?1:0) || (factory && g_ReplaySession==target));++readCalls;
    if(failService==3)throw 103;if(stageAfterRead>=0)g_StageVariant=stageAfterRead;return readResult;
}
int Register(ChainElement *element,int priority,bool draw)
{
    ++registrationCalls;assert(element->context==target && g_ReplaySession==(replaceSingleton?Owner(1):target));
    ChainCallback callback=registrationCalls==1?(operation==0?ReplayInputRecordingCallback:ReplayInputPlaybackCallback):registrationCalls==2?ReplayAuxiliaryUpdateCallback:ReplayFpsDrawCallback;
    ExpectedChain(element,callback);assert(priority==(registrationCalls==1?11:registrationCalls==2?28:58));assert(draw==(registrationCalls==3));
    if(registrationCalls==1)assert(target->updateChain==(factory?0:Owner(1)->updateChain));
    if(registrationCalls==2)assert(target->auxiliaryChain==(factory?0:Owner(1)->auxiliaryChain));
    if(registrationCalls==3)assert(target->drawChain==(factory?0:Owner(1)->drawChain));
    if(failRegistration==registrationCalls)throw 301;if(stageAfterRegister>=0)g_StageVariant=stageAfterRegister;return -7;
}
int __stdcall AddToUpdateChain(ChainElement *element,int priority){return Register(element,priority,false);}
int __stdcall AddToDrawChain(ChainElement *element,int priority){return Register(element,priority,true);}
int __fastcall ReplayInputRecordingCallback(void *){assert(false);return 1;}
int __fastcall ReplayInputPlaybackCallback(void *){assert(false);return 1;}
int __fastcall ReplayAuxiliaryUpdateCallback(void *){assert(false);return 1;}
int __fastcall ReplayFpsDrawCallback(void *){assert(false);return 1;}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    ++executions;AnimationEventVmView *event=reinterpret_cast<AnimationEventVmView *>(vm);
    assert(event==&host.slots[executions].vm && event->event==(executions==1?9:executions==2?7:8));
    if(mutateQueue && executions==3){settings.value.values.values[1]=99;settings.value.values.lastMatch=456;g_StageVariant=2;if(replaceSingleton)g_ReplaySession=Owner(1);}
    if(throwAnimation)throw 401;return 0;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Record();Record(true);Record(false,1);Record(false,2);Record(false,0,true);Record(false,0,false,true);Record(false,0,false,false,0);
    Playback(250,400,100,250);Playback(500,400,100,400);Playback(50,400,100,100);
    Playback(-32768,32767,-32768,-32768);Playback(32767,32767,-32768,32767);
    Playback(250,100,400,100);Playback(50,100,400,400);Playback(250,400,100,250,true);
    PlaybackThrow();
    OtherMode(2);OtherMode(2,-1);OtherMode(2,7);OtherMode(2,0,true);OtherMode(1,-1);OtherMode(1,7);OtherMode(1,0,true);
    OtherMode(-1);OtherMode(3);OtherMode(INT_MIN);OtherMode(INT_MAX);
    for(int i=1;i<=6;++i)Prefix(i,0,0);for(int i=1;i<=3;++i)Prefix(0,i,0);Prefix(0,0,1);Prefix(0,0,2);
    Factory(1,-1,false);Factory(1,0,true);Factory(3,0,false);
    Cleanup();printf("Replay startup protocols passed (%d cases)\n",cases);return 0;
}
