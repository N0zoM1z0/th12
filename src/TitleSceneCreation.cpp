#include "TitleSceneLifetime.hpp"
#include <process.h>

extern unsigned int g_RuntimeSceneLoading;
// Native loader reads global state and returns without popping a context.
unsigned __cdecl TitleSceneLoadThread();

TitleSceneView *__cdecl CreateTitleScene()
{
    TitleSceneView *scene = new TitleSceneView;
    RuntimeWorkerView *worker = &scene->worker;
    g_RuntimeSceneLoading = 0;
    worker->Stop();
    worker->entry = reinterpret_cast<void *>(TitleSceneLoadThread);
    worker->active = 1;
    worker->stopRequested = 0;
    worker->thread = reinterpret_cast<HANDLE>(
        _beginthreadex(NULL, 0,
            reinterpret_cast<unsigned (__stdcall *)(void *)>(TitleSceneLoadThread),
            scene, 0, &worker->threadId));
    return scene;
}
