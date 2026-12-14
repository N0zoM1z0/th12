#include "DirectInputSetup.hpp"

// Preserve the receiver-taking setup and its real release call. The global
// availability wrapper is retained as another entry into the same owner.
extern "C" int __stdcall DirectInputOwnerProbe(InputDeviceOwnerView *owner, int operation)
{
    if (operation == 0)
        return InitializeDirectInputDevices(owner);
    return InitializeInputDevices();
}
