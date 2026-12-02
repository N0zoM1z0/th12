#include "ReplayMenuCapture.hpp"
#include "AnimationDocument.hpp"

namespace
{
struct CaptureVmView
{
    unsigned char unknown000[0x3f4];
    AnimationSpriteView *sprite;
    AnimationDocumentTextureView *texture;
};
typedef char CaptureVmLayout[(offsetof(CaptureVmView,sprite)==0x3f4 &&
    offsetof(CaptureVmView,texture)==0x3f8)?1:-1];
__forceinline AnimationVmView *ResolveCaptureVm(RenderBatchView *renderer,AnimationVmId &id)
{
    AnimationVmView *vm=FindAnimationVmById(renderer,id);
    if(!vm)id.value=0;
    return vm;
}
}

int __stdcall EnqueueRenderCapture(RenderBatchView *renderer,IDirect3DTexture9 *texture,
    int textureIndex,int x,int y,int width,int height)
{
    RenderCaptureQueueView *queue=reinterpret_cast<RenderCaptureQueueView *>(renderer);
    for(unsigned int i=0;i<4;++i)
    {
        if(reinterpret_cast<int>(queue->requests[i].texture)>=0)continue;
        RenderCaptureRequestView &request=queue->requests[i];
        request.texture=texture;request.textureIndex=textureIndex;
        request.destinationX=x;request.destinationY=y;
        request.sourceX=32;request.sourceY=16;request.sourceWidth=384;request.sourceHeight=448;
        request.destinationWidth=width;request.destinationHeight=height;
        break;
    }
    return 0;
}

void __stdcall PrepareReplayMenuAnimation(AnimationVmId id)
{
    RenderBatchView *renderer=g_RenderBatch;
    CaptureVmView *vm=reinterpret_cast<CaptureVmView *>(ResolveCaptureVm(renderer,id));
    AnimationSpriteView *sprite=vm->sprite;
    int textureIndex=sprite->textureIndex;
    EnqueueRenderCapture(renderer,vm->texture->texture,textureIndex,
        static_cast<int>(sprite->left),static_cast<int>(sprite->top),
        static_cast<int>(sprite->width),static_cast<int>(sprite->height));
}
