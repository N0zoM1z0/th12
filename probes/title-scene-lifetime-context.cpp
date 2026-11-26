#include "TitleSceneLifetime.hpp"
#include <new>

// Borrowed dynamic lifetime inputs; diagnostic anchor images are never executed.
extern "C" unsigned int __stdcall TitleSceneLifetimeProbe(TitleSceneView *scene,
    void *storage, int operation)
{
    if (operation == 0) new (storage) TitleSceneView;
    else if (operation == 1) scene->~TitleSceneView();
    else if (operation == 2) return scene->AllocationSize();
    else ReleaseTitleScene();
    return 0;
}
