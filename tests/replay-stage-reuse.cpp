#include "ReplayStageReuse.hpp"
#include "ReplayStartup.hpp"
#include "ReplayInputPlayback.hpp"
#include "AnimationVmEvents.hpp"
#include "MainRuntime.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <limits.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ReplaySessionView *g_ReplaySession;
MainRuntimeView g_MainRuntime;
RandomStateView g_TextRandomState;
unsigned int g_StageVariant;
void *g_SessionOwner43e4;
namespace
{
const int OldReset=0x12345678,OldMatch=0x31415926;
template<class T> T &At(void *p,size_t offset){return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
struct SettingsStorage {unsigned char before[16];ReplayStartupSettingsView value;unsigned char after[16];} settings,wantedSettings;
union OwnerStorage {double align;unsigned char bytes[0x2e0];} owners[2],wantedOwners[2];
struct Slot {AnimationEventVmView vm;unsigned char tail[0x4b4-0x498];};
struct Host {unsigned char prefix[0x54b8];Slot slots[4];int cursor;} host,wantedHost;
ReplayStartupStageView stages[8],wantedStages[8];
MainRuntimeView wantedRuntime;RandomStateView wantedRandom;
void *created;int allocations,failExecute,executions,cases;bool tracking,failAllocation,mutateAllocation,mutateAnimation;
ReplaySessionView *Owner(int i){return reinterpret_cast<ReplaySessionView *>(owners[i].bytes);}
ReplayPlaybackCursorView &Cursor(OwnerStorage &o,int stage)
{return reinterpret_cast<ReplayInputPlaybackView *>(o.bytes)->cursors[stage];}
void Setup(int mode)
{
    tracking=false;if(created){free(created);created=0;}
    memset(owners,0xa5,sizeof(owners));memset(&settings,0xa5,sizeof(settings));memset(&host,0xa5,sizeof(host));
    memset(&g_MainRuntime,0xa5,sizeof(g_MainRuntime));At<unsigned int>(&g_MainRuntime,0x564)=0;
    g_TextRandomState.seed=0x9876;g_TextRandomState.unknown02=0x4321;g_TextRandomState.calls=999;
    g_ReplaySession=Owner(0);g_StageVariant=1;g_SessionOwner43e4=&host;host.cursor=0;
    for(int i=0;i<4;++i)host.slots[i].vm.callback=0;
    for(int i=0;i<8;++i)
    {
        memset(&stages[i],0x73+i,sizeof(stages[i]));stages[i].seed=0x1234+i;
        stages[i].power=250;stages[i].lives=-32768;stages[i].lifeFragments=-1;stages[i].bombs=32767;stages[i].bombFragments=-3;
        stages[i].value20=stages[i].value24=stages[i].value28=4;stages[i].extendIndex=21+i;
        Owner(0)->channelBuffers[i]=&stages[i];
        ReplayPlaybackCursorView &cursor=Cursor(owners[0],i);
        cursor.recordStart=reinterpret_cast<ReplayInputRecordView *>(0x100000+0x100*i);cursor.record=0;
        cursor.sampleStart=reinterpret_cast<unsigned char *>(0x200000+0x100*i);cursor.sample=0;
        cursor.header=reinterpret_cast<ReplayPlaybackHeaderView *>(&stages[i]);cursor.index=99;
    }
    At<int>(Owner(0),0x10)=mode;
    settings.value.powerLimit=400;settings.value.step=100;
    settings.value.values.values[0]=99;settings.value.values.values[1]=98;settings.value.values.values[2]=97;
    settings.value.values.count=7;settings.value.values.phase=9;settings.value.values.reset=OldReset;settings.value.values.lastMatch=OldMatch;
    allocations=executions=failExecute=0;failAllocation=mutateAllocation=mutateAnimation=false;
}
void Snapshot()
{
    memcpy(wantedOwners,owners,sizeof(owners));wantedSettings=settings;wantedHost=host;
    memcpy(wantedStages,stages,sizeof(stages));wantedRuntime=g_MainRuntime;wantedRandom=g_TextRandomState;
}
void Check()
{
    assert(!memcmp(owners,wantedOwners,sizeof(owners)) && !memcmp(&settings,&wantedSettings,sizeof(settings)));
    assert(!memcmp(&host,&wantedHost,sizeof(host)) && !memcmp(stages,wantedStages,sizeof(stages)));
    assert(!memcmp(&g_MainRuntime,&wantedRuntime,sizeof(g_MainRuntime)) && !memcmp(&g_TextRandomState,&wantedRandom,sizeof(wantedRandom)));
}
struct QueueCase {int input[3],output[3],count,phase,last;bool positive,rotate;};
const QueueCase queueCases[]={
    {{4,4,4},{4,4,4},3,3,4,true,false},
    {{4,5,6},{4,5,6},3,3,-1,true,false},
    {{4,5,4},{5,4,0},2,4,OldMatch,true,true},
    {{4,5,5},{5,5,0},2,4,OldMatch,true,true},
    {{4,4,5},{4,5,0},2,4,OldMatch,true,true},
    {{0,-1,INT_MIN},{0,0,0},0,0,OldMatch,false,false},
    {{4,0,4},{4,4,0},2,2,OldMatch,true,false},
    {{0,0,INT_MAX},{INT_MAX,0,0},1,1,OldMatch,true,false}
};
void Playback(int which=0,short power=250,int upper=400,int lower=100,int expectedPower=250,bool mutate=false,int failure=0)
{
    Setup(1);const QueueCase &q=queueCases[which];
    stages[1].value20=q.input[0];stages[1].value24=q.input[1];stages[1].value28=q.input[2];stages[1].power=power;
    settings.value.powerLimit=upper;settings.value.step=lower;mutateAnimation=mutate;failExecute=failure;Snapshot();
    ReplayPlaybackCursorView &cursor=Cursor(wantedOwners[0],1);cursor.record=cursor.recordStart;cursor.sample=cursor.sampleStart;cursor.index=-1;
    wantedRandom.seed=stages[1].seed;wantedRandom.calls=0;
    ReplayStartupSettingsView &s=wantedSettings.value;
    s.score=stages[1].score;s.power=expectedPower;s.value38=stages[1].value14;s.lives=stages[1].lives;s.lifeFragments=stages[1].lifeFragments;
    s.adjustment=stages[1].value2c;s.continueCount=stages[1].continueCount;s.extendIndex=stages[1].extendIndex;
    s.bombs=stages[1].bombs;s.bombFragments=stages[1].bombFragments;
    for(int i=0;i<3;++i)s.values.values[i]=failure?q.input[i]:q.output[i];
    s.values.count=failure?3:q.count;s.values.phase=failure?3:q.phase;s.values.lastMatch=failure?OldMatch:q.last;
    s.values.reset=q.positive?0:OldReset;
    if(q.rotate)
    {
        const short events[]={9,7,8};int completed=failure?failure:3;
        for(int i=0;i<completed;++i)wantedHost.slots[i+1].vm.event=events[i];
        if(!failure)wantedHost.cursor=1;
        if(mutate && completed==3)
        {
            if(!failure)s.values.values[0]=99;else s.values.values[1]=99;
            s.values.lastMatch=456;s.values.reset=777;s.extendIndex=888;
        }
    }
    tracking=true;bool caught=false;try{ReuseReplaySessionStage();}catch(int code){assert(code==31);caught=true;}tracking=false;
    assert(caught==(failure!=0));assert(!allocations);Check();
    assert(executions==(q.rotate?(failure?failure:3):0));
    bool changed=mutate && (!failure || failure==3);
    assert(g_ReplaySession==Owner(changed?1:0) && g_StageVariant==(changed?2u:1u));++cases;
}
void Recording(unsigned int flags=0,bool mutate=false,bool throwing=false)
{
    Setup(0);At<unsigned int>(&g_MainRuntime,0x564)=flags;mutateAllocation=mutate;failAllocation=throwing;Snapshot();
    if(mutate){wantedRandom.seed=0x2222;wantedRandom.unknown02=0x3333;wantedRandom.calls=444;At<unsigned int>(&wantedRuntime,0x564)=7;}
    if(!throwing)wantedRandom.calls=0;
    tracking=true;bool caught=false;try{ReuseReplaySessionStage();}catch(int code){assert(code==17);caught=true;}tracking=false;
    assert(caught==throwing && allocations==1);
    if(!throwing)
    {
        int stage=mutate?3:1;reinterpret_cast<ReplaySessionView *>(wantedOwners[0].bytes)->channelBuffers[stage]=created;
        unsigned char expected[0xa0];memset(expected,0,sizeof(expected));
        At<unsigned short>(expected,0)=static_cast<unsigned short>(stage);At<unsigned short>(expected,2)=mutate?0x2222:0x9876;
        At<unsigned int>(expected,0x9c)=(mutate?7u:flags)&1u;
        assert(created && !memcmp(created,expected,sizeof(expected)));
    }
    else assert(!created);
    Check();assert(!executions);assert(g_ReplaySession==Owner(mutate?1:0) && g_StageVariant==(mutate?3u:1u));++cases;
}
void Other(int mode)
{
    Setup(mode);Snapshot();tracking=true;ReuseReplaySessionStage();tracking=false;
    Check();assert(!allocations && !executions && g_ReplaySession==Owner(0) && g_StageVariant==1);++cases;
}
}
SessionSettingsPrefixView *GetReplayStageReuseSettings(){return reinterpret_cast<SessionSettingsPrefixView *>(&settings.value);}
void *operator new(size_t bytes)
{
    if(tracking)
    {
        assert(bytes==0xa0 && !allocations);++allocations;
        if(mutateAllocation){g_ReplaySession=Owner(1);g_StageVariant=3;g_TextRandomState.seed=0x2222;g_TextRandomState.unknown02=0x3333;g_TextRandomState.calls=444;At<unsigned int>(&g_MainRuntime,0x564)=7;}
        if(failAllocation)throw 17;
    }
    void *p=malloc(bytes);if(!p)throw std::bad_alloc();memset(p,0xa5,bytes);if(tracking)created=p;return p;
}
void operator delete(void *p){assert(!tracking);free(p);}
// Explicit interpreter observation boundary. The native producer links actual
// execution and its providers; these tests retain the real queue/rotation.
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    ++executions;AnimationEventVmView *event=reinterpret_cast<AnimationEventVmView *>(vm);
    assert(event==&host.slots[executions].vm && event->event==(executions==1?9:executions==2?7:8));
    assert(settings.value.extendIndex==stages[1].extendIndex);
    if(mutateAnimation && executions==3)
    {settings.value.values.values[1]=99;settings.value.values.lastMatch=456;settings.value.values.reset=777;settings.value.extendIndex=888;g_ReplaySession=Owner(1);g_StageVariant=2;}
    if(executions==failExecute)throw 31;return 0;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Recording();Recording(1);Recording(2);Recording(0xffffffff);Recording(0,true);Recording(0,false,true);Recording(0,true,true);
    for(int i=0;i<8;++i)Playback(i);
    Playback(0,500,400,100,400);Playback(0,50,400,100,100);
    Playback(0,-32768,32767,-32768,-32768);Playback(0,32767,32767,-32768,32767);
    Playback(0,250,100,400,100);Playback(0,50,100,400,400);
    Playback(2,250,400,100,250,true);
    for(int i=1;i<=3;++i)Playback(2,250,400,100,250,false,i);
    Playback(2,250,400,100,250,true,3);
    Other(2);Other(3);Other(-1);Other(INT_MIN);Other(INT_MAX);
    tracking=false;if(created)free(created);
    printf("Replay stage reuse protocols passed (%d cases)\n",cases);return 0;
}
