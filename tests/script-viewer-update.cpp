#include "ScriptViewerUpdate.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SoundQueue.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <process.h>

MainRuntimeView g_MainRuntime;
ScriptViewerStartupView *g_ScriptViewer;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
ChainManagerView *g_ChainManager;
unsigned int g_StageVariant,g_NextStageVariant;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;
void *g_SessionOwner43e4,*g_SessionOwner43c4,*g_SessionOwner4524;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
SoundManagerQueueView g_SoundManagerQueue;
SessionSettingsPrefixView g_SessionSettings;
float g_AnimationTimeScale=1.0f;

namespace
{
union ViewerBytes {unsigned int alignment;unsigned char bytes[0x790];} storage;
union InputBytes {unsigned int alignment;unsigned char bytes[0x134];} inputStorage;
union MasterBytes {unsigned int alignment;unsigned char bytes[0x7c];} masterStorage[2];
union ProgramBytes {unsigned int alignment;unsigned char bytes[sizeof(SecondaryProgramView)];} programStorage[2];
struct OwnerFixture
{
    SessionTaskChainsPrefixView owner;
    ChainElement update,draw;
    void Reset()
    {
        memset(this,0xa5,sizeof(*this));owner.updateChain=&update;owner.drawChain=&draw;
        update.flags=draw.flags=0xa6a6a6a7u;
    }
} references[2],files[2];
SessionRetainedPoolPrefixView *pools[2];
unsigned char *poolStorage[2];
ChainElement poolUpdate[2],poolDraw[2],masterUpdate[2],masterDraw[2];
SecondaryMasterView *masters[2];
SecondaryProgramView *programs[2];
SecondarySubroutine subroutines[2][2];
ScriptViewerLifetimeView *viewer;
InputStateView *input;
ReplayInputRepeatView *debug;
char events[128];int eventCount,scenario,moves,waits,closes,begins,poolClears;
int firstCount,secondCount,pass,indexInPass,nextCalls[2],closeCalls,oldCount;
void *allocations[16];size_t sizes[16];int allocationCount,oldFreeCount;
char **oldNames;void *oldFreed[3];
bool navigationMutation,secondSearchFailure,replaceOnName;
char **replacementTable;

void Event(char value) {assert(eventCount<127);events[eventCount++]=value;events[eventCount]=0;}
SessionTaskChainsPrefixView *Chains(void *p) {return reinterpret_cast<SessionTaskChainsPrefixView *>(p);}
void Flags(SessionTaskChainsPrefixView *p,bool paused)
{
    unsigned int expected=paused?0xa6a6a6a7u:0xa6a6a6a5u;
    if(p->updateChain)assert(p->updateChain->flags==expected);
    if(p->drawChain)assert(p->drawChain->flags==expected);
}
void Reset(int state)
{
    memset(&storage,0xa5,sizeof(storage));viewer=reinterpret_cast<ScriptViewerLifetimeView *>(&storage);
    viewer->state=state;viewer->flags=2;viewer->scriptNames=0;viewer->scriptNameCount=77;
    viewer->worker.thread=0;viewer->worker.entry=0;
    viewer->folders.position.current=0;viewer->folders.position.count=3;viewer->folders.wrapEnabled=1;viewer->folders.excludedCount=0;
    viewer->files.position.current=0;viewer->files.position.count=3;viewer->files.wrapEnabled=1;viewer->files.excludedCount=0;
    viewer->entries.position.current=0;viewer->entries.position.count=2;viewer->entries.wrapEnabled=1;viewer->entries.excludedCount=0;
    memset(&inputStorage,0,sizeof(inputStorage));input=reinterpret_cast<InputStateView *>(&inputStorage);
    debug=reinterpret_cast<ReplayInputRepeatView *>(&inputStorage);
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode=-9;
    for(int i=0;i<2;++i)
    {
        references[i].Reset();files[i].Reset();
        memset(poolStorage[i],0x7a,sizeof(SessionRetainedPoolPrefixView)+32);
        pools[i]=reinterpret_cast<SessionRetainedPoolPrefixView *>(poolStorage[i]+16);
        poolUpdate[i].flags=poolDraw[i].flags=0xa6a6a6a7u;
        Chains(pools[i])->updateChain=&poolUpdate[i];Chains(pools[i])->drawChain=&poolDraw[i];
        pools[i]->count=123;pools[i]->cursor=456;
        memset(&masterStorage[i],0,sizeof(masterStorage[i]));masters[i]=reinterpret_cast<SecondaryMasterView *>(&masterStorage[i]);
        masterUpdate[i].flags=masterDraw[i].flags=0xa6a6a6a7u;
        masters[i]->updateChain=&masterUpdate[i];masters[i]->drawChain=&masterDraw[i];
        memset(&programStorage[i],0,sizeof(programStorage[i]));programs[i]=reinterpret_cast<SecondaryProgramView *>(&programStorage[i]);
        subroutines[i][0].name=i?"new0":"old0";subroutines[i][1].name=i?"new1":"old1";
        programs[i]->subroutines=subroutines[i];masters[i]->program=programs[i];
    }
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(&references[0].owner);
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(&files[0].owner);
    g_SecondaryMaster=masters[0];g_SessionRetainedPool=pools[0];
    g_ScriptViewer=reinterpret_cast<ScriptViewerStartupView *>(viewer);
    eventCount=scenario=moves=waits=closes=begins=poolClears=0;events[0]=0;
    pass=indexInPass=closeCalls=allocationCount=oldFreeCount=0;nextCalls[0]=nextCalls[1]=0;
    oldCount=77;navigationMutation=secondSearchFailure=replaceOnName=false;oldNames=0;replacementTable=0;
}
void Run() {ChainCallback callback=ScriptViewerUpdateCallback;assert(callback(viewer)==1);}
void CheckPool(int which,bool cleared)
{
    const unsigned char *bytes=pools[which]->records;
    for(size_t i=0;i<sizeof(pools[which]->records);++i)assert(bytes[i]==(cleared?0:0x7a));
    assert(pools[which]->count==(cleared?0:123) && pools[which]->cursor==(cleared?0:456));
    for(int i=0;i<16;++i)assert(poolStorage[which][i]==0x7a && poolStorage[which][16+sizeof(*pools[which])+i]==0x7a);
}
void FindName(WIN32_FIND_DATAA *find,int which,int index)
{
    memset(find,0,sizeof(*find));find->dwFileAttributes=FILE_ATTRIBUTE_DIRECTORY;
    if(which==2 && index==1)strcpy(find->cFileName,"\x82\xa0.ecl");
    else sprintf(find->cFileName,"%s%d.ecl",which==1?"first":"second",index);
}
void Enumeration(int first,int second,bool failSecond,bool existing,bool replacement=false)
{
    Reset(0);firstCount=first;secondCount=second;secondSearchFailure=failSecond;replaceOnName=replacement;
    if(existing)
    {
        oldNames=static_cast<char **>(malloc(2*sizeof(char *)));
        oldNames[0]=static_cast<char *>(malloc(2));oldNames[1]=static_cast<char *>(malloc(2));
        strcpy(oldNames[0],"a");strcpy(oldNames[1],"b");
        oldFreed[0]=oldNames[0];oldFreed[1]=oldNames[1];oldFreed[2]=oldNames;
        viewer->scriptNames=oldNames;viewer->scriptNameCount=oldCount=2;
    }
    Run();assert(viewer->state==1 && viewer->scriptNameCount==first);
    assert(pass==(first?2:1) && closeCalls==pass && oldFreeCount==(existing?3:0));
    assert(viewer->folders.position.count==3 && viewer->folders.wrapEnabled==1 && !viewer->folders.position.current);
    assert(viewer->files.position.count==first && viewer->files.wrapEnabled==1 && !viewer->files.position.current);
    assert(viewer->entries.position.count==1 && viewer->entries.wrapEnabled==1 && !viewer->entries.position.current);
    assert(viewer->flags==2 && viewer->folders.position.previous==static_cast<int>(0xa5a5a5a5u));
    const CameraVector *position=reinterpret_cast<const CameraVector *>(viewer->unknown77c);
    assert(!position->x && position->y==32.0f && !position->z && *reinterpret_cast<const int *>(viewer->unknown77c+12)==1000);
    int populated=first?(failSecond?1:(second<first?second:first)):0;
    assert(allocationCount==(first?1+populated:0));
    for(int i=0;i<populated;++i)
    {
        char name[64];
        if(failSecond)sprintf(name,"first%d.ecl",first-1);
        else if(i==1)strcpy(name,"\x82\xa0.ecl");
        else sprintf(name,"second%d.ecl",i);
        assert(!strcmp(viewer->scriptNames[i],name) && sizes[i+1]==strlen(name)+1);
    }
    if(first)
    {
        assert(sizes[0]==first*sizeof(char *) && viewer->scriptNames==(replacement?replacementTable:allocations[0]));
        if(replacement)for(int i=0;i<first;++i)assert(static_cast<unsigned int *>(allocations[0])[i]==0xa5a5a5a5u);
        for(int i=populated;i<first;++i)assert(reinterpret_cast<unsigned int *>(viewer->scriptNames)[i]==0xa5a5a5a5u);
    }
    else assert(!viewer->scriptNames);
    for(int i=0;i<allocationCount;++i)free(allocations[i]);
    free(replacementTable);viewer->scriptNames=0;
}
}

InputStateView *GetViewerInputState() {return input;}
extern "C" void *__cdecl FixtureMalloc(size_t bytes)
{
    assert(allocationCount<16 && viewer->scriptNameCount==firstCount);
    if(!allocationCount)assert(closeCalls==1 && !viewer->scriptNames);
    if(replaceOnName && allocationCount==1)
    {
        replacementTable=static_cast<char **>(malloc(firstCount*sizeof(char *)));assert(replacementTable);
        memset(replacementTable,0xa5,firstCount*sizeof(char *));viewer->scriptNames=replacementTable;
    }
    void *p=malloc(bytes);assert(p);memset(p,0xa5,bytes);
    sizes[allocationCount]=bytes;allocations[allocationCount++]=p;return p;
}
extern "C" __declspec(nothrow) void __cdecl FixtureFree(void *p)
{
    assert(oldNames && oldFreeCount<3 && p==oldFreed[oldFreeCount]);
    if(oldFreeCount)assert(!oldNames[oldFreeCount-1]);
    ++oldFreeCount;free(p);
}
extern "C" HANDLE WINAPI FixtureFindFirstFileA(LPCSTR pattern,LPWIN32_FIND_DATAA find)
{
    assert(!strcmp(pattern,"../../data/*.ecl") && pass<2);++pass;indexInPass=0;
    if(pass==1)assert(!viewer->scriptNames && viewer->scriptNameCount==oldCount);
    else assert(viewer->scriptNames==allocations[0] && viewer->scriptNameCount==firstCount);
    int count=pass==1?firstCount:secondCount;
    if(!count || (pass==2 && secondSearchFailure))return INVALID_HANDLE_VALUE;
    FindName(find,pass,0);return reinterpret_cast<HANDLE>(pass==1?0x110:0x220);
}
extern "C" BOOL WINAPI FixtureFindNextFileA(HANDLE search,LPWIN32_FIND_DATAA find)
{
    ++nextCalls[pass-1];int count=pass==1?firstCount:secondCount;
    if(search==INVALID_HANDLE_VALUE)return FALSE;
    assert(search==reinterpret_cast<HANDLE>(pass==1?0x110:0x220));
    if(++indexInPass>=count)return FALSE;
    FindName(find,pass,indexInPass);return TRUE;
}
extern "C" BOOL WINAPI FixtureFindClose(HANDLE search)
{
    HANDLE expected=(pass==1?!firstCount:secondSearchFailure)?INVALID_HANDLE_VALUE:reinterpret_cast<HANDLE>(pass==1?0x110:0x220);
    assert(search==expected);++closeCalls;
    if(pass==1) {assert(viewer->scriptNameCount==oldCount);viewer->scriptNameCount=99;}
    return FALSE;
}
int __stdcall FixtureMoveMenuSelection(MenuSelectionView *selection,int amount)
{
    ++moves;int result=MoveMenuSelection(selection,amount);
    if(navigationMutation && moves==1)input->pressed|=0x10u;
    return result;
}
extern "C" void *__cdecl FixtureMemset(void *destination,int value,size_t bytes)
{
    if(bytes==0x666fc0)
    {
        assert(!value && destination==pools[scenario==4?1:0]->records);
        Flags(Chains(pools[scenario==4?1:0]),scenario!=4);++poolClears;
        if(scenario==4)g_SessionRetainedPool=pools[0];
    }
    return memset(destination,value,bytes);
}
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *p)
{assert(p==g_SecondaryActorReferences);Flags(Chains(p),true);Event('r');}
void __cdecl ResetScriptViewerReferences()
{
    Flags(Chains(g_SecondaryActorReferences),scenario!=4);Event('R');
    if(scenario==4)g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(&files[1].owner);
}
void __cdecl ResetSessionActorFiles()
{Flags(Chains(g_SecondaryActorFiles),scenario!=4);Event('F');}
void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *p)
{
    assert(p==masters[0]);Flags(Chains(p),scenario!=4);Event('P');
    if(scenario==4)g_SessionRetainedPool=pools[1];else g_SecondaryMaster=masters[1];
}
void __cdecl SuspendScriptViewerHost()
{Event('H');viewer->entries.position.current=1;}
SecondaryActorConstructionView *__stdcall CreateSecondaryActor(const char *name,const SecondaryActorCreationParameters *parameters)
{
    unsigned char expected[0x50]={0};*reinterpret_cast<int *>(expected+0x14)=10000;
    assert(!strcmp(name,"new1") && !memcmp(parameters,expected,sizeof(expected)));
    assert(poolClears==1 && viewer->state==1);Event('A');viewer->state=9;
    return reinterpret_cast<SecondaryActorConstructionView *>(0x1234);
}
void __cdecl ReleaseSessionHost() {assert(viewer->flags&2);Event('1');}
void __cdecl ReleaseSessionReferences() {Event('2');}
void __cdecl ReleaseSessionActorFiles() {Event('3');}
void __cdecl ReleaseSessionOwner43c4() {Event('4');}
void __cdecl ReleaseSessionRetainedPool() {Event('5');}
void __cdecl ReleaseSessionOwner4524() {Event('6');}
void __cdecl DeleteSecondaryMaster() {assert(viewer->flags&2);Event('7');g_ScriptViewer=0;}
int __cdecl LoadScriptViewerManagers() {assert(false);return 0;}
extern "C" DWORD WINAPI FixtureWaitForSingleObject(HANDLE thread,DWORD milliseconds)
{assert(thread==reinterpret_cast<HANDLE>(0x111) && milliseconds==200);++waits;Event('W');return WAIT_OBJECT_0;}
extern "C" VOID WINAPI FixtureSleep(DWORD) {assert(false);}
extern "C" BOOL WINAPI FixtureCloseHandle(HANDLE thread)
{assert(thread==reinterpret_cast<HANDLE>(0x111));++closes;Event('C');viewer->flags|=2;return FALSE;}
extern "C" uintptr_t __cdecl FixtureBeginThreadEx(void *security,unsigned stack,unsigned (__stdcall *routine)(void *),void *context,unsigned flags,unsigned *id)
{
    assert(!security && !stack && !flags && context==viewer && id==&viewer->worker.threadId);
    assert(routine==reinterpret_cast<RuntimeWorkerRoutine>(LoadScriptViewerManagers));
    assert(viewer->state==1 && viewer->worker.entry==reinterpret_cast<void *>(routine));
    assert(viewer->worker.active==1 && !viewer->worker.stopRequested);
    assert((viewer->flags&2)==(scenario==3?2u:0u));
    ++begins;Event('B');*id=73;return 0x456;
}

// Explicit unused boundaries from the linked full lifetime/state translation
// units. These cases invoke name cleanup only, never construction/destruction
// or the unrelated sound/bomb/selection services. Native replay uses real owners.
int __fastcall ScriptViewerDrawCallback(void *) {assert(false);return 1;}
SessionHostStorageView::~SessionHostStorageView() {assert(false);}
SessionReferencesLifetimePrefixView::~SessionReferencesLifetimePrefixView() {assert(false);}
SessionActorFilesStorageView::~SessionActorFilesStorageView() {assert(false);}
SessionActorFileRecordView::~SessionActorFileRecordView() {assert(false);}
SessionVmOwner43c4View::~SessionVmOwner43c4View() {assert(false);}
SessionRetainedPoolStorageView::~SessionRetainedPoolStorageView() {assert(false);}
SessionVmOwner4524PrefixView::~SessionVmOwner4524PrefixView() {assert(false);}
void __stdcall DestroySecondaryMaster(SecondaryMasterView *) {assert(false);}
int __stdcall EnterSessionOwner43c4Selection(SessionVmOwner43c4View *) {assert(false);return 0;}
void __stdcall UpdateSessionHostBombs(void *,int,int) {assert(false);}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<2;++i) {poolStorage[i]=static_cast<unsigned char *>(malloc(sizeof(SessionRetainedPoolPrefixView)+32));assert(poolStorage[i]);}
    Enumeration(0,0,false,false);Enumeration(3,3,false,true);
    Enumeration(3,2,false,false);Enumeration(2,0,true,false);Enumeration(1,3,false,false);
    Enumeration(2,2,false,false,true);
    Reset(2);Run();assert(!eventCount && viewer->state==2);
    Reset(3);Run();assert(!eventCount && viewer->state==3);
    Reset(-1);Run();assert(!eventCount && viewer->state==-1);
    Reset(1);viewer->folders.position.current=1;g_SecondaryMaster=0;input->pressed=0x20;navigationMutation=true;
    Run();assert(moves==2 && viewer->folders.position.current==1 && viewer->folders.position.previous==1 && !eventCount);
    Reset(1);input->pressed=0x80;input->repeat=0x40;Run();assert(moves==2 && !viewer->files.position.current && !viewer->files.position.previous);
    for(int i=0;i<2;++i)
    {Reset(1);viewer->folders.position.current=2;input->pressed=1;g_MainRuntime.flags=i?0x2000:0;Run();assert(reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode==(i?2:3));}
    Reset(1);viewer->folders.position.current=2;input->repeat=1;Run();assert(reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode==-9);
    Reset(1);viewer->folders.position.current=1;g_SecondaryMaster=0;input->released=1;Run();assert(!eventCount && viewer->entries.position.previous==static_cast<int>(0xa5a5a5a5u));
    Reset(1);viewer->folders.position.current=1;input->released=1;scenario=1;Run();
    assert(!strcmp(events,"rRFPHA") && viewer->state==4 && poolClears==1);CheckPool(0,true);
    for(int i=0;i<2;++i)
    {
        Reset(1);input->pressed=1;scenario=i?3:2;
        if(i)viewer->worker.thread=reinterpret_cast<HANDLE>(0x111);
        Run();assert(!strcmp(events,i?"1234567WCB":"1234567B"));
        assert(viewer->state==2 && begins==1 && waits==i && closes==i && !g_ScriptViewer);
        assert(viewer->worker.thread==reinterpret_cast<HANDLE>(0x456) && viewer->worker.threadId==73);
    }
    Reset(4);input->current=0x10;input->pressed=8;debug->current=3;Run();
    assert(viewer->state==4 && debug->current==0x10 && debug->previous==3 && debug->pressed==8 && !eventCount);
    Reset(4);input->current=0x10;input->pressed=0x100;scenario=4;Run();
    assert(!strcmp(events,"RFP") && viewer->state==1 && poolClears==1 && g_SessionRetainedPool==pools[0]);
    Flags(&files[0].owner,true);Flags(&files[1].owner,false);CheckPool(0,false);CheckPool(1,true);
    for(int i=0;i<2;++i)free(poolStorage[i]);
    puts("Script viewer update enumeration/input/owner/worker/reload protocols passed");
    return 0;
}
