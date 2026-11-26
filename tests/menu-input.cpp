#include "MenuJoystick.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
JoystickBindingsView g_JoystickBindings;
float g_AnimationTimeScale=1.0f;
unsigned int g_InputRuntimeFlags;
int g_KeyboardPollingEnabled;
DirectInputDeviceView *g_KeyboardDevice;

namespace
{
MenuJoystickView *menu;
unsigned char buttons[128];
char calls[128];int callCount,displayCount,highlightCount,pollCount;
int sounds[16],soundCount,events[16],eventCount;
bool changeBindingsOnCreate;
void Call(char value){assert(callCount<127);calls[callCount++]=value;calls[callCount]=0;}
void ClearCalls()
{
    callCount=displayCount=highlightCount=pollCount=soundCount=eventCount=0;calls[0]=0;
}
void Reset()
{
    memset(menu,0,sizeof(*menu));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&g_InputState,0,sizeof(g_InputState));memset(buttons,0,sizeof(buttons));
    g_JoystickBindings.fire=0;g_JoystickBindings.bomb=1;g_JoystickBindings.slow=2;
    g_JoystickBindings.pause=4;g_JoystickBindings.skip=3;
    for(int i=0;i<4;++i)g_JoystickBindings.unknown008[i]=static_cast<short>(0x1200+i);
    menu->selection.wrapEnabled=1;menu->selection.position.count=7;
    menu->time.flags=1;menu->time.scale=&g_AnimationTimeScale;
    menu->page=4;menu->state=2;menu->rootVmId=77;
    menu->joystickBindings[0]=0;menu->joystickBindings[1]=1;menu->joystickBindings[2]=2;
    menu->joystickBindings[3]=4;menu->joystickBindings[4]=3;
    ClearCalls();changeBindingsOnCreate=false;
}
void Expect(const char *value){assert(strcmp(calls,value)==0);}
struct GuardedKeys {unsigned int before;unsigned char keys[256];unsigned int after;};
DirectInputDeviceVtableView keyboardMethods;
DirectInputDeviceView keyboard, replacement;
HRESULT keyboardResult;
bool publishReplacement,writeKeyboard,win32Success;
int win32Calls,keyboardCalls,acquireCalls;
DirectInputDeviceView *acquiredDevice;
void CheckZero(const unsigned char *output){for(int i=0;i<256;++i)assert(output[i]==0);}
HRESULT __stdcall KeyboardState(DirectInputDeviceView *self,DWORD size,void *output)
{
    assert(self==&keyboard && size==256);CheckZero(static_cast<unsigned char *>(output));++keyboardCalls;
    if(writeKeyboard)static_cast<unsigned char *>(output)[37]=0x80;
    if(publishReplacement)g_KeyboardDevice=&replacement;
    return keyboardResult;
}
HRESULT __stdcall Acquire(DirectInputDeviceView *self){++acquireCalls;acquiredDevice=self;return E_FAIL;}
void KeyboardReset(GuardedKeys &output)
{
    memset(&output,0xa5,sizeof(output));g_KeyboardPollingEnabled=1;g_InputRuntimeFlags=0;
    keyboard.vtable=replacement.vtable=&keyboardMethods;g_KeyboardDevice=&keyboard;
    keyboardMethods.GetDeviceState=KeyboardState;keyboardMethods.Acquire=Acquire;
    keyboardResult=S_OK;publishReplacement=false;writeKeyboard=true;win32Success=true;
    win32Calls=keyboardCalls=acquireCalls=0;acquiredDevice=0;
}
void Canaries(const GuardedKeys &output){assert(output.before==0xa5a5a5a5 && output.after==0xa5a5a5a5);}
}
void __stdcall ApplyMenuJoystickBindings(MenuJoystickView *self){assert(self==menu);++displayCount;Call('D');}
void __stdcall HighlightMenuJoystickSelection(MenuJoystickView *self){assert(self==menu);++highlightCount;Call('H');}
void __stdcall QueueMenuSound(int value){assert(soundCount<16);sounds[soundCount++]=value;Call('S');}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(id.value==77 && eventCount<16);events[eventCount++]=event;Call('V');
}
void __stdcall SignalAndExecuteAnimationEvent(AnimationVmId id,short event)
{
    assert(id.value==77 && event==3);Call('A');
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file,int script,int layer,
    const CameraVector *position,unsigned int flags)
{
    assert(file==menu->file && script==2 && layer==0x17 && !position && flags==0);Call('C');
    if(changeBindingsOnCreate)g_JoystickBindings.fire=12;
    return AnimationVmId(77);
}
unsigned char *PollJoystickButtons(){++pollCount;Call('P');return buttons;}
extern "C" BOOL WINAPI GetKeyboardState(PBYTE output)
{
    ++win32Calls;CheckZero(output);if(writeKeyboard)output[65]=0x80;return win32Success?TRUE:FALSE;
}
int main()
{
    menu=static_cast<MenuJoystickView *>(calloc(1,sizeof(MenuJoystickView)));assert(menu);
    // Stack saves occur before the depth saturates; a saturated push overwrites
    // slot15. Pop at depth0 still restores slot0. Previous remains untouched.
    MenuSelectionView selection;memset(&selection,0,sizeof(selection));
    selection.position.current=2;selection.position.count=7;selection.position.previous=99;
    selection.excludedCount=3;PushMenuSelection(&selection);
    assert(selection.depth==1 && selection.savedCurrent[0]==2 && selection.savedCount[0]==7 && !selection.excludedCount);
    selection.position.current=5;selection.position.count=9;PushMenuSelection(&selection);
    selection.position.current=0;selection.position.count=0;PopMenuSelection(&selection);
    assert(selection.depth==1 && selection.position.current==5 && selection.position.count==9 && selection.position.previous==99);
    PopMenuSelection(&selection);PopMenuSelection(&selection);
    assert(selection.depth==0 && selection.position.current==2 && selection.position.count==7);
    selection.depth=15;selection.position.current=8;PushMenuSelection(&selection);
    assert(selection.depth==15 && selection.savedCurrent[15]==8);
    selection.position.count=7;selection.position.current=0;selection.wrapEnabled=1;
    assert(MoveMenuSelection(&selection,-1)==6);assert(MoveMenuSelection(&selection,17)==2);
    assert(MoveMenuSelection(&selection,-17)==6);
    selection.wrapEnabled=0;assert(MoveMenuSelection(&selection,1)==6);
    selection.position.current=0;assert(MoveMenuSelection(&selection,-1)==0);
    selection.wrapEnabled=1;selection.excluded[0]=1;selection.excluded[1]=2;selection.excludedCount=2;
    assert(MoveMenuSelection(&selection,1)==3);
    selection.position.count=0;selection.position.current=-4;assert(MoveMenuSelection(&selection,1)==-4);
    selection.position.count=-1;assert(MoveMenuSelection(&selection,1)==-4);
    Reset();menu->page=8;menu->previousPage=5;menu->time.flags=0x20;menu->time.scale=0;
    menu->time.current=55;menu->time.fraction=0.5f;SetConfigurationMenuState(menu,3);
    assert(menu->state==3 && menu->page==8 && menu->previousPage==5);
    assert(menu->time.previous==-1 && !menu->time.current && menu->time.fraction==0 && menu->time.flags==0x21 && menu->time.scale==&g_AnimationTimeScale);
    float alternateScale=2;menu->time.scale=&alternateScale;menu->time.current=8;SetConfigurationMenuPage(menu,4);
    assert(menu->previousPage==8 && menu->page==4 && !menu->state && menu->time.previous==-1 && !menu->time.current && menu->time.scale==&alternateScale);
    Reset();AssignMenuJoystickButton(menu,1,3);Expect("DS");
    assert(menu->joystickBindings[1]==3 && menu->joystickBindings[4]==1 && sounds[0]==7);
    ClearCalls();AssignMenuJoystickButton(menu,1,3);Expect("");
    for(int slot=0;slot<5;++slot)
    {
        Reset();for(int j=0;j<5;++j)menu->joystickBindings[j]=7;
        menu->joystickBindings[slot]=11;AssignMenuJoystickButton(menu,slot,7);
        for(int j=0;j<5;++j)assert(menu->joystickBindings[j]==(j==slot?7:11));
        Expect("DS");
    }
    Reset();menu->state=0;changeBindingsOnCreate=true;assert(UpdateMenuJoystickPage(menu)==1);Expect("CD");
    assert(menu->state==1 && menu->selection.position.count==7 && menu->selection.position.current==0 && menu->rootVmId==77 && menu->joystickBindings[0]==12);
    ClearCalls();menu->time.current=6;UpdateMenuJoystickPage(menu);Expect("");
    menu->time.current=7;UpdateMenuJoystickPage(menu);Expect("AVH");
    assert(menu->state==2 && !menu->time.current && events[0]==0x11);
    Reset();g_InputState.pressed=0x10;UpdateMenuJoystickPage(menu);Expect("SAVHP");
    assert(menu->selection.position.current==6 && sounds[0]==10 && events[0]==13);
    Reset();menu->selection.position.current=2;g_InputState.pressed=0x10;g_InputState.repeat=0x20;
    UpdateMenuJoystickPage(menu);Expect("P");assert(menu->selection.position.current==2);
    Reset();menu->selection.position.current=1;buttons[3]=buttons[8]=0x80;UpdateMenuJoystickPage(menu);Expect("PDS");
    assert(menu->joystickBindings[1]==3 && menu->joystickBindings[4]==1);
    Reset();buttons[31]=buttons[127]=0x80;UpdateMenuJoystickPage(menu);Expect("P");assert(!displayCount);
    Reset();menu->selection.position.current=5;menu->joystickBindings[0]=30;g_InputState.pressed=1;
    UpdateMenuJoystickPage(menu);Expect("PDS");assert(menu->joystickBindings[0]==g_JoystickBindings.fire && menu->state==2 && sounds[0]==7);
    Reset();menu->selection.position.current=6;menu->joystickBindings[0]=30;
    memset(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x1cc,0xcc,18);
    g_InputState.pressed=0x103;UpdateMenuJoystickPage(menu);Expect("PDSV");
    assert(g_JoystickBindings.fire==0 && menu->joystickBindings[0]==0 && menu->state==4 && sounds[0]==9 && events[0]==6);
    for(int i=0;i<18;++i)assert(reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1cc+i]==0xcc);
    Reset();menu->selection.position.current=6;menu->joystickBindings[0]=30;
    reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1cb]=0x5a;
    reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1de]=0xa5;
    g_InputState.pressed=0x80000;UpdateMenuJoystickPage(menu);Expect("PSV");
    assert(menu->state==4 && g_JoystickBindings.fire==30 && sounds[0]==9 && events[0]==6);
    assert(memcmp(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x1cc,&g_JoystickBindings,18)==0);
    assert(reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1cb]==0x5a && reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1de]==0xa5);
    ClearCalls();menu->time.current=9;UpdateMenuJoystickPage(menu);Expect("");assert(menu->state==4);
    menu->selection.depth=1;menu->selection.savedCurrent[0]=3;menu->selection.savedCount[0]=8;
    menu->time.current=10;UpdateMenuJoystickPage(menu);Expect("");
    assert(menu->page==3 && menu->previousPage==4 && menu->state==0 && menu->selection.position.current==3 && menu->selection.position.count==8 && menu->selection.depth==0);
    Reset();menu->state=3;UpdateMenuJoystickPage(menu);Expect("");
    menu->state=-1;UpdateMenuJoystickPage(menu);menu->state=5;UpdateMenuJoystickPage(menu);Expect("");
    // Snapshot output is cleared before either backend, and failure keeps the
    // backend kind and any API-written bytes. No same-call state retry occurs.
    GuardedKeys output;KeyboardReset(output);g_KeyboardPollingEnabled=0;
    assert(ReadMenuKeyboardSnapshot(output.keys)==0);CheckZero(output.keys);Canaries(output);assert(!win32Calls && !keyboardCalls);
    KeyboardReset(output);assert(ReadMenuKeyboardSnapshot(output.keys)==2 && output.keys[65]==0x80);Canaries(output);
    KeyboardReset(output);win32Success=false;writeKeyboard=false;
    assert(ReadMenuKeyboardSnapshot(output.keys)==2);CheckZero(output.keys);assert(win32Calls==1);
    KeyboardReset(output);g_InputRuntimeFlags=0x400;assert(ReadMenuKeyboardSnapshot(output.keys)==1 && output.keys[37]==0x80 && !acquireCalls);Canaries(output);
    HRESULT failures[]={static_cast<HRESULT>(0x8007001e),E_FAIL,S_FALSE};
    for(int i=0;i<3;++i)
    {
        KeyboardReset(output);g_InputRuntimeFlags=0x400;keyboardResult=failures[i];publishReplacement=true;
        assert(ReadMenuKeyboardSnapshot(output.keys)==1 && output.keys[37]==0x80);
        assert(keyboardCalls==1 && acquireCalls==1 && acquiredDevice==&replacement);Canaries(output);
    }
    free(menu);return 0;
}
