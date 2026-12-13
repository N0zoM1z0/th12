#include "KeyboardInputVariants.hpp"
#include "JoystickInput.hpp"
#include <assert.h>
#include <string.h>

unsigned int g_InputRuntimeFlags;
int g_KeyboardPollingEnabled;
DirectInputDeviceView *g_KeyboardDevice, *g_JoystickDevice;
MainRuntimeView g_MainRuntime;
JOYCAPSA g_JoystickCapabilities;
JoystickBindingsView g_JoystickBindings;
extern const char g_InputAcquireMessage[] = "test acquire";

namespace
{
struct StateStorage
{
    unsigned int before;
    IndexedInputStateSlotView slots[3];
    unsigned int after;
} storage;
BYTE keys[256];
DirectInputDeviceView keyboard, replacement;
DirectInputDeviceVtableView methods;
HRESULT keyboardResult;
bool replaceOnRead;
int keyboardReads, stateReads, acquisitions, joystickReads;
DWORD joystickButtons;

HRESULT __stdcall Read(DirectInputDeviceView *self, DWORD size, void *output)
{
    assert(self == &keyboard && size == 256);
    ++stateReads;
    memcpy(output, keys, sizeof(keys));
    if (replaceOnRead) g_KeyboardDevice = &replacement;
    return keyboardResult;
}
HRESULT __stdcall Acquire(DirectInputDeviceView *self)
{
    assert(self == (replaceOnRead ? &replacement : &keyboard));
    ++acquisitions;
    return E_FAIL;
}
void Reset()
{
    memset(&storage, 0, sizeof(storage));
    storage.before = storage.after = 0x12345678u;
    for (int i = 0; i < 3; ++i)
        memset(storage.slots[i].unknown130, 0x5a, sizeof(storage.slots[i].unknown130));
    memset(keys, 0, sizeof(keys));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&g_JoystickCapabilities, 0, sizeof(g_JoystickCapabilities));
    g_JoystickCapabilities.wXmax = g_JoystickCapabilities.wYmax = 1000;
    memset(&g_JoystickBindings, 0xff, sizeof(g_JoystickBindings));
    g_JoystickBindings.bomb = 0;
    joystickButtons = 1;
    g_InputRuntimeFlags = 0;
    g_KeyboardPollingEnabled = 1;
    g_KeyboardDevice = &keyboard;
    keyboardResult = S_OK;
    replaceOnRead = false;
    keyboardReads = stateReads = acquisitions = joystickReads = 0;
}
void CheckSentinels()
{
    assert(storage.before == 0x12345678u && storage.after == 0x12345678u);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < sizeof(storage.slots[i].unknown130); ++j)
            assert(storage.slots[i].unknown130[j] == 0x5a);
}
void Publish()
{
    Reset();
    storage.slots[1].state.current = 8;
    storage.slots[0].state.current = 0x100;
    storage.slots[2].state.current = 0x200;
    keys['Z'] = 0x80;
    keys[VK_UP] = 0x80;
    keys[VK_NUMPAD3] = 0x80;
    keys[VK_F10] = 0x80;
    keys['X'] = 0x7f;
    StateStorage before = storage;
    assert(ReadCombinedInputButtons() == 0xb3);
    assert(!memcmp(&before, &storage, sizeof(storage)));
    assert(PollIndexedKeyboardInput(1) == 0xb3);
    InputStateView &state = storage.slots[1].state;
    assert(state.previous == 8 && state.current == 0xb3 &&
        state.pressed == 0xb3 && state.released == 8);
    assert(state.heldFrames[0] == 1 && state.heldFrames[1] == 1 && state.heldFrames[3] == 0);
    assert(!memcmp(storage.slots, before.slots, sizeof(storage.slots[0])));
    assert(!memcmp(storage.slots+2, before.slots+2, sizeof(storage.slots[2])));
    for (int i = 0; i < 25; ++i) PollIndexedKeyboardInput(1);
    assert(state.repeat == 0xb3 && state.held == 0xb3 && state.heldFrames[0] == 18);
    assert(PollKeyboardInput() == 0x8000b3u);
    assert(storage.slots[0].state.previous == 0x100 &&
        storage.slots[0].state.current == 0x8000b3u);
    CheckSentinels();
}
void DirectInput()
{
    Reset(); g_InputRuntimeFlags = 0x400;
    keys[0x2c] = keys[0xc8] = keys[0x4f] = keys[0x44] = 0x80;
    assert(ReadCombinedInputButtons() == 0x73);
    assert(PollIndexedKeyboardInput(2) == 0x73);
    assert(PollKeyboardInput() == 0x800073u);
    assert(!keyboardReads && stateReads == 3 && !acquisitions && joystickReads == 3);
    CheckSentinels();

    Reset(); g_InputRuntimeFlags = 0x400; keyboardResult = static_cast<HRESULT>(0x8007001e);
    replaceOnRead = true;
    keys[0x2c] = 0x80;
    assert(ReadCombinedInputButtons() == 2);
    assert(stateReads == 1 && acquisitions == 1 && joystickReads == 1);
    g_KeyboardDevice = &keyboard;
    keyboardResult = S_FALSE;
    assert(PollIndexedKeyboardInput(2) == 2);
    assert(stateReads == 2 && acquisitions == 2 && joystickReads == 2);
    CheckSentinels();

    Reset(); g_KeyboardPollingEnabled = 0;
    assert(ReadCombinedInputButtons() == 2 && PollIndexedKeyboardInput(2) == 2);
    assert(!stateReads && !keyboardReads && !acquisitions && joystickReads == 2);
    CheckSentinels();
}
}

// Test-only projection onto an owned three-slot backing object.
InputStateView *GetInputStateSlots()
{
    return &storage.slots[0].state;
}

extern "C" BOOL WINAPI GetKeyboardState(PBYTE output)
{
    ++keyboardReads;
    memcpy(output, keys, sizeof(keys));
    return FALSE; // The native virtual-key path ignores this result.
}
extern "C" MMRESULT WINAPI joyGetPosEx(UINT id, LPJOYINFOEX info)
{
    assert(!id && info->dwSize == sizeof(*info) && info->dwFlags == 0xff);
    ++joystickReads;
    info->dwButtons = joystickButtons;
    info->dwXpos = info->dwYpos = 500;
    return 0;
}

int main()
{
    methods.GetDeviceState = Read; methods.Acquire = Acquire;
    keyboard.vtable = replacement.vtable = &methods;
    Publish(); DirectInput();
    return 0;
}
