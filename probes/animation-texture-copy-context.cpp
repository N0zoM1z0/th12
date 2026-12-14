#include "AnimationTextureCopy.hpp"

extern "C" void __stdcall AnimationTextureCopyProbe(RenderBatchView *renderer,
    int destinationFile, int destinationTexture, int sourceFile, int sourceTexture,
    const RECT *destinationRect, const RECT *sourceRect)
{
    CopyAnimationTextureRect(renderer, destinationFile, destinationTexture,
        sourceFile, sourceTexture, destinationRect, sourceRect);
}
