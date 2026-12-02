#include "ReplayMenuCapture.hpp"

// Dynamic queue and ID inputs; this diagnostic anchor image never executes.
extern "C" int __stdcall ReplayMenuCaptureProbe(RenderBatchView *renderer,
    IDirect3DTexture9 *texture,int textureIndex,int x,int y,int width,int height,
    AnimationVmId id,int operation)
{
    if(operation==2)return reinterpret_cast<int>(FindAnimationVmById(renderer,id));
    if(operation){PrepareReplayMenuAnimation(id);return 0;}
    return EnqueueRenderCapture(renderer,texture,textureIndex,x,y,width,height);
}
