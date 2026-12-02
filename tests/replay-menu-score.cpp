#include "ReplayMenuScore.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageSceneLifecycle.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
unsigned int g_StageVariant,g_NextStageVariant;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
int g_SecondaryActorDifficulty,g_SecondaryActorScore;
unsigned char g_PauseRecordShotType;
const char *g_SessionHostAssetTables[9][16];
const char **g_SessionHostAssetTable;
extern const char g_ReplayMenuDefaultName[]="        ";
#pragma pack(push,4)
struct PauseRecordTimingView
{
    unsigned char unknown000[0x24];
    double elapsed,limit;
};
struct Record
{
    int score;
    unsigned char stage,shot;
    char name[9];
    unsigned char unknown00f;
    __time64_t timestamp;
    float completion;
};
#pragma pack(pop)
PauseRecordTimingView timing;
PauseRecordTimingView *g_PauseRecordTiming=&timing;
typedef char RecordLayout[(sizeof(Record)==0x1c && offsetof(Record,timestamp)==0x10)?1:-1];

namespace
{
union Owner {double align;unsigned char bytes[0x2e0];} owner,expectedOwner;
unsigned char workspace[2][0x1e9d0],expectedWorkspace[0x1e9d0];
int cases,callback,callbackPlace,callbackCalls;
ReplayPauseStateFieldsView &F(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(owner.bytes);}
ReplayPauseStateFieldsView &E(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(expectedOwner.bytes);}
int BlockOffset(){return (g_SessionHostSecondarySelection+g_SessionHostPrimarySelection*2)*0x45f4+8;}
void Setup(const char *name="        ",int secondCount=91)
{
    memset(&owner,0xa5,sizeof(owner));memset(workspace,0xa5,sizeof(workspace));
    F().recordingCompleted=0;F().first.position.count=4;F().first.wrapEnabled=0;
    F().second.position.count=secondCount;F().second.wrapEnabled=1;F().second.excludedCount=0;
    memcpy(workspace[0]+0x1e9c0,name,9);
    memcpy(workspace[1]+0x1e9c0,"SECOND  ",9);
    g_StageVariant=3;g_NextStageVariant=99;g_SessionHostAssetTable=g_SessionHostAssetTables[2];
    g_SessionHostPrimarySelection=2;g_SessionHostSecondarySelection=1;g_SecondaryActorDifficulty=3;
    g_SecondaryActorScore=655;g_PauseRecordShotType=2;timing.elapsed=25;timing.limit=100;
    g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspace[0]);
    callback=0;callbackPlace=3;callbackCalls=0;
}
void Snapshot()
{
    memcpy(&expectedOwner,&owner,sizeof(owner));
    memcpy(expectedWorkspace,workspace[0],sizeof(expectedWorkspace));
}
void ExpectedSuccess(int place,const char *name,int selection)
{
    E().first.position.count=25;E().first.wrapEnabled=1;
    E().first.position.current=place>=25?24:place;
    E().second.position.current=selection;E().second.position.count=91;E().second.wrapEnabled=1;
    strcpy(E().name,name);
    int length=8;while(length>0 && name[length-1]==' ')--length;
    E().nameLength=length;E().unknown1f8=0;
}
void Run()
{
    ++cases;InitializeReplayMenuScore(reinterpret_cast<SessionReplayOwnerView *>(owner.bytes));
    assert(!memcmp(&owner,&expectedOwner,sizeof(owner)));
}

#ifndef REPLAY_SCORE_CALLBACK_FIXTURE
void Actual(int place,const char *name,int oldCount,int stage,int completed,int score=655)
{
    Setup(name,oldCount);g_StageVariant=stage;F().recordingCompleted=completed;g_SecondaryActorScore=score;
    int offset=BlockOffset()+0x10+g_SecondaryActorDifficulty*0x118;
    Record *records=reinterpret_cast<Record *>(workspace[0]+offset);
    for(int i=0;i<10;++i)records[i].score=i<place?score+20+i:score-20-i;
    if(place<10)records[place].score=score; // A tie is inserted before the existing record.
    Snapshot();
    Record *wanted=reinterpret_cast<Record *>(expectedWorkspace+offset);
    if(place==10)E().unknown1f8=1;
    else
    {
        int selection=oldCount<0?oldCount-1:0;
        if(strcmp(name,g_ReplayMenuDefaultName))
        {--selection;while(selection<0)selection+=91;}
        ExpectedSuccess(place,name,selection);
        for(int i=9;i>place;--i)wanted[i]=wanted[i-1];
        wanted[place].score=score;wanted[place].stage=static_cast<unsigned char>(stage==7 && completed?8:stage);
        wanted[place].shot=g_PauseRecordShotType;strcpy(wanted[place].name,g_ReplayMenuDefaultName);
        wanted[place].completion=75;
    }
    __time64_t before=_time64(NULL);Run();__time64_t after=_time64(NULL);
    if(place<10)
    {
        assert(records[place].timestamp>=before && records[place].timestamp<=after);
        wanted[place].timestamp=records[place].timestamp;
    }
    assert(!memcmp(expectedWorkspace,workspace[0],sizeof(expectedWorkspace)));
    assert(g_StageVariant==static_cast<unsigned int>(stage==7 && completed?8:stage));
    assert(g_NextStageVariant==static_cast<unsigned int>(stage==7 && completed?8:99));
    assert(g_SessionHostAssetTable==g_SessionHostAssetTables[stage==7 && completed?8:2]);
}
#else
void Boundary(int operation,int place,int oldCount,const char *name,int selection)
{
    Setup(name,oldCount);callback=operation;callbackPlace=place;g_StageVariant=7;F().recordingCompleted=1;
    Snapshot();
    if(operation==1)E().recordingCompleted=0;
    if(place<0)E().unknown1f8=1;
    else ExpectedSuccess(place,operation==2?"SECOND  ":name,selection);
    Run();assert(callbackCalls==1);
    assert(!memcmp(expectedWorkspace,workspace[0],sizeof(expectedWorkspace)));
    assert(g_StageVariant==static_cast<unsigned int>(operation==1 || operation==2?7:8));
    assert(g_NextStageVariant==static_cast<unsigned int>(operation==2?7:8));
    assert(g_SessionHostAssetTable==g_SessionHostAssetTables[operation==2?7:8]);
}
#endif
}

#ifdef REPLAY_SCORE_CALLBACK_FIXTURE
// Explicit observation boundary, used only in the second executable. The
// first executable links the actual score insertion and actual CRT clock.
int __stdcall InsertPauseContinueScore(unsigned char *block)
{
    ++callbackCalls;assert(block==workspace[0]+BlockOffset());
    assert(g_StageVariant==8 && g_NextStageVariant==8);
    assert(g_SessionHostAssetTable==g_SessionHostAssetTables[8]);
    if(callback==1){g_StageVariant=7;F().recordingCompleted=0;}
    if(callback==2)
    {
        g_StageVariant=7;
        g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspace[1]);
    }
    if(callback==3)throw 42;
    return callbackPlace;
}
#endif

int main()
{
#ifndef REPLAY_SCORE_CALLBACK_FIXTURE
    Actual(0,"        ",91,3,0);
    Actual(4,"ALICE   ",91,3,0);
    Actual(9,"12345678",91,3,0);
    Actual(10,"ALICE   ",91,3,0);
    Actual(3," A B    ",0,3,0);
    Actual(3,"ALICE   ",-2,3,0);
    Actual(3,"        ",-2,3,0);
    Actual(3,"ALICE   ",91,7,1);
    Actual(10,"ALICE   ",91,7,1);
    Actual(3,"ALICE   ",91,7,0);
    Actual(3,"ALICE   ",91,6,-1);
    Actual(3,"ALICE   ",91,3,0,-100);
    printf("replay menu score: %d actual insertion cases passed\n",cases);
#else
    Boundary(0,30,91,"ALICE   ",90);
    Boundary(0,-2,91,"ALICE   ",90);
    Boundary(1,3,91,"ALICE   ",90);
    Boundary(2,3,91,"ALICE   ",90);
    Boundary(0,3,-2,"ALICE   ",87);
    Setup();g_StageVariant=7;F().recordingCompleted=1;callback=3;Snapshot();
    try{InitializeReplayMenuScore(reinterpret_cast<SessionReplayOwnerView *>(owner.bytes));assert(false);}
    catch(int value){assert(value==42);}
    ++cases;assert(callbackCalls==1 && !memcmp(&owner,&expectedOwner,sizeof(owner)));
    assert(g_StageVariant==8 && g_NextStageVariant==8 && g_SessionHostAssetTable==g_SessionHostAssetTables[8]);
    printf("replay menu score: %d boundary cases passed\n",cases);
#endif
    return 0;
}
