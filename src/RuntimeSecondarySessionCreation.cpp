#include "RuntimeModeTransition.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "RuntimeSessionRelease.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include <d3d9.h>
#include <new>
#include <string.h>

namespace
{
// Native construction initializes the embedded timer flag and configuration
// before clearing the complete session. Preserve the actual member call.
struct SecondarySessionTimerStorage
{
    unsigned char unknown000[0x20];
    unsigned int timerFlags;
    SecondarySessionTimerStorage() { timerFlags &= ~1u; }
};
struct SecondarySessionStorage : SecondarySessionTimerStorage
{
    ReplaySettingsSnapshotView snapshot;
    unsigned int flags;
    unsigned char unknown064[0x10];
    int mode;
    SecondarySessionStorage()
    {
        memset(this, 0, sizeof(*this));
    }
};
typedef char SecondarySessionStorageLayout[(sizeof(SecondarySessionStorage)==0x78 &&
    offsetof(SecondarySessionStorage,snapshot)==0x24 && offsetof(SecondarySessionStorage,flags)==0x60 &&
    offsetof(SecondarySessionStorage,mode)==0x74)?1:-1];
}

SecondaryDialogueSessionView *__stdcall CreateSecondarySession(int mode)
{
    SecondarySessionStorage *session = new SecondarySessionStorage;
    IDirect3DDevice9 *device = static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
    g_RuntimeSceneLoading = 0;
    device->EvictManagedResources();
    session->flags |= 4;
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(session);
    session->mode = mode;
    LaunchRuntimeSessionWorker();
    return reinterpret_cast<SecondaryDialogueSessionView *>(session);
}
