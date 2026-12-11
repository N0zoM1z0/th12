#include "RuntimeSceneStartup.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include "SoundQueue.hpp"
#include "TextSurface.hpp"
#include "AnimationVmArguments.hpp"
#include <mmsystem.h>
#include <new>

namespace
{
struct RuntimeSeedFields
{
    unsigned char unknown000[0x594];
    DWORD initialTime;
};
struct RuntimeSoundThreadFields
{
    unsigned char unknown000[0x5280];
    HANDLE auxiliaryThread;
};
typedef char RuntimeSeedLayout[(offsetof(RuntimeSeedFields,initialTime)==0x594 &&
    offsetof(RuntimeSoundThreadFields,auxiliaryThread)==0x5280)?1:-1];
}

int __fastcall InitializeRuntimeSceneResources(void *)
{
    OpenRuntimeGameArchive();
    g_AnimationTimeScale = 1.0f;
    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->clearColor = 0xff000000;
    InitializeRuntimeCameras(&g_MainRuntime);
    DWORD time = timeGetTime();
    reinterpret_cast<RuntimeSeedFields *>(&g_MainRuntime)->initialTime = time;
    g_TextRandomState.seed = static_cast<unsigned short>(time);
    g_PrimaryRandomState.seed = static_cast<unsigned short>(time);
    DWORD threadId;
    reinterpret_cast<RuntimeSoundThreadFields *>(&g_SoundManagerQueue)->auxiliaryThread =
        CreateThread(0, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(LoadRuntimeSoundEffectResources), &g_SoundManagerQueue, 0, &threadId);
    CreatePauseRecordTiming();
    InitializeSceneRendererWorldBuffer();
    InitializeTextResources();
    RuntimeSurfaceCaptureView &runtime = *reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime);
    runtime.primaryVm = new SceneAnimationVmView;
    runtime.secondaryVm = new SceneAnimationVmView;
    runtime.overlayVm = new SceneAnimationVmView;
    g_SessionTransitionValue0 = 0;
    g_SessionTransitionValue1 = 0;
    return 0;
}
