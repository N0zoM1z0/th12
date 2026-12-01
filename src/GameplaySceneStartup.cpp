#include "GameplaySceneLifetime.hpp"
#include "GameplaySceneLoading.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SceneAnimationFactory.hpp"
#include <new>
#include <process.h>

extern unsigned int g_RuntimeSceneLoading;

namespace
{
struct GameplayChainElement : ChainElement
{
    GameplayChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
// Worker start inlined into this startup; an out-of-line private owner of the
// same sequence exists at 00464CB0 (EAX worker, EDI routine, stack context).
__forceinline void StartGameplayWorker(RuntimeWorkerView *worker,
    unsigned (__stdcall *routine)(void *), void *context)
{
    worker->Stop();
    worker->entry = reinterpret_cast<void *>(routine);
    worker->active = 1;
    worker->stopRequested = 0;
    worker->thread = reinterpret_cast<HANDLE>(
        _beginthreadex(NULL, 0, routine, context, 0, &worker->threadId));
}
__forceinline ChainElement *MakeGameplayChain(ChainCallback callback, void *context)
{
    ChainElement *element = new GameplayChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
}

// Waits for the loader to clear the scene's loading bit, then resumes the
// ASCII scene and switches the runtime to the gameplay mode.
int UpdateGameplaySceneLoading(GameplaySceneView *scene)
{
    if (scene->flags & 2)
    {
        CaptureRuntimeSurfaces(reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime));
        AsciiSceneView *ascii = g_AsciiScene;
        g_RuntimeSceneLoading = 1;
        ascii->updateChain->flags |= 2;
        ascii->drawChain->flags |= 2;
        ascii->overlayChain->flags |= 2;
        g_MainRuntime.flags &= ~0x2000u;
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode = 4;
        scene->flags &= ~2u;
    }
    return 1;
}

int DrawGameplaySceneLoading(GameplaySceneView *scene)
{
    GameplaySceneLoadFieldsView *self = reinterpret_cast<GameplaySceneLoadFieldsView *>(scene);
    if (self->signStage == 1)
    {
        AnimationVmId id = CreateSceneAnimationVmId(self->signFile, 0, 0x17, NULL, 0);
        ++self->signStage;
        self->signVm = id;
    }
    if (self->textStage == 1)
    {
        ShowSessionTransitionOverlay(480.0f, 392.0f);
        ++self->textStage;
    }
    ++self->frame;
    return 1;
}

int __fastcall GameplaySceneUpdateCallback(void *context)
{
    return UpdateGameplaySceneLoading(static_cast<GameplaySceneView *>(context));
}

int __fastcall GameplaySceneDrawCallback(void *context)
{
    return DrawGameplaySceneLoading(static_cast<GameplaySceneView *>(context));
}

int __stdcall InitializeGameplayScene(GameplaySceneView *scene)
{
    ChainElement *element = MakeGameplayChain(GameplaySceneUpdateCallback, scene);
    AddToUpdateChain(element, 3);
    scene->updateChain = element;
    element = MakeGameplayChain(GameplaySceneDrawCallback, scene);
    AddToDrawChain(element, 0x37);
    scene->drawChain = element;
    StartGameplayWorker(&scene->worker,
        reinterpret_cast<unsigned (__stdcall *)(void *)>(GameplaySceneLoadThread), scene);
    return 0;
}
