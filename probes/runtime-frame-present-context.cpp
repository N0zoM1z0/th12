#include "RuntimeFramePresent.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeSnapshot.hpp"
#include "AnimationBackBufferCopy.hpp"
#include "FrameClock.hpp"
#include "SharedFile.hpp"
#include "ErrorLog.hpp"

extern "C" int __stdcall RuntimeFramePresentProbe(int operation, RuntimeFramePacingView *owner,
    RuntimeSurfaceCaptureView *runtime, const char *filename, RenderBatchView *renderer,
    const AnimationBackBufferCopyRequest *request, const void *data, unsigned int size,
    LogBufferView *log, const char *format)
{
    switch (operation)
    {
    case 0: PrepareRuntimePresent(); return 0;
    case 1: PresentRuntimeFrame(); return 0;
    case 2: PresentRuntimeFramePaced(owner); return 0;
    case 3: PresentRuntimeFrameAdaptive(owner); return 0;
    case 4: CaptureRuntimeSurfaces(runtime); return 0;
    case 5: return CaptureRuntimeSnapshot(filename);
    case 6: CopyBackBufferToAnimationTexture(renderer, request); return 0;
    case 7: return WriteSharedFile(data, size);
    case 8: return OpenSharedFileForWrite(filename);
    default: AppendLog(log, format, size); return 0;
    }
}
