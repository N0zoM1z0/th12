#include "RuntimeSceneStartup.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "MainWindow.hpp"
#include "DirectInputSetup.hpp"
#include "InputBackend.hpp"
#include "SoundQueue.hpp"
#include "AnimationDocument.hpp"

namespace
{
struct RuntimeSceneUpdateFields
{
    unsigned char unknown000[0x7f0];
    RuntimeWorkerView worker;
    int result;
};
struct RuntimeSceneResizeFields
{
    unsigned char unknown000[0x3c];
    int delay;
};
typedef char RuntimeSceneUpdateLayout[(offsetof(RuntimeSceneUpdateFields,worker)==0x7f0 &&
    offsetof(RuntimeSceneUpdateFields,result)==0x80c && offsetof(RuntimeSceneResizeFields,delay)==0x3c)?1:-1];
}

int __fastcall UpdateRuntimeSceneCallback(void *context)
{
    MainRuntimeView *runtime = static_cast<MainRuntimeView *>(context);
    RuntimeSceneUpdateFields &state = *reinterpret_cast<RuntimeSceneUpdateFields *>(runtime);
    if ((runtime->flags & 0x180) == 0x80 && !state.worker.active)
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode = 3;
    ProcessSoundQueue();
    UpdateRuntimeMusicFade();
    PollKeyboardInput();
    if (UpdateAnimationDocumentSlots()) return 4;
    RuntimeSceneResizeFields &resize = *reinterpret_cast<RuntimeSceneResizeFields *>(&g_InputWindow);
    if (!resize.delay || --resize.delay <= 0)
    {
        if (g_InputState.pressed & 0x800000u)
        {
            WindowRuntimeView &window = *reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime);
            unsigned int flags = window.resizeFlags | 2;
            flags ^= (((flags & ~3u) + 4) ^ flags) & 0xc;
            window.resizeFlags = flags;
        }
    }
    if (state.result) return state.result == 2 ? 4 : 1;
    return AdvanceRuntimeMode(runtime);
}
