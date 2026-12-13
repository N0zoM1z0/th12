#include "RuntimeSessionScore.hpp"
#include "SessionHostEvents.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner43e4;
unsigned int g_StageResourceFlags;
extern const int g_SessionExtendThresholds[]={100,200,300,400,500,600,700,800};
extern const int g_SessionExtraExtendThresholds[]={50,150,250,350,450,550,650,750};

namespace
{
struct SettingsStorage
{
    unsigned char before[16];RuntimeSessionScoreSettingsView value;unsigned char after[16];
} storage;
RuntimeSessionScoreSettingsView expectedSettings;
SessionHostStorageView *hosts[3];unsigned char *raw[3],*expectedHosts[3];
int uiCalls,sounds,dispatches,cases,uiOwner,expectedActive,expectedFragments;
bool mutate;

template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
RuntimeSessionScoreHostView &Display(int i)
{return *reinterpret_cast<RuntimeSessionScoreHostView *>(hosts[i]);}
void __fastcall UiCallback(AnimationEventVmView *vm,int event)
{
    assert(uiCalls<8 && vm==reinterpret_cast<AnimationEventVmView *>(&hosts[uiOwner]->primaryVms[uiCalls]));
    int wanted=uiCalls<expectedActive?2:uiCalls==expectedActive?expectedFragments+7:3;
    assert(event==wanted && !vm->event);vm->event=777;
    if(mutate && !uiCalls)
    {
        storage.value.continueCount=17;storage.value.extendIndex=6;
        At<int>(&storage.value,0x58)=1;At<int>(&storage.value,0x5c)=5;
        g_SessionOwner43e4=hosts[1];
    }
    ++uiCalls;
}
void Setup(int target,int shown,int step,int difficulty=0,int index=0,unsigned int flags=0x20)
{
    memset(&storage,0xa5,sizeof(storage));storage.value.highScore=INT_MAX;storage.value.score=target;
    storage.value.difficulty=difficulty;storage.value.continueCount=2;storage.value.highScoreContinueCount=7;storage.value.extendIndex=index;
    At<int>(&storage.value,0x58)=2;At<int>(&storage.value,0x5c)=4;
    for(int i=0;i<3;++i)
    {
        memset(raw[i],0xa5,sizeof(*hosts[i])+32);hosts[i]=reinterpret_cast<SessionHostStorageView *>(raw[i]+16);
        for(int j=0;j<8;++j){hosts[i]->primaryVms[j].callback=UiCallback;hosts[i]->primaryVms[j].event=0;}
        hosts[i]->flags=flags;Display(i).score=i?777:shown;Display(i).step=i?888:step;
        memcpy(expectedHosts[i],hosts[i],sizeof(*hosts[i]));
    }
    expectedSettings=storage.value;g_SessionOwner43e4=hosts[0];g_StageResourceFlags=0x400;
    uiCalls=sounds=dispatches=0;mutate=false;uiOwner=0;expectedActive=3;expectedFragments=4;
}
void ExpectDisplay(int shown,int step)
{
    RuntimeSessionScoreHostView &expected=*reinterpret_cast<RuntimeSessionScoreHostView *>(expectedHosts[0]);
    expected.score=shown;expected.step=step;
}
void ExpectUi()
{
    for(int i=0;i<8;++i)
    {
        SceneAnimationVmView &vm=reinterpret_cast<SessionHostStorageView *>(expectedHosts[uiOwner])->primaryVms[i];
        vm.event=static_cast<short>(i<expectedActive?2:i==expectedActive?expectedFragments+7:3);
    }
}
void Check(unsigned int flags=0x400)
{
    assert(!memcmp(&storage.value,&expectedSettings,sizeof(expectedSettings)) && g_StageResourceFlags==flags);
    for(int i=0;i<3;++i)
    {
        assert(!memcmp(hosts[i],expectedHosts[i],sizeof(*hosts[i])));
        for(int j=0;j<16;++j)assert(raw[i][j]==0xa5 && raw[i][16+sizeof(*hosts[i])+j]==0xa5);
    }
    for(int j=0;j<16;++j)assert(storage.before[j]==0xa5 && storage.after[j]==0xa5);
}
void Run(){++cases;UpdateRuntimeSessionScore();}
struct ScoreCase {int target,shown,step,wanted,wantedStep;};
}

// The existing settings declaration is a prefix smaller than9C. The test-only
// accessor supplies owned complete backing; it never changes the returned cell.
SessionSettingsPrefixView *GetRuntimeScoreSettings()
{return reinterpret_cast<SessionSettingsPrefixView *>(&storage.value);}

void __fastcall QueueMenuSound(int context, int sound)
{
    assert(context==At<int>(&storage.value,0x58) && sound==18 && !sounds++ && !dispatches && !uiCalls);
    if(mutate){g_SessionOwner43e4=hosts[1];storage.value.extendIndex=2;}
}
void __stdcall DispatchSessionHostEvent(SessionHostStorageView *host,int code,int value)
{
    assert(code==4 && !value && sounds==1 && !dispatches++ && !uiCalls);
    assert(host==hosts[mutate?1:0]);
    if(mutate)
    {
        g_SessionOwner43e4=hosts[2];storage.value.extendIndex=4;
        At<int>(&storage.value,0x58)=3;At<int>(&storage.value,0x5c)=2;
    }
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<3;++i){raw[i]=static_cast<unsigned char *>(malloc(sizeof(SessionHostStorageView)+32));expectedHosts[i]=static_cast<unsigned char *>(malloc(sizeof(SessionHostStorageView)));assert(raw[i] && expectedHosts[i]);}
    const ScoreCase examples[]={
        {123,123,77,123,77},{31,0,0,1,1},{32,0,0,1,1},
        {1000,10,90,100,90},{20,10,90,20,0},{100,140,0,100,0},
        {-11,0,-100,-11,0},{1000000000,0,0,578910,578910},
        {18525120,0,0,578910,578910},{1000000,0,700000,700000,700000},
        {INT_MAX,INT_MIN,0,INT_MAX,0},{INT_MIN,INT_MAX,0,INT_MIN,0}};
    for(size_t i=0;i<sizeof(examples)/sizeof(examples[0]);++i)
    {
        const ScoreCase &e=examples[i];Setup(e.target,e.shown,e.step);ExpectDisplay(e.wanted,e.wantedStep);Run();
        assert(!sounds && !dispatches && !uiCalls);Check();
    }
    Setup(500,500,44);storage.value.highScore=400;storage.value.continueCount=-3;
    expectedSettings=storage.value;expectedSettings.highScore=500;expectedSettings.highScoreContinueCount=-3;Run();Check(0x404);
    Setup(500,500,44);storage.value.highScore=500;expectedSettings=storage.value;Run();Check();
    Setup(31,0,0);storage.value.highScore=0;expectedSettings=storage.value;expectedSettings.highScore=1;expectedSettings.highScoreContinueCount=2;
    ExpectDisplay(1,1);Run();Check(0x404);
    // Raw score crosses thresholds; the still-low displayed score does not.
    Setup(300,0,0,0,0,0);ExpectDisplay(9,9);Run();assert(!sounds && !uiCalls);Check();
    Setup(75,75,8,0,0,0);Run();assert(!sounds && !uiCalls);Check();
    Setup(75,75,8,4,0,0);At<int>(&expectedSettings,0x58)=3;expectedSettings.extendIndex=1;ExpectUi();Run();
    assert(sounds==1 && dispatches==1 && uiCalls==8);Check();
    Setup(300,300,8,0,2,0);At<int>(&expectedSettings,0x58)=3;expectedSettings.extendIndex=3;ExpectUi();Run();
    assert(sounds==1 && dispatches==1 && uiCalls==8);Check();
    // Exactly one grant even with multiple synthetic thresholds already crossed.
    Setup(750,750,8,0,0,0);At<int>(&expectedSettings,0x58)=3;expectedSettings.extendIndex=1;ExpectUi();Run();Check();assert(sounds==1 && uiCalls==8);
    Setup(100,100,8,0,0,0);At<int>(&storage.value,0x58)=8;expectedSettings=storage.value;expectedSettings.extendIndex=1;
    expectedActive=8;ExpectUi();Run();assert(!sounds && !dispatches && uiCalls==8);Check();
    Setup(100,100,8,0,0,0);mutate=true;uiOwner=2;expectedFragments=2;
    At<int>(&expectedSettings,0x58)=1;At<int>(&expectedSettings,0x5c)=5;expectedSettings.continueCount=17;expectedSettings.extendIndex=7;
    ExpectUi();Run();assert(sounds==1 && dispatches==1 && uiCalls==8 && g_SessionOwner43e4==hosts[1]);Check();
    for(int i=0;i<3;++i){free(raw[i]);free(expectedHosts[i]);}
    printf("Runtime session score protocols passed (%d cases; actual stock and host counter sources)\n",cases);
    return 0;
}
