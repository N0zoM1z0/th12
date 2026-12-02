#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntimeMode.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
void *g_SessionOwner4510;
unsigned int g_StageResourceFlags,g_StageVariant,g_NextStageVariant;
const char *g_SessionHostAssetTables[9][16];
const char **g_SessionHostAssetTable;
int g_SecondaryActorDifficulty,g_SecondaryActorScore;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
float g_AnimationTimeScale;
extern const char g_ReplayMenuSlotFilename[]="th12_%.2d.rpy";
extern const char g_ReplayMenuDefaultName[]="        ";
extern const char g_ReplayMenuCharacters[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";

namespace
{
union Owner {double align;unsigned char bytes[0x2e0];} owners[2],expected;
union Replay {double align;unsigned char bytes[0x2e0];} recording[2];
unsigned char headers[2][0x70],workspaces[2][0x1e9d0],expectedWorkspaces[2][0x1e9d0];
struct Operation {char kind;int a,b;} entries[128];
int count,cases,loads,deletes,loadFailure,deleteFailure,initResult,exitItem,exitCompleted;
int eventFailure;
bool changeEvent,changePublish,changeHeader,changeSave,changeExit,changeFlag,changeSound;
ReplaySessionView *allocated[25];bool destroyed[25];
template<class T>T &At(void *p,size_t n){return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+n);}
SessionReplayOwnerView *Self(){return reinterpret_cast<SessionReplayOwnerView *>(owners[0].bytes);}
ReplayPauseStateFieldsView &F(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(owners[0].bytes);}
ReplayPauseStateFieldsView &E(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(expected.bytes);}
void Add(char kind,int a=0,int b=0){assert(count<128);entries[count].kind=kind;entries[count].a=a;entries[count++].b=b;}
void Op(int i,char kind,int a=0,int b=0){assert(i<count && entries[i].kind==kind && entries[i].a==a && entries[i].b==b);}
void Release()
{
    for(int i=0;i<25;++i){if(allocated[i] && !destroyed[i])free(allocated[i]);allocated[i]=0;}
}
void Setup(unsigned int mode,int frame=30)
{
    Release();memset(owners,0xa5,sizeof(owners));memset(recording,0,sizeof(recording));
    memset(headers,0xa5,sizeof(headers));memset(workspaces,0xa5,sizeof(workspaces));
    memset(&g_InputState,0,sizeof(g_InputState));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    F().mode=mode;F().firstTime.previous=4;F().firstTime.current=frame;F().firstTime.fraction=static_cast<float>(frame);
    F().firstTime.flags=1;F().firstTime.scale=&g_AnimationTimeScale;
    F().first.position.current=0;F().first.position.previous=3;F().first.position.count=3;
    F().first.depth=0;F().first.excludedCount=0;F().first.wrapEnabled=1;
    F().second.position.current=0;F().second.position.previous=3;F().second.position.count=91;
    F().second.depth=0;F().second.excludedCount=0;F().second.wrapEnabled=1;
    F().menuId.value=41;F().backgroundId.value=43;F().animationFile=owners[1].bytes;
    F().recordingCompleted=0;F().unknown1f8=0;F().nameLength=0;memcpy(F().name,"        ",9);
    memcpy(workspaces[0]+0x1e9c0,"        ",9);
    for(int i=0;i<25;++i)F().replays[i]=reinterpret_cast<ReplaySessionView *>(0x10000+i*0x100);
    g_ReplaySession=reinterpret_cast<ReplaySessionView *>(recording[0].bytes);g_ReplaySession->payload=headers[0];
    g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspaces[0]);
    g_SessionOwner4510=owners[1].bytes;g_StageVariant=3;g_NextStageVariant=99;g_SessionHostAssetTable=g_SessionHostAssetTables[2];g_StageResourceFlags=0;g_AnimationTimeScale=1.0f;
    g_SessionHostPrimarySelection=2;g_SessionHostSecondarySelection=1;g_SecondaryActorDifficulty=2;g_SecondaryActorScore=655;
    count=loads=deletes=loadFailure=deleteFailure=initResult=eventFailure=0;exitItem=0;exitCompleted=0;
    changeEvent=changePublish=changeHeader=changeSave=changeExit=changeFlag=changeSound=false;
}
void Snapshot(){memcpy(&expected,&owners[0],sizeof(expected));memcpy(expectedWorkspaces,workspaces,sizeof(workspaces));}
void Check(){assert(!memcmp(&expected,&owners[0],sizeof(expected)) && !memcmp(expectedWorkspaces,workspaces,sizeof(workspaces)));}
void Reset(){E().firstTime.previous=-1;E().firstTime.current=0;E().firstTime.fraction=0;}
void Run(){++cases;UpdateReplayMenuModes20To26(Self());Check();}
void Idle(unsigned int mode,int frame){Setup(mode,frame);Snapshot();Run();assert(!count);}
void MenuExpected(bool eventChange=false)
{
    E().menuId.value=eventChange?61:51;E().mode=22;E().first.position.count=eventChange?-2:3;
    E().first.wrapEnabled=1;E().first.position.current=eventChange?5:0;
}
void Entry20(bool mutate)
{
    Setup(20,10);g_InputState.pressed=0x80000;changeSound=mutate;Snapshot();E().mode=21;Reset();
    if(mutate)E().menuId.value=73;
    Run();assert(count==2);Op(0,'S',7);Op(1,'E',mutate?73:41,2);
}
int BestOffset(){return (g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection)*0x45f4+0x5a4+(g_SecondaryActorDifficulty*6+g_StageVariant)*8;}
void Entry21(int resource,int oldScore,bool mutate=false,int completed=0)
{
    Setup(21,10);g_StageResourceFlags=resource?0x10:0;initResult=oldScore;F().recordingCompleted=completed;
    int offset=BestOffset();At<int>(workspaces[0],offset)=oldScore;
    changeEvent=mutate;changePublish=resource==2;Snapshot();
    if(resource)
    {
        if(resource==2){E().first.position.current=2;E().mode=73;}
        At<int>(expectedWorkspaces[0],offset)=oldScore<655?655:oldScore;MenuExpected(mutate);
        Run();assert(count==4);Op(0,'P');Op(1,'C',completed?0x74:0x75);Op(2,'E',51,3);Op(3,'E',mutate?61:51,mutate?12:7);
    }
    else
    {
        Reset();E().unknown1f8=oldScore;
        if(oldScore){MenuExpected(mutate);E().mode=14;}else E().mode=25;
        Run();Op(0,'P');Op(1,'I');
        if(oldScore){assert(count==5);Op(2,'C',0x6f);Op(3,'E',51,3);Op(4,'E',mutate?61:51,mutate?12:7);}
        else{assert(count==3);Op(2,'B',41);}
    }
}
void Confirm22(int selected,unsigned int input=1,bool publishChange=false,int failure=0)
{
    Setup(22,0);F().first.position.current=selected;g_InputState.pressed=input;changePublish=publishChange;loadFailure=failure;
    Snapshot();E().first.position.previous=selected;E().mode=26;Reset();
    int item=publishChange?1:selected;
    if(publishChange)E().first.position.current=1;
    if(item==1)
    {
        E().mode=23;E().first.savedCurrent[0]=1;E().first.savedCount[0]=3;E().first.depth=1;E().first.excludedCount=0;
        E().first.position.count=25;E().first.position.current=0;
        for(int i=0;i<(failure?failure-1:25);++i)E().replays[i]=reinterpret_cast<ReplaySessionView *>(0x20000+i*0x100);
    }
    if(!failure && (input&0x102u) && E().first.position.current!=0)E().first.position.current=0;
    ++cases;bool caught=false;try{UpdateReplayMenuModes20To26(Self());}catch(int code){assert(code==failure);caught=true;}
    assert(caught==(failure!=0));Check();Op(0,'L',41,selected+0x6b);Op(1,'E',0x1000+selected+0x6b,6);Op(2,'S',7);Op(3,'P');
    if(item==0 || item==2)Op(4,'S',7);
    if(item==1){Op(4,'B',41);assert(loads==(failure?failure:25));}
    int operations=item==1?5+(failure?failure:25):(item==0 || item==2)?5:4;
    if(!failure && (input&0x102u))operations+=(item==0 || item==1)?1:2;
    assert(count==operations);
}
void Cancel22(int countValue,int selected)
{
    Setup(22);F().first.position.count=countValue;F().first.position.current=selected;g_InputState.pressed=2;
    Snapshot();E().first.position.previous=selected;
    if(selected!=0)E().first.position.current=countValue?(0>=countValue?countValue-1:0):0;
    Run();Op(0,'S',9);assert(count==(selected==0?1:2));if(selected!=0)Op(1,'E',41,static_cast<short>(E().first.position.current+7));
}
void NameEntry(bool completed,bool resource,bool replace,int oldCount=91)
{
    Setup(23,10);F().recordingCompleted=completed;g_StageResourceFlags=resource?0x10:0;
    F().second.position.count=oldCount;changeHeader=replace;memcpy(workspaces[0]+0x1e9c0,"ALICE   ",9);
    g_InputState.pressed=3;Snapshot();E().first.position.previous=0;E().mode=24;Reset();
    E().second.position.count=91;E().second.position.current=oldCount<0?oldCount-2+91:90;E().nameLength=5;memcpy(E().name,"ALICE   ",9);
    Run();assert(count==2);Op(0,'T');Op(1,'S',7);
    assert(At<__time64_t>(headers[0],0x0c)==123456789);
    assert(At<int>(headers[replace?1:0],0x68)==(completed && !resource?8:replace?6:3));
    assert(At<int>(headers[replace?0:1],0x68)==static_cast<int>(0xa5a5a5a5u));
}
void CancelSlots(int failure,bool sparse=false)
{
    Setup(23,10);F().first.depth=1;F().first.savedCurrent[0]=2;F().first.savedCount[0]=7;
    for(int i=0;i<25;++i)
    {
        allocated[i]=sparse && (i%2)?0:static_cast<ReplaySessionView *>(calloc(1,sizeof(ReplaySessionView)));
        assert(allocated[i] || (sparse && i%2));destroyed[i]=false;F().replays[i]=allocated[i];
    }
    deleteFailure=failure;g_InputState.pressed=2;Snapshot();E().first.position.previous=0;E().first.position.current=2;E().first.position.count=3;E().first.depth=0;E().mode=22;Reset();
    int stop=25;
    if(failure)stop=failure-1;
    for(int i=0;i<stop;++i)E().replays[i]=0;
    ++cases;bool caught=false;try{UpdateReplayMenuModes20To26(Self());}catch(int code){assert(code==failure);caught=true;}
    assert(caught==(failure!=0));Check();Op(0,'b',41);Op(1,'E',41,9);
    assert(deletes==(failure?failure:sparse?13:25));if(!failure)Op(count-1,'S',9);
}
void Grid(int mode,int initial,unsigned int pressed,unsigned int repeat,int result,bool blocked=false)
{
    Setup(mode,10);F().second.position.current=initial;F().unknown1f8=blocked?1:0;
    g_InputState.pressed=pressed;g_InputState.repeat=repeat;Snapshot();
    if(!blocked){E().second.position.previous=initial;E().second.position.current=result;}
    Run();assert(count==(!blocked && initial!=result?1:0));if(count)Op(0,'S',10);
}
void Character(int mode,int character,int length,unsigned int input)
{
    Setup(mode,10);F().second.position.current=character;F().nameLength=length;memcpy(F().name,"ABCDEFGH",9);
    g_InputState.pressed=input;Snapshot();E().second.position.previous=character;
    if(input&1)
    {
        if(character==89)
        {
            if(length){E().nameLength=length-1;E().name[length-1]=' ';}
            Run();assert(count==(length?1:0));if(length)Op(0,'S',mode==24?9:7);return;
        }
        if(character<=88)
        {
            char c=character==88?' ':g_ReplayMenuCharacters[character];
            if(length<8){E().name[length]=c;E().nameLength=length+1;if(length==7)E().second.position.current=90;}
            else E().name[length-1]=c;
        }
        if(mode==25){Run();assert(count==1);Op(0,'S',7);return;}
    }
    if(input&2)
    {
        if(!E().nameLength){if(mode==24){E().mode=23;Reset();}}
        else E().name[--E().nameLength]=' ';
    }
    Run();int i=0;if(input&1)Op(i++,'S',7);
    if((input&2) && (mode==24 || length)){Op(i++,'S',9);}assert(count==i);
}
void Save(bool replace)
{
    Setup(24,10);F().first.position.current=2;F().second.position.current=90;F().nameLength=8;
    memcpy(F().name,"ABCDEFGH",9);g_InputState.pressed=3;changeSave=replace;Snapshot();
    E().second.position.previous=90;E().mode=23;Reset();E().replays[replace?5:2]=reinterpret_cast<ReplaySessionView *>(0x20000);
    if(replace)E().first.position.current=9;
    memcpy(expectedWorkspaces[replace?1:0]+0x1e9c0,"ABCDEFGH",9);
    Run();assert(count==4);Op(0,'S',18);Op(1,'D',0x10200);Op(2,'W',0);Op(3,'F',1);
}
void ScoreName(int result,bool confirm,bool mutate=false,bool flagMutation=false)
{
    Setup(25,10);F().first.position.current=result;F().second.position.current=90;F().nameLength=5;
    memcpy(F().name,"ALICE   ",9);g_InputState.pressed=confirm?3:2;changeEvent=mutate;changeFlag=flagMutation;
    Snapshot();E().second.position.previous=90;
    if(confirm)
    {
        int offset=(g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection)*0x45f4+0x1e+(g_SecondaryActorDifficulty*10+result)*0x1c;
        memcpy(expectedWorkspaces[0]+offset,"ALICE   ",9);memcpy(expectedWorkspaces[0]+0x1e9c0,"ALICE   ",9);
    }
    MenuExpected(mutate);Run();assert(count==4);Op(0,'C',0x74);Op(1,'b',51);Op(2,'E',51,3);Op(3,'E',mutate?61:51,mutate?12:7);
}
void BlockedConfirm()
{
    Setup(25,10);F().unknown1f8=1;g_InputState.pressed=1;Snapshot();MenuExpected();Run();
    assert(count==4);Op(0,'C',0x74);Op(1,'b',51);
}
void EventThrow(int mode,int event)
{
    Setup(mode,10);eventFailure=event;g_InputState.pressed=1;
    if(mode==21){g_StageResourceFlags=0x10;At<int>(workspaces[0],BestOffset())=0;}
    Snapshot();
    if(mode==20)E().mode=21;
    if(mode==21){At<int>(expectedWorkspaces[0],BestOffset())=655;MenuExpected();}
    if(mode==22)E().first.position.previous=0;
    ++cases;bool caught=false;try{UpdateReplayMenuModes20To26(Self());}catch(int code){assert(code==event);caught=true;}
    assert(caught);Check();
    if(mode==20){assert(count==2);Op(0,'S',7);Op(1,'E',41,2);}
    if(mode==21){assert(count==3);Op(0,'P');Op(1,'C',0x75);Op(2,'E',51,3);}
    if(mode==22){assert(count==2);Op(0,'L',41,0x6b);Op(1,'E',0x106b,6);}
}
void Exit(int selected,int stage,unsigned int flags=0,bool change=false,int replacement=1)
{
    Setup(26,12);F().first.position.current=selected;g_StageVariant=static_cast<unsigned int>(stage);
    changeExit=change;exitItem=change?replacement:selected;g_MainRuntime.flags=flags;Snapshot();
    E().mode=27;if(change){E().first.position.current=exitItem;E().recordingCompleted=0;}
    int finalStage=change?9:stage;
    Run();assert(count==1);Op(0,'X');int expectedMode=0;
    if(exitItem==0 || exitItem==1)expectedMode=(flags&0x2000u)?2:4;
    else if(exitItem==2)expectedMode=10;
    assert(At<int>(&g_MainRuntime,0x558)==expectedMode);
    bool clamp=exitItem==2 && finalStage>=7;
    assert(g_StageVariant==static_cast<unsigned int>(clamp?7:finalStage));
    assert(g_NextStageVariant==static_cast<unsigned int>(clamp?7:99));
    assert(g_SessionHostAssetTable==g_SessionHostAssetTables[clamp?7:2]);
}

}

// Explicit observation boundaries. Actual menu selection, timer and runtime-
// mode providers run; these fixtures do not replace native acceptance inputs.
void __stdcall QueueMenuSound(int sound)
{
    Add('S',sound);
    if(changeSound && sound==7)F().menuId.value=73;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    Add('E',id.value,event);
    if(changeEvent && event==3){F().first.position.count=-2;F().first.position.current=5;F().menuId.value=61;}
    if(eventFailure==event)throw static_cast<int>(event);
}
AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *id,int script)
{assert(id==&F().menuId.value);Add('L',*id,script);return AnimationVmId(0x1000+script);}
AnimationVmId __stdcall CreateReplayMenuAnimation(void *file,int script)
{assert(file==F().animationFile);Add('C',script);return AnimationVmId(51);}
void __stdcall ClearSecondaryAnimationFlagBit1(const unsigned int *id){assert(id==&F().menuId.value);Add('B',*id);}
void __stdcall SetSecondaryAnimationFlagBit1(const unsigned int *id)
{assert(id==&F().menuId.value);Add('b',*id);if(changeFlag)F().first.position.count=-5;}
void __cdecl PublishSessionScore()
{Add('P');if(changePublish){F().first.position.current=1;F().mode=73;}}
void __stdcall InitializeReplayMenuScore(SessionReplayOwnerView *self)
{assert(self==Self());Add('I');F().unknown1f8=initResult;}
void __stdcall CloseReplayMenuAnimations(SessionReplayOwnerView *self)
{assert(self==Self());Add('X');if(changeExit){F().mode=73;F().first.position.current=exitItem;F().recordingCompleted=0;g_StageVariant=9;g_SessionOwner4510=owners[1].bytes;}}
ReplaySessionView *__stdcall LoadReplayMenuSlot(const char *filename)
{
    ++loads;char name[64];sprintf(name,"th12_%02d.rpy",F().mode==24?3:loads);assert(!strcmp(filename,name));Add('F',loads);
    if(loads==loadFailure)throw loads;
    if(changeSave){assert(F().mode==24);F().first.position.current=9;}
    return reinterpret_cast<ReplaySessionView *>(0x20000+(loads-1)*0x100);
}
void __stdcall DeleteReplayMenuSlot(ReplaySessionView *replay)
{assert(F().mode==24);Add('D',reinterpret_cast<int>(replay));}
int __fastcall SaveReplayMenuSlot(const char *filename,const char *name,int flag)
{
    assert(F().mode==24 && !strcmp(filename,"th12_03.rpy") && name==F().name && !strcmp(name,"ABCDEFGH") && !flag);Add('W',flag);
    if(changeSave){F().first.position.current=5;g_SessionOwner4510=owners[1].bytes;g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspaces[1]);}
    return -1;
}
ReplaySessionView::~ReplaySessionView()
{
    assert(F().mode==22);int i=0;while(i<25 && allocated[i]!=this)++i;assert(i<25);
    assert(F().replays[i]==this);destroyed[i]=true;Add('d',i);++deletes;if(deletes==deleteFailure)throw deletes;
}
ReplayFrameCursorView::~ReplayFrameCursorView(){}
extern "C" __time64_t __cdecl _time64(__time64_t *destination)
{
    Add('T');assert(destination==reinterpret_cast<__time64_t *>(headers[0]+0x0c));*destination=123456789;
    if(changeHeader){g_ReplaySession->payload=headers[1];g_ReplaySession=reinterpret_cast<ReplaySessionView *>(recording[1].bytes);g_ReplaySession->payload=headers[0];g_StageVariant=6;}
    return *destination;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Idle(0,30);Idle(19,30);Idle(27,30);Idle(0xffffffffu,30);
    Idle(20,9);Idle(21,9);Idle(23,9);Idle(24,9);Idle(25,9);Idle(26,11);Idle(20,30);
    Entry20(false);Entry20(true);
    Entry21(1,600);Entry21(1,655);Entry21(1,700);Entry21(2,-100,true);Entry21(1,600,false,1);Entry21(1,600,false,-1);
    Entry21(0,0);Entry21(0,1);Entry21(0,1,true);
    Confirm22(0);Confirm22(1);Confirm22(2);Confirm22(3);Confirm22(4);Confirm22(-1);
    Confirm22(0,1,true);Confirm22(1,3);Confirm22(1,1,false,3);Confirm22(0,3);Confirm22(2,3);
    Cancel22(3,0);Cancel22(3,1);Cancel22(0,1);Cancel22(-2,1);
    Setup(22,0);g_InputState.pressed=0x10;Snapshot();E().first.position.previous=0;E().first.position.current=2;Run();assert(count==2);Op(0,'E',41,9);Op(1,'S',10);
    Setup(22,0);g_InputState.pressed=0x10;g_InputState.repeat=0x20;Snapshot();E().first.position.previous=0;Run();assert(!count);
    NameEntry(false,false,false);NameEntry(true,false,true);NameEntry(true,true,true);NameEntry(false,true,false,0);NameEntry(false,false,false,-2);
    CancelSlots(0);CancelSlots(3);CancelSlots(0,true);
    for(int mode=24;mode<=25;++mode)
    {
        Grid(mode,0,0x40,0,12);Grid(mode,12,0x80,0,0);Grid(mode,0,0x10,0,78);Grid(mode,78,0,0x20,0);Grid(mode,13,0xc0,0,13);
        Character(mode,0,0,1);Character(mode,1,7,1);Character(mode,2,8,1);Character(mode,88,0,1);Character(mode,88,7,1);Character(mode,88,8,1);
        Character(mode,89,3,3);Character(mode,89,0,3);Character(mode,0,0,3);Character(mode,0,0,2);Character(mode,0,3,2);Character(mode,91,0,1);
    }
    Grid(25,0,0x10,0,0,true);Save(false);Save(true);ScoreName(3,true);ScoreName(3,true,true,true);ScoreName(-1,false);BlockedConfirm();
    for(int i=-1;i<4;++i){Exit(i,6);Exit(i,8);}
    Exit(2,7);Exit(2,-1);Exit(2,(-2147483647-1));Exit(2,2147483647);Exit(2,0,0x2000);
    Exit(0,8,0x2000);Exit(1,8,0x2000);Exit(2,8,0x2000);Exit(3,8,0,true);Exit(3,0,0,true,2);
    EventThrow(20,2);EventThrow(21,3);EventThrow(22,6);
    Release();printf("Replay final state-handler protocols passed (%d cases)\n",cases);return 0;
}
