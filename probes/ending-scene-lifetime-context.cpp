#include "RuntimeSceneOwners.hpp"
#include <new>

// Independent real lifetime inputs; address-anchor images are never executed.
extern "C" void __stdcall EndingSceneLifetimeProbe(EndingSceneView *scene,
    EndingSceneAnimationsView *animations, RuntimeWorkerView *worker, int operation)
{
    if (operation == 0) ReleaseRuntimeSceneOwners();
    else if (operation == 1) scene->~EndingSceneView();
    else if (operation == 2) animations->~EndingSceneAnimationsView();
    else if (operation == 3) new (worker) RuntimeWorkerView;
    else delete worker;
}
