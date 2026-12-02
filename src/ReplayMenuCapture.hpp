#pragma once
#include "AnimationVmBindings.hpp"
#include <d3d9.h>

struct RenderCaptureRequestView
{
    IDirect3DTexture9 *texture;
    int textureIndex;
    int sourceX,sourceY,sourceWidth,sourceHeight;
    int destinationX,destinationY,destinationWidth,destinationHeight;
};
struct RenderCaptureQueueView
{
    RenderCaptureRequestView requests[4];
};
typedef char RenderCaptureLayout[(sizeof(RenderCaptureRequestView)==0x28 &&
    sizeof(RenderCaptureQueueView)==0xa0 &&
    offsetof(RenderCaptureRequestView,destinationX)==0x18)?1:-1];

int __stdcall EnqueueRenderCapture(RenderBatchView *renderer,IDirect3DTexture9 *texture,
    int textureIndex,int x,int y,int width,int height);
void __stdcall PrepareReplayMenuAnimation(AnimationVmId id);
