#include "ReplayResultMenu.hpp"
#include "ReplayMenuCapture.hpp"

// Independent request inputs retain the capture queue interface alongside
// the actual two result-menu callers. Diagnostic image is not runnable.
extern "C" int __stdcall ReplayResultCaptureProbe(int operation,
    RenderBatchView *renderer, IDirect3DTexture9 *texture, int textureIndex,
    int x, int y, int width, int height, unsigned int id)
{
    switch (operation)
    {
    case 0: OpenReplayResultMenu(); break;
    case 1: OpenCompletedReplayResultMenu(); break;
    case 2: PrepareReplayMenuAnimation(AnimationVmId(id)); break;
    case 3: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    default: return EnqueueRenderCapture(renderer, texture, textureIndex, x, y, width, height);
    }
    return 0;
}
