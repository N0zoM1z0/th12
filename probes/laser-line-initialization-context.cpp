#include "LaserLineInitialization.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// Actual allocation/virtual initialization and real Stage member-array VM
// construction supply the observed caller and constructor-address contracts.
// The actual normal-COFF surface capture retains BindScript's public receiver
// and stack inputs independently of the line initializer's two VM subobjects.
// Concrete missing virtual entries remain address anchors; never execute this PE.
extern "C" LaserLineInf *__stdcall LaserLineInitializationProbe(const void *input,
    void *stageStorage, RuntimeSurfaceCaptureView *runtime)
{
    if (runtime) CaptureRuntimeSurfaces(runtime);
    new (stageStorage) StageSceneStorageView;
    LaserLineInf *line = new LaserLineInf;
    line->Slot04(input);
    return line;
}
