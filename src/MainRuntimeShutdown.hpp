#pragma once
#include "DirectInputSetup.hpp"
#include "RuntimeWorker.hpp"

struct SceneAnimationVmView;

// Separate projection of existing runtime storage; not an allocation declaration.
struct RuntimeShutdownStateView
{
    unsigned char unknown000[0x1bc];
    SceneAnimationVmView *firstVm, *secondVm, *thirdVm;
    unsigned char unknown1c8[0x7f0 - 0x1c8];
    RuntimeWorkerView worker;
    unsigned char unknown80c[0x9a4 - 0x80c];
    void *temporary;
};
typedef char RuntimeShutdownOffsets[(offsetof(RuntimeShutdownStateView, firstVm) == 0x1bc &&
    offsetof(RuntimeShutdownStateView, secondVm) == 0x1c0 &&
    offsetof(RuntimeShutdownStateView, thirdVm) == 0x1c4 &&
    offsetof(RuntimeShutdownStateView, worker) == 0x7f0 &&
    offsetof(RuntimeShutdownStateView, temporary) == 0x9a4) ? 1 : -1];

extern unsigned int g_RuntimeShutdownPhase;
extern const char g_RuntimeShutdownSoundText[];
// Native zero-input boundary at 0042F830; four owned destructor bodies remain open.
void __cdecl ReleaseRuntimeSceneOwners();
int __stdcall ShutdownMainRuntime(InputDeviceOwnerView *self);
