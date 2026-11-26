#include "JoystickInput.hpp"
#include "JoystickButtons.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <string.h>

unsigned int g_InputRuntimeFlags;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
JOYCAPSA g_JoystickCapabilities;
JoystickBindingsView g_JoystickBindings;
DirectInputDeviceView *g_JoystickDevice;
unsigned char g_JoystickButtonState[128];
ErrorLogBufferView g_RuntimeLog;
const char g_InputAcquireMessage[] = "error : DIERR_INPUTLOST %d\\r\\n";
const char g_JoystickUnavailableMessage[] = "test joystick unavailable\n";

namespace
{
JOYINFOEX position;
JOYCAPSA capabilities;
MMRESULT positionResults[2], capabilitiesResult;
int positionCalls, capabilityCalls;
UINT lastPositionId, lastCapabilityId;
bool expectClearedInfo;
struct Device
{
    DirectInputDeviceView prefix;
    JoystickState2View state;
    HRESULT pollResult, getResult, acquireResults[4];
    int polls, gets, acquires, acquireLength;
    bool alwaysLost, expectClearedState, writeOnFailure;
    Device *publishOnPoll;
};
DirectInputDeviceVtableView vtable;
HRESULT __stdcall Poll(DirectInputDeviceView *raw)
{
    Device *device = reinterpret_cast<Device *>(raw); ++device->polls;
    if (device->publishOnPoll) g_JoystickDevice = &device->publishOnPoll->prefix;
    return device->pollResult;
}
HRESULT __stdcall Acquire(DirectInputDeviceView *raw)
{
    Device *device = reinterpret_cast<Device *>(raw); int index=device->acquires++;
    if (device->alwaysLost) return static_cast<HRESULT>(0x8007001e);
    return index < device->acquireLength ? device->acquireResults[index] : S_OK;
}
HRESULT __stdcall State(DirectInputDeviceView *raw, DWORD size, void *output)
{
    Device *device = reinterpret_cast<Device *>(raw); ++device->gets;
    assert(size == 0x110 && (reinterpret_cast<unsigned int>(output) & 7) == 0);
    if (device->expectClearedState)
        for (unsigned int i=0;i<size;++i) assert(static_cast<unsigned char *>(output)[i] == 0);
    if (SUCCEEDED(device->getResult) || device->writeOnFailure)
        memcpy(output, &device->state, sizeof(device->state));
    return device->getResult;
}
void InitializeDevice(Device &device)
{
    memset(&device,0,sizeof(device)); device.prefix.vtable=&vtable;
    device.expectClearedState=true;
}
void Backend(unsigned int flags)
{
    // Keep the two existing partial runtime projections numerically consistent
    // at their shared native flag field. No storage-alias claim is made here.
    g_InputRuntimeFlags=flags; g_MainRuntime.flags=flags;
}
void DisableBindings()
{
    g_JoystickBindings.fire = g_JoystickBindings.bomb = g_JoystickBindings.slow = -1;
    g_JoystickBindings.pause = g_JoystickBindings.skip = -1;
}
void Reset()
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime)); Backend(0);
    memset(&g_InputState,0,sizeof(g_InputState));
    memset(&g_RuntimeLog,0,sizeof(g_RuntimeLog)); g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;
    memset(&position,0,sizeof(position)); position.dwXpos=position.dwYpos=500;
    memset(&capabilities,0,sizeof(capabilities));
    capabilities.wXmin=capabilities.wYmin=100; capabilities.wXmax=capabilities.wYmax=900;
    g_JoystickCapabilities=capabilities;
    positionCalls=capabilityCalls=0; positionResults[0]=positionResults[1]=capabilitiesResult=0;
    expectClearedInfo=true;
    g_JoystickBindings.fire=0; g_JoystickBindings.bomb=1; g_JoystickBindings.slow=2;
    g_JoystickBindings.skip=3; g_JoystickBindings.pause=4;
    JoystickConfigurationView &configuration=*reinterpret_cast<JoystickConfigurationView *>(&g_MainRuntime);
    configuration.thresholdX=configuration.thresholdY=100;
    g_JoystickDevice=0;
}
}

// The test driver uses the SDK's _WINMM_ switch to link these explicit API
// fixtures. Canonical compilation retains actual DLL imports and native IATs.
extern "C" MMRESULT WINAPI joyGetPosEx(UINT id, LPJOYINFOEX info)
{
    assert(id < 2 && info->dwSize == sizeof(*info) && info->dwFlags == 0xff);
    if (expectClearedInfo)
        for(unsigned int i=8;i<sizeof(*info);++i) assert(reinterpret_cast<unsigned char *>(info)[i]==0);
    ++positionCalls; lastPositionId=id;
    if (!positionResults[id]) *info=position;
    return positionResults[id];
}
extern "C" MMRESULT WINAPI joyGetDevCapsA(UINT_PTR id, LPJOYCAPSA caps, UINT size)
{
    assert(size==sizeof(JOYCAPSA)); ++capabilityCalls; lastCapabilityId=static_cast<UINT>(id);
    if (!capabilitiesResult) *caps=capabilities;
    return capabilitiesResult;
}

int main()
{
    vtable.Poll=Poll; vtable.Acquire=Acquire; vtable.GetDeviceState=State;
    struct GuardedDefaults { unsigned int before; InputBindingDefaultsView value; unsigned int after; } defaults;
    memset(&defaults,0xa5,sizeof(defaults));
    assert(defaults.value.InitializeInputBindingDefaults()==&defaults.value);
    for(int i=0;i<0x134;++i) assert(defaults.value.unknown000[i]==0xa5);
    const short expected[9]={0,1,2,4,-1,-1,-1,-1,3};
    assert(memcmp(&defaults.value.bindings,expected,sizeof(expected))==0);
    assert(defaults.before==0xa5a5a5a5 && defaults.after==0xa5a5a5a5);

    Reset(); expectClearedInfo=false;
    assert(InitializeWinmmJoystickCapabilities()==0 && positionCalls==1 && capabilityCalls==1);
    assert(lastPositionId==0 && lastCapabilityId==0 && g_JoystickCapabilities.wXmin==100);
    Reset(); expectClearedInfo=false; positionResults[0]=1;
    assert(InitializeWinmmJoystickCapabilities()==0 && positionCalls==2 && lastPositionId==1);
    assert(capabilityCalls==1 && lastCapabilityId==0);
    Reset(); expectClearedInfo=false; positionResults[0]=positionResults[1]=1;
    assert(InitializeWinmmJoystickCapabilities()==1 && capabilityCalls==0);
    assert(strstr(g_RuntimeLog.buffer.text,"test joystick unavailable")!=0);
    Reset(); expectClearedInfo=false; capabilitiesResult=1; g_JoystickCapabilities.wXmin=777;
    assert(InitializeWinmmJoystickCapabilities()==0 && g_JoystickCapabilities.wXmin==777);

    const unsigned int base=0x40000000;
    Reset(); position.dwButtons=31;
    assert(MergeJoystickInput(base)==(base|0x30b) && lastPositionId==0);
    positionResults[0]=1;
    assert(MergeJoystickInput(base)==base);
    Reset(); DisableBindings(); position.dwXpos=700; position.dwYpos=300;
    assert(MergeJoystickInput(base)==base);
    position.dwXpos=701; position.dwYpos=299;
    assert(MergeJoystickInput(base)==(base|0x90));
    position.dwXpos=299; position.dwYpos=701;
    assert(MergeJoystickInput(base)==(base|0x60));
    position.dwXpos=position.dwYpos=500; position.dwButtons=1; g_JoystickBindings.fire=32;
    assert(MergeJoystickInput(base)==(base|1)); // Native x86 CL shift wraps at32.

    Reset(); Backend(0x800); Device device; InitializeDevice(device);
    g_JoystickDevice=&device.prefix;
    device.state.buttons[0]=device.state.buttons[1]=device.state.buttons[2]=0x80;
    device.state.buttons[3]=device.state.buttons[4]=0x80;
    assert(MergeJoystickInput(base)==(base|0x30b) && positionCalls==0);
    device.state.buttons[1]=0x7f;
    assert(MergeJoystickInput(base)==(base|0x309));
    DisableBindings(); device.state.x=-100; device.state.y=100;
    assert(MergeJoystickInput(base)==base);
    device.state.x=-101; device.state.y=101;
    assert(MergeJoystickInput(base)==(base|0x60));
    device.state.x=101; device.state.y=-101;
    assert(MergeJoystickInput(base)==(base|0x90));
    JoystickConfigurationView &configuration=*reinterpret_cast<JoystickConfigurationView *>(&g_MainRuntime);
    configuration.thresholdX=configuration.thresholdY=-10; device.state.x=device.state.y=0;
    assert(MergeJoystickInput(base)==(base|0xf0));
    configuration.thresholdX=configuration.thresholdY=100;
    g_JoystickBindings.fire=32; device.state.buttons[32]=0x80;
    assert(MergeJoystickInput(base)==(base|1));
    device.getResult=E_FAIL;
    assert(MergeJoystickInput(base)==base);

    InitializeDevice(device); device.pollResult=E_FAIL; g_JoystickDevice=&device.prefix;
    assert(MergeJoystickInput(base)==base && device.acquires==1 && device.gets==0);
    InitializeDevice(device); device.pollResult=E_FAIL; device.acquireLength=3;
    device.acquireResults[0]=device.acquireResults[1]=static_cast<HRESULT>(0x8007001e);
    assert(MergeJoystickInput(base)==base && device.acquires==3 && device.gets==0);
    InitializeDevice(device); device.pollResult=E_FAIL; device.alwaysLost=true;
    assert(MergeJoystickInput(base)==base && device.acquires==401 && device.gets==0);
    Device replacement; InitializeDevice(replacement); InitializeDevice(device);
    device.pollResult=E_FAIL; device.publishOnPoll=&replacement;
    assert(MergeJoystickInput(base)==base && device.acquires==0 && replacement.acquires==1);

    // The existing button-array owner deliberately differs from gameplay merge:
    // it copies deterministic boundary-supplied bytes even on failed state read.
    InitializeDevice(device); g_JoystickDevice=&device.prefix;
    device.expectClearedState=false; device.getResult=E_FAIL; device.writeOnFailure=true;
    device.state.buttons[0]=0x80;
    assert(PollJoystickButtons()==g_JoystickButtonState && g_JoystickButtonState[0]==0x80);
    device.pollResult=E_FAIL; device.alwaysLost=true; device.acquires=0;
    PollJoystickButtons(); assert(device.acquires==401 && g_JoystickButtonState[0]==0);

    Reset(); position.dwButtons=1; position.dwXpos=701;
    g_InputState.current=MergeJoystickInput(0); UpdateInputRepeatState(&g_InputState);
    assert(g_InputState.current==0x81 && g_InputState.pressed==0x81);
    g_InputState.previous=g_InputState.current; position.dwButtons=0; position.dwXpos=500;
    g_InputState.current=MergeJoystickInput(0); UpdateInputRepeatState(&g_InputState);
    assert(g_InputState.released==0x81 && g_InputState.heldFrames[0]==0);
    return 0;
}
