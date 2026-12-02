#include "ReplayPauseStates.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "MainRuntimeMode.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
void *g_SessionOwner4510;
unsigned int g_StageResourceFlags,g_StageVariant;
float g_AnimationTimeScale;
extern const char g_ReplayMenuSlotFilename[]="th12_%.2d.rpy";
extern const char g_ReplayMenuDefaultName[]="        ";
extern const char g_ReplayMenuCharacters[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";

namespace
{
union Owner { double align;unsigned char bytes[0x2e0]; } owners[2],expected;
union Replay { double align;unsigned char bytes[0x2e0]; } recording[2];
RuntimeSessionUpdateView sessions[2];
unsigned char headers[2][0x70],workspaces[2][0x1e9d0];
struct Operation { char kind;int a,b; } logEntries[128];
int count,cases,loads,deletes,loadFailure,deleteFailure;
bool changeSelector,changeHeader,changeSave,changeMode,changeFrame;
template<class T> T &At(void *p,size_t offset){return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
SessionReplayOwnerView *Self(){return reinterpret_cast<SessionReplayOwnerView *>(owners[0].bytes);}
ReplayPauseStateFieldsView &F(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(owners[0].bytes);}
ReplayPauseStateFieldsView &E(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(expected.bytes);}
void Add(char kind,int a=0,int b=0){assert(count<128);logEntries[count].kind=kind;logEntries[count].a=a;logEntries[count++].b=b;}
void Op(int i,char kind,int a=0,int b=0){assert(i<count && logEntries[i].kind==kind && logEntries[i].a==a && logEntries[i].b==b);}
void Setup(unsigned int mode,int frame=30)
{
    memset(owners,0xa5,sizeof(owners));memset(recording,0xa5,sizeof(recording));
    memset(sessions,0xa5,sizeof(sessions));memset(headers,0xa5,sizeof(headers));memset(workspaces,0xa5,sizeof(workspaces));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(&g_InputState,0,sizeof(g_InputState));
    F().mode=mode;F().first.position.current=0;F().first.position.previous=3;F().first.position.count=4;
    F().first.depth=0;F().first.excludedCount=0;F().first.wrapEnabled=1;
    F().second.position.current=0;F().second.position.previous=3;F().second.position.count=91;
    F().second.depth=0;F().second.excludedCount=0;F().second.wrapEnabled=1;
    F().firstTime.current=frame;F().firstTime.previous=4;F().firstTime.fraction=static_cast<float>(frame);
    F().firstTime.flags=1;F().firstTime.scale=&g_AnimationTimeScale;
    F().endMenu=0;F().recordingCompleted=0;F().nameLength=0;
    F().menuId.value=41;F().backgroundId.value=43;
    for(int i=0;i<25;++i)F().replays[i]=reinterpret_cast<ReplaySessionView *>(0x10000+i*0x100);
    memcpy(F().name,"        ",9);memcpy(workspaces[0]+0x1e9c0,"        ",9);
    At<int>(&sessions[0],0x74)=0;At<int>(&sessions[1],0x74)=-1;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[0]);
    g_ReplaySession=reinterpret_cast<ReplaySessionView *>(recording[0].bytes);g_ReplaySession->payload=headers[0];
    g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspaces[0]);
    g_SessionOwner4510=owners[1].bytes;g_StageResourceFlags=0;g_StageVariant=3;g_AnimationTimeScale=1.0f;
    count=loads=deletes=loadFailure=deleteFailure=0;changeSelector=changeHeader=changeSave=changeMode=changeFrame=false;
}
void Snapshot(){memcpy(&expected,&owners[0],sizeof(expected));}
void Check(){assert(!memcmp(&expected,&owners[0],sizeof(expected)));}
void Reset(){E().firstTime.previous=-1;E().firstTime.current=0;E().firstTime.fraction=0;}
void Run(){++cases;UpdateReplayMenuModes1To11(Self());Check();}
void Push(int value,int newCount)
{
    E().first.savedCurrent[0]=E().first.position.current;E().first.savedCount[0]=E().first.position.count;
    E().first.depth=1;E().first.excludedCount=0;E().first.position.current=value;E().first.position.count=newCount;
}
void Saved()
{F().first.depth=1;F().first.savedCurrent[0]=3;F().first.savedCount[0]=4;}
void Pop()
{E().first.depth=0;E().first.position.current=3;E().first.position.count=4;E().first.excludedCount=0;}
void Idle(unsigned int mode,int frame)
{Setup(mode,frame);Snapshot();Run();assert(!count);}
void Entry(int mode,int selector)
{
    Setup(mode,10);At<int>(&sessions[0],0x74)=selector;Snapshot();E().mode=3;
    E().first.position.current=mode==1?0:1;E().first.position.count=4;E().endMenu=mode==1?0:1;
    if(mode==2 || selector){E().first.excluded[E().first.excludedCount++]=2;}
    if(mode==2)E().first.excluded[E().first.excludedCount++]=0;
    Run();assert(count==1);Op(0,'E',41,mode==1?7:8);
}
void Confirm(int item,int selector,bool replace=false)
{
    Setup(3);F().first.position.current=item;At<int>(&sessions[0],0x74)=selector;
    changeSelector=replace;g_InputState.pressed=1;Snapshot();E().first.position.previous=item;Reset();
    E().mode=item==0?4:item==2?7:(selector || replace)?4:5;
    Run();Op(0,'S',7);assert(count==3);
    if(item==0){Op(1,'E',43,1);Op(2,'E',41,1);}
    else{Op(1,'L',41,90+item);Op(2,'E',0x1000+90+item,6);}
}
void Confirmation(int mode,int selection,unsigned int input)
{
    Setup(mode);F().first.position.current=selection;g_InputState.pressed=input;Snapshot();
    E().first.position.previous=selection;
    if(input==1){E().mode=selection==0?(mode==7?8:6):6;Reset();}
    else if(selection==0){E().first.position.current=1;}
    else{E().mode=6;Reset();}
    Run();Op(0,'E',41,selection+15);
    if(input==1){Op(1,'L',41,selection==0?100:101);Op(2,'E',0x1000+(selection==0?100:101),6);Op(3,'S',selection==0?7:9);assert(count==4);}
    else{Op(1,'S',9);if(selection==0){Op(2,'E',41,16);assert(count==3);}else{Op(2,'L',41,101);Op(3,'E',0x1000+101,6);assert(count==4);}}
}
void Unwind(int selection)
{
    Setup(6,20);Saved();F().first.position.current=selection;Snapshot();Pop();Reset();E().mode=selection?3:4;
    Run();assert(count==1);Op(0,'E',41,selection?10:1);
}
void LoadSlots(int failure)
{
    Setup(8,20);loadFailure=failure;Snapshot();E().mode=9;Reset();Push(0,25);
    for(int i=0;i<(failure?failure-1:25);++i)E().replays[i]=reinterpret_cast<ReplaySessionView *>(0x20000+i*0x100);
    ++cases;bool caught=false;try{UpdateReplayMenuModes1To11(Self());}catch(int value){assert(value==failure);caught=true;}
    assert(caught==(failure!=0) && loads==(failure?failure:25));Check();Op(0,'B',41);
}
void NameEntry(bool custom,bool completed,bool blocked,bool replace)
{
    Setup(9,10);if(custom)memcpy(workspaces[0]+0x1e9c0,"ALICE   ",9);
    F().recordingCompleted=completed;g_StageResourceFlags=blocked?0x10:0;g_InputState.pressed=1;changeHeader=replace;
    Snapshot();E().first.position.previous=0;E().mode=10;Reset();E().second.position.current=custom?90:0;E().nameLength=custom?5:0;
    memcpy(E().name,custom?"ALICE   ":"        ",9);Run();assert(count==2);Op(0,'T');Op(1,'S',7);
    assert(At<__time64_t>(headers[0],0x0c)==123456789);
    assert(At<int>(headers[replace?1:0],0x68)==(completed && !blocked?8:3));
    assert(g_ReplaySession==reinterpret_cast<ReplaySessionView *>(recording[replace?1:0].bytes));
}
void CancelSlots(int failure)
{
    Setup(9,10);Saved();g_InputState.pressed=2;deleteFailure=failure;Snapshot();E().first.position.previous=0;Reset();Pop();E().mode=failure?14:4;
    for(int i=0;i<(failure?failure-1:25);++i)E().replays[i]=0;
    if(!failure)E().first.position.current=1;
    ++cases;bool caught=false;try{UpdateReplayMenuModes1To11(Self());}catch(int value){assert(value==failure);caught=true;}
    assert(caught==(failure!=0) && deletes==(failure?failure:25));Check();Op(0,'E',41,10);
    if(!failure)Op(26,'S',9);
}
void Character(int character,int length,unsigned int input)
{
    Setup(10,10);F().second.position.current=character;F().nameLength=length;memcpy(F().name,"ABCDEFGH",9);
    g_InputState.pressed=input;Snapshot();E().second.position.previous=character;
    if(input&1)
    {
        if(character==89){if(length){E().nameLength=length-1;E().name[length-1]=' ';}Run();assert(count==(length?1:0));if(length)Op(0,'S',9);return;}
        char value=character==88?' ':g_ReplayMenuCharacters[character];
        if(length<8){E().name[length]=value;E().nameLength=length+1;if(length==7)E().second.position.current=90;}
        else E().name[length-1]=value;
    }
    if(input&2){if(!E().nameLength){E().mode=9;Reset();}else E().name[--E().nameLength]=' ';}
    Run();int i=0;if(input&1)Op(i++,'S',7);if(input&2)Op(i++,'S',9);assert(count==i);
}
void Grid(int initial,unsigned int pressed,unsigned int repeat,int value)
{
    Setup(10,10);F().second.position.current=initial;g_InputState.pressed=pressed;g_InputState.repeat=repeat;
    Snapshot();E().second.position.previous=initial;E().second.position.current=value;Run();assert(count==(value==initial?0:1));if(count)Op(0,'S',10);
}
void Save(bool replace)
{
    Setup(10,10);F().first.position.current=2;F().second.position.current=90;F().nameLength=8;
    memcpy(F().name,"ABCDEFGH",9);g_InputState.pressed=1;changeSave=replace;Snapshot();
    E().second.position.previous=90;E().mode=9;Reset();E().replays[replace?5:2]=reinterpret_cast<ReplaySessionView *>(0x20000);
    if(replace)E().first.position.current=9;
    Run();assert(count==4);Op(0,'S',18);Op(1,'D',0x10200);Op(2,'W',1);Op(3,'F',1);
    assert(!memcmp(workspaces[replace?1:0]+0x1e9c0,"ABCDEFGH",9));
}
}

// Explicit boundary observation fixtures; none are production substitutes.
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    Add('E',id.value,event);
    if(changeSelector && event==6)g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[1]);
    if(changeMode && event==6)F().mode=7;
    if(changeFrame && event==14)F().firstTime.current=30;
}
AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *id,int script)
{Add('L',*id,script);assert(id==&F().menuId.value);return AnimationVmId(0x1000+script);}
void __stdcall ClearSecondaryAnimationFlagBit1(const unsigned int *id){Add('B',*id);}
void __stdcall QueueMenuSound(int sound){Add('S',sound);}
void SessionReplayOwnerView::RestorePausedSession(){assert(this==Self() && !F().mode);Add('R');}
ReplaySessionView *__stdcall LoadReplayMenuSlot(const char *filename)
{
    ++loads;char expectedName[64];sprintf(expectedName,"th12_%02d.rpy",F().mode==10?3:loads);
    assert(!strcmp(filename,expectedName));Add('F',loads);
    if(loads==loadFailure)throw loads;
    if(changeSave){assert(F().mode==10 && F().replays[2]==reinterpret_cast<ReplaySessionView *>(0x10200));F().first.position.current=9;}
    return reinterpret_cast<ReplaySessionView *>(0x20000+(loads-1)*0x100);
}
void __stdcall DeleteReplayMenuSlot(ReplaySessionView *replay)
{
    Add('D',reinterpret_cast<int>(replay));++deletes;
    assert(F().mode==14 || F().mode==10);
    if(deletes==deleteFailure)throw deletes;
}
int __fastcall SaveReplayMenuSlot(const char *filename,const char *name,int flag)
{
    assert(!strcmp(filename,"th12_03.rpy") && name==F().name && !strcmp(name,"ABCDEFGH") && flag==1);
    assert(F().replays[2]==reinterpret_cast<ReplaySessionView *>(0x10200));Add('W',flag);
    if(changeSave){F().first.position.current=5;g_SessionOwner4510=owners[1].bytes;g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspaces[1]);}
    return -1; // Result is deliberately ignored by this native caller.
}
extern "C" __time64_t __cdecl _time64(__time64_t *destination)
{
    Add('T');assert(destination==reinterpret_cast<__time64_t *>(headers[0]+0x0c));*destination=123456789;
    if(changeHeader){g_ReplaySession->payload=headers[1];g_ReplaySession=reinterpret_cast<ReplaySessionView *>(recording[1].bytes);g_ReplaySession->payload=headers[0];}
    return *destination;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Idle(0,30);Idle(11,30);Idle(0xffffffffu,30);
    Idle(1,9);Idle(2,9);Idle(4,11);Idle(5,19);Idle(6,19);Idle(7,19);Idle(8,19);Idle(9,9);Idle(10,9);
    Entry(1,0);Entry(1,-1);Entry(2,0);
    for(int i=0;i<4;++i){Confirm(i,0);Confirm(i,-1);}Confirm(1,0,true);
    Setup(3);g_InputState.pressed=0x10;Snapshot();E().first.position.previous=0;E().first.position.current=3;Run();Op(0,'E',41,10);Op(1,'S',10);
    Setup(3);g_InputState.pressed=0x10;g_InputState.repeat=0x20;Snapshot();E().first.position.previous=0;Run();assert(!count);
    Setup(3);g_InputState.pressed=0x210100;Snapshot();E().first.position.previous=0;E().first.position.current=0;E().mode=4;Reset();Run();assert(count==9);Op(0,'S',7);Op(1,'L',41,93);Op(2,'E',0x105d,6);Op(3,'E',43,1);Op(4,'S',7);Op(5,'L',41,91);Op(6,'E',0x105b,6);Op(7,'E',43,1);Op(8,'E',41,1);
    Setup(5,20);Snapshot();Push(1,2);Run();assert(count==1);Op(0,'E',41,14);
    Confirmation(5,0,1);Confirmation(7,0,1);Confirmation(5,1,1);Confirmation(7,0,2);Confirmation(5,1,2);
    Setup(5,30);g_InputState.pressed=1;changeMode=true;Snapshot();E().first.position.previous=0;E().mode=8;Reset();Run();assert(count==4);Op(3,'S',7);
    Setup(5,20);changeFrame=true;Snapshot();Push(1,2);E().firstTime.current=30;E().first.position.previous=1;Run();assert(count==2);Op(0,'E',41,14);Op(1,'E',41,16);
    Unwind(0);Unwind(1);
    for(int selected=0;selected<4;++selected)
    {
        Setup(4,12);F().first.position.current=selected;Snapshot();E().mode=0;Run();
        if(selected==0){assert(count==1);Op(0,'R');}
        else if(selected==2)assert(!count);
        else{assert(count==2);Op(0,'E',43,1);Op(1,'E',41,1);assert(At<int>(&g_MainRuntime,0x558)==(selected==1?4:10));}
    }
    Setup(4,12);F().first.position.current=1;g_MainRuntime.flags=0x2000;Snapshot();E().mode=0;Run();assert(At<int>(&g_MainRuntime,0x558)==2);
    Setup(4,12);F().first.position.current=3;g_MainRuntime.flags=0x2000;g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[1]);Snapshot();E().mode=0;Run();assert(At<int>(&g_MainRuntime,0x558)==11);
    LoadSlots(0);LoadSlots(3);NameEntry(false,false,false,false);NameEntry(true,true,false,true);NameEntry(false,true,true,false);CancelSlots(0);CancelSlots(3);
    Grid(0,0x40,0,12);Grid(12,0x80,0,0);Grid(0,0x10,0,78);Grid(78,0,0x20,0);Grid(13,0xc0,0,13);
    Character(0,0,1);Character(1,7,1);Character(2,8,1);Character(88,0,1);Character(88,7,1);Character(88,8,1);
    Character(89,3,3);Character(89,0,3);Character(0,0,3);Character(0,0,2);Character(0,3,2);Save(false);Save(true);
    printf("Replay pause state-handler protocols passed (%d cases)\n",cases);
    return 0;
}
