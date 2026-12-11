#include "AnimationBackBufferCopy.hpp"
extern "C" void __stdcall AnimationBackBufferCopyProbe(int operation, RenderBatchView *renderer,
    const AnimationBackBufferCopyRequest *request)
{
    if (operation == 0) FlushAnimationBackBufferCopies();
    else if (operation == 1) CopyBackBufferToAnimationTexture(renderer, request);
    else FlushRenderBatch(renderer);
}
