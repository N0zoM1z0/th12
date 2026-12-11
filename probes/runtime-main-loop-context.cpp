#include "RuntimeMainLoop.hpp"
#include "RuntimeFrameSchedule.hpp"
#include "RuntimeWindowStartup.hpp"
#include "RuntimeChainLifetime.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeWorker.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"

extern "C" int __stdcall RuntimeMainLoopProbe(int operation, HINSTANCE instance, RuntimeFramePacingView *timing,
    ChainManagerView *chain, RuntimeSurfaceCaptureView *runtime, RuntimeWorkerView *worker,
    const char *filename, const void *bytes, unsigned int size, LogBufferView *log, ErrorLogBufferView *error)
{
    switch (operation)
    {
    case 0: return RunMainRuntime(instance, 0, 0, 0);
    case 1: return CreateMainRuntimeWindow(instance);
    case 2: return ScheduleRuntimeFrameAdaptive(timing);
    case 3: return ScheduleRuntimeFrameFixed(timing);
    case 4: return ScheduleRuntimeFramePaced(timing);
    case 5: DestroyRuntimeChainManager(chain); return 0;
    case 6: CaptureRuntimeSurfaces(runtime); return 0;
    case 7: worker->Stop(); return 0;
    case 8: return WriteWholeFile(filename, bytes, size);
    case 9: AppendLog(log, filename, size); return 0;
    default: AppendErrorLog(error, filename, size); return 0;
    }
}
