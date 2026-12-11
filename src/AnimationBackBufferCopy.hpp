#pragma once
#include "RenderBatch.hpp"

// Four 28h requests are embedded at the start of the renderer.
struct AnimationBackBufferCopyRequest
{
    int fileIndex, textureIndex;
    int sourceX, sourceY, sourceWidth, sourceHeight;
    int destinationX, destinationY, destinationWidth, destinationHeight;
};
typedef char AnimationBackBufferCopyRequestSize[(sizeof(AnimationBackBufferCopyRequest)==0x28)?1:-1];
void __stdcall CopyBackBufferToAnimationTexture(RenderBatchView *renderer, const AnimationBackBufferCopyRequest *request);
void __cdecl FlushAnimationBackBufferCopies();
