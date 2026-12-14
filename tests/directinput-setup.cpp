#include "DirectInputSetup.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
unsigned int g_InputRuntimeFlags;
DirectInput8View *g_DirectInput8;
DirectInputDeviceView *g_KeyboardDevice, *g_JoystickDevice;
int g_EnumeratedJoystickIndex;
DirectInputCapabilitiesView g_DirectInputCapabilities;
HWND g_InputWindow;
HINSTANCE g_InputInstance;
ErrorLogBufferView g_RuntimeLog;
// Synthetic identities; no original SDK/game data is embedded in this test.
const unsigned char g_DirectInputIID[] = {1}, g_KeyboardGuid[] = {2};
const unsigned char g_KeyboardDataFormat[] = {3}, g_JoystickDataFormat[] = {4};
const char g_InputCreateFailureMessage[] = "create failed\n";
const char g_KeyboardFormatFailureMessage[] = "format failed\n";
const char g_KeyboardCoopFailureMessage[] = "coop failed\n";
const char g_KeyboardAcquireMessage[] = "keyboard acquire\n";
const char g_JoystickEnumeratedMessage[] = "joystick enumerated\n";

namespace
{
DirectInput8Methods inputMethods;
DirectInputSetupMethods deviceMethods;
DirectInput8View input;
DirectInputDeviceView keyboard, joystick;
InputDeviceOwnerView *owner;
HRESULT createInputResult, createKeyboardResult, createPadResult;
HRESULT keyboardFormatResult, keyboardCoopResult, propertyResult;
bool offerPad, writePadOnFailure, clearOnFailure;
const void *expectedPadGuid;
char events[128]; int eventCount;
void Event(char event) { events[eventCount++]=event; events[eventCount]=0; }
ULONG __stdcall ReleaseInput(DirectInput8View *self)
{
    assert(self==&input); Event('I'); return 0;
}
ULONG __stdcall ReleaseDevice(DirectInputDeviceView *self)
{
    assert(self==&keyboard); Event('K'); return 0;
}
HRESULT __stdcall CreateDevice(DirectInput8View *self, const void *guid,
    DirectInputDeviceView **output, void *outer)
{
    assert(self==&input && !outer);
    if (guid==g_KeyboardGuid)
    {
        Event('k'); assert(output==&owner->keyboard);
        if (SUCCEEDED(createKeyboardResult)) *output=&keyboard;
        else if (clearOnFailure) owner->directInput8=0;
        return createKeyboardResult;
    }
    Event('p'); assert(output==&g_JoystickDevice && guid==expectedPadGuid);
    if (SUCCEEDED(createPadResult) || writePadOnFailure) *output=&joystick;
    return createPadResult;
}
HRESULT __stdcall Format(DirectInputDeviceView *self, const void *format)
{
    if (self==&keyboard)
    {
        Event('f'); assert(format==g_KeyboardDataFormat);
        if (FAILED(keyboardFormatResult) && clearOnFailure)
            owner->keyboard=0,owner->directInput8=0;
        return keyboardFormatResult;
    }
    assert(self==&joystick && format==g_JoystickDataFormat); Event('F'); return E_FAIL;
}
HRESULT __stdcall Cooperative(DirectInputDeviceView *self, HWND window, DWORD flags)
{
    assert(window==g_InputWindow);
    if (self==&keyboard)
    {
        Event('c'); assert(flags==0x16);
        if (FAILED(keyboardCoopResult) && clearOnFailure)
            owner->keyboard=0,owner->directInput8=0;
        return keyboardCoopResult;
    }
    assert(self==&joystick && flags==10); Event('C'); return E_FAIL;
}
HRESULT __stdcall Acquire(DirectInputDeviceView *self)
{
    assert(self==&keyboard); Event('a'); return E_FAIL; // Deliberately ignored.
}
HRESULT __stdcall Capabilities(DirectInputDeviceView *self, DirectInputCapabilitiesView *caps)
{
    assert(self==&joystick && caps==&g_DirectInputCapabilities && caps->size==0x2c);
    Event('b'); caps->unknown004[0]=0x5a; return E_FAIL;
}
HRESULT __stdcall Property(DirectInputDeviceView *self, const void *property,
    const DirectInputAxisRangeView *range)
{
    assert(self==&joystick && property==reinterpret_cast<const void *>(4));
    assert(range->size==24 && range->headerSize==16 && range->how==2);
    assert(range->object==0x123403 && range->minimum==-1000 && range->maximum==1000);
    Event('r'); return propertyResult;
}
HRESULT __stdcall Objects(DirectInputDeviceView *self,
    BOOL (__stdcall *callback)(const DirectInputObjectView *,void *), void *context, DWORD flags)
{
    assert(self==&joystick && callback==EnumerateJoystickAxis && !context && !flags);
    assert(g_EnumeratedJoystickIndex==0); Event('o');
    DirectInputObjectView object; memset(&object,0,sizeof(object));
    object.type=0x123403; assert(callback(&object,context)==TRUE); return E_FAIL;
}
HRESULT __stdcall Devices(DirectInput8View *self, DWORD kind,
    BOOL (__stdcall *callback)(const unsigned char *,void *),void *context,DWORD flags)
{
    assert(self==&input && kind==4 && callback==EnumerateJoystickDevice && !context && flags==1);
    Event('e');
    if (offerPad)
    {
        unsigned char description[20]={0};
        expectedPadGuid=description+4;
        assert(callback(description,context)==TRUE);
        assert(callback(description,context)==FALSE);
        // Existing standalone declarations project native runtime members.
        // Fixture coordination mirrors them; this is not product alias closure.
        owner->joystick=g_JoystickDevice;
    }
    g_KeyboardDevice=owner->keyboard;
    return E_FAIL;
}
void Reset()
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    owner=reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime);
    memset(&g_RuntimeLog,0,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;
    g_InputRuntimeFlags=0;g_DirectInput8=0;g_KeyboardDevice=g_JoystickDevice=0;
    g_EnumeratedJoystickIndex=99;memset(&g_DirectInputCapabilities,0xcc,sizeof(g_DirectInputCapabilities));
    createInputResult=createKeyboardResult=createPadResult=keyboardFormatResult=keyboardCoopResult=propertyResult=S_OK;
    offerPad=writePadOnFailure=clearOnFailure=false;eventCount=0;events[0]=0;
    expectedPadGuid=0;
    input.vtable=&inputMethods;
    keyboard.vtable=joystick.vtable=reinterpret_cast<DirectInputDeviceVtableView *>(&deviceMethods);
}
void Expect(const char *sequence,const char *log)
{
    assert(strcmp(events,sequence)==0);assert(strcmp(g_RuntimeLog.buffer.text,log)==0);
}
}
extern "C" HRESULT __stdcall DirectInput8Create(HINSTANCE instance,DWORD version,
    const void *iid,void **output,void *outer)
{
    assert(instance==g_InputInstance && version==0x800 && iid==g_DirectInputIID && !outer);
    assert(output==reinterpret_cast<void **>(&owner->directInput8));
    Event('i');*output=&input;g_DirectInput8=&input;return createInputResult;
}
int main()
{
    inputMethods.Release=ReleaseInput;inputMethods.CreateDevice=CreateDevice;inputMethods.EnumDevices=Devices;
    deviceMethods.Release=ReleaseDevice;deviceMethods.SetDataFormat=Format;
    deviceMethods.SetCooperativeLevel=Cooperative;deviceMethods.Acquire=Acquire;
    deviceMethods.GetCapabilities=Capabilities;deviceMethods.EnumObjects=Objects;deviceMethods.SetProperty=Property;
    g_InputWindow=reinterpret_cast<HWND>(0x1234);g_InputInstance=reinterpret_cast<HINSTANCE>(0x5678);
    Reset();owner->configurationFlags=8;assert(InitializeDirectInputDevices(owner)==-1);Expect("","");
    Reset();createInputResult=E_FAIL;assert(InitializeDirectInputDevices(owner)==-1);
    assert(!owner->directInput8);Expect("i","create failed\n");
    Reset();createKeyboardResult=E_FAIL;assert(InitializeDirectInputDevices(owner)==-1);
    assert(!owner->directInput8);Expect("ikI","create failed\n");
    Reset();keyboardFormatResult=E_FAIL;assert(InitializeDirectInputDevices(owner)==-1);
    assert(!owner->keyboard && !owner->directInput8);Expect("ikfKI","format failed\n");
    Reset();keyboardCoopResult=E_FAIL;assert(InitializeDirectInputDevices(owner)==-1);
    assert(!owner->keyboard && !owner->directInput8);Expect("ikfcKI","coop failed\n");
    // COM callbacks can replace/clear fields. Cleanup must reread them.
    Reset();clearOnFailure=true;createKeyboardResult=E_FAIL;
    assert(InitializeDirectInputDevices(owner)==-1);Expect("ik","create failed\n");
    Reset();clearOnFailure=true;keyboardFormatResult=E_FAIL;
    assert(InitializeDirectInputDevices(owner)==-1);Expect("ikf","format failed\n");
    Reset();clearOnFailure=true;keyboardCoopResult=E_FAIL;
    assert(InitializeDirectInputDevices(owner)==-1);Expect("ikfc","coop failed\n");
    Reset();assert(InitializeDirectInputDevices(owner)==0);Expect("ikfcae","keyboard acquire\n");
    Reset();offerPad=true;assert(InitializeDirectInputDevices(owner)==0);
    Expect("ikfcaepFCbor","keyboard acquire\njoystick enumerated\n");
    assert(g_DirectInputCapabilities.unknown004[0]==0x5a);
    // A receiver-taking call must use that owner's slots, not the runtime root.
    Reset(); InputDeviceOwnerView independentOwner;
    memset(&independentOwner,0,sizeof(independentOwner)); owner=&independentOwner;
    g_InputInstance=reinterpret_cast<HINSTANCE>(0x7654);
    assert(InitializeDirectInputDevices(owner)==0);Expect("ikfcae","keyboard acquire\n");
    assert(independentOwner.directInput8==&input && independentOwner.keyboard==&keyboard);
    assert(!reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime)->directInput8);
    assert(!reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime)->keyboard);
    independentOwner.ReleaseDirectInput8();
    assert(!independentOwner.directInput8);Expect("ikfcaeI","keyboard acquire\n");
    // Device callback ignores HRESULT, preserves continuation after success,
    // and stops before creating again when the only slot is occupied.
    unsigned char description[20]={0};
    Reset();g_DirectInput8=&input;createPadResult=E_FAIL;
    expectedPadGuid=description+4;
    assert(EnumerateJoystickDevice(description,0)==TRUE && !g_JoystickDevice);
    assert(EnumerateJoystickDevice(description,0)==TRUE);Expect("pp","");
    writePadOnFailure=true;assert(EnumerateJoystickDevice(description,0)==TRUE);
    assert(g_JoystickDevice==&joystick && EnumerateJoystickDevice(description,0)==FALSE);Expect("ppp","");
    DirectInputObjectView object;memset(&object,0,sizeof(object));
    object.type=0x123400;assert(EnumerateJoystickAxis(&object,0)==TRUE);Expect("ppp","");
    g_EnumeratedJoystickIndex=0;object.type=0x123403;propertyResult=E_FAIL;
    assert(EnumerateJoystickAxis(&object,0)==FALSE);propertyResult=S_OK;
    assert(EnumerateJoystickAxis(&object,0)==TRUE);Expect("ppprr","");
    // Existing pointers determine availability even when setup is disabled.
    for (unsigned int mask=0;mask<4;++mask)
    {
        Reset();owner->configurationFlags=8;g_InputRuntimeFlags=0x13c55;
        g_KeyboardDevice=(mask&1)?&keyboard:0;g_JoystickDevice=(mask&2)?&joystick:0;
        unsigned int expected=(0x13c55&~0xc00)|((mask&1)<<10)|((mask&2)<<10);
        assert(InitializeInputDevices()==expected && g_InputRuntimeFlags==expected);Expect("","");
        g_InputRuntimeFlags=0x13c55;
        assert(InitializeInputDevicesAlternate()==expected && g_InputRuntimeFlags==expected);Expect("","");
    }
    Reset();offerPad=true;assert(InitializeInputDevices()==0xc00);Expect("ikfcaepFCbor","keyboard acquire\njoystick enumerated\n");
    Reset();offerPad=true;assert(InitializeInputDevicesAlternate()==0xc00);Expect("ikfcaepFCbor","keyboard acquire\njoystick enumerated\n");
    Reset();owner->directInput8=&input;owner->ReleaseDirectInput8();owner->ReleaseDirectInput8();
    assert(!owner->directInput8);Expect("I","");
    return 0;
}
