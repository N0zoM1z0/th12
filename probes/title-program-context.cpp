// Uses that the rest of the program makes of the services and globals the title
// pages share. LTCG decides calling conventions and aliasing from every use, so
// a page linked alone would see constants and private conventions the target
// does not have. The export keeps these uses reachable.
#include "AnimationVmEvents.hpp"
#include "InputBackend.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RenderBatch.hpp"
#include "SessionHostState.hpp"
#include "StageSceneLifecycle.hpp"
#include "MenuJoystick.hpp"
#include "RuntimeWorkerStart.hpp"

extern int g_SecondaryActorDifficulty, g_TitleMainDifficulty;

extern "C" __declspec(dllexport) int __stdcall TitleProgramContext(int operation,
    unsigned int id, int value)
{
    switch (operation)
    {
    case 0: SignalAndExecuteAnimationEvent(AnimationVmId(id), static_cast<short>(value)); break;
    case 1: SignalSecondaryAnimationEvent(AnimationVmId(id), static_cast<short>(value)); break;
    // The full program takes these globals' addresses, so stores through
    // arbitrary pointers may alias them.
    case 2: return reinterpret_cast<int>(&g_InputState);
    case 3: return reinterpret_cast<int>(&g_SecondaryActorDifficulty);
    case 4: return reinterpret_cast<int>(&g_TitleMainDifficulty);
    case 5: return reinterpret_cast<int>(&g_ReplayRecordingWorkspace);
    case 6: return reinterpret_cast<int>(&g_RenderBatch);
    case 7: return reinterpret_cast<int>(&g_SessionHostPrimarySelection);
    case 8: SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(id), value); break;
    case 9: SetConfigurationMenuState(reinterpret_cast<MenuJoystickView *>(id), value); break;
    case 10: StartRuntimeWorker(reinterpret_cast<RuntimeWorkerView *>(id),
        reinterpret_cast<RuntimeWorkerRoutine>(value), reinterpret_cast<void *>(operation)); break;
    case 11: return reinterpret_cast<int>(&g_SessionHostSecondarySelection);
    default: return reinterpret_cast<int>(&g_StageResourceFlags);
    }
    return 0;
}
