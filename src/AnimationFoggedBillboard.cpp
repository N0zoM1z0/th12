#include "FoggedAnimation.hpp"
using namespace FoggedAnimation;

int __stdcall DrawFoggedBillboardAnimationVm(RenderBatchView *renderer,AnimationVmView *input)
{
    if(BuildBillboardAnimationVmQuad(input)!=0)return -1;
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    StagePerspectiveCameraView &camera=ActiveCamera();
    float fogRange=camera.fogStart-camera.fogEnd;
    AnimationQuadColor color;
    color.value=(vm->flags.value&0x10000)?vm->alternateColor:vm->color;
    CameraVector sum={vm->offset.x+vm->position.x,vm->offset.y+vm->position.y,vm->offset.z+vm->position.z};
    CameraVector position={vm->extraOffset.x+sum.x,vm->extraOffset.y+sum.y,vm->extraOffset.z+sum.z};
    const CameraVector &eye=CameraPosition(&camera.view);
    CameraVector delta={position.x-eye.x,position.y-eye.y,position.z-eye.z};
    float squared=delta.x*delta.x+delta.y*delta.y+delta.z*delta.z;
    float distance=SecondaryScriptSquareRoot(squared);
    AnimationDrawRendererView *state=reinterpret_cast<AnimationDrawRendererView *>(renderer);
    if(state->tintEnabled)
    {
        color.bytes.red=static_cast<unsigned char>(Scale(color.bytes.red,state->tint.bytes.red));
        color.bytes.green=static_cast<unsigned char>(Scale(color.bytes.green,state->tint.bytes.green));
        color.bytes.blue=static_cast<unsigned char>(Scale(color.bytes.blue,state->tint.bytes.blue));
        color.bytes.alpha=static_cast<unsigned char>(Scale(color.bytes.alpha,state->tint.bytes.alpha));
    }
    AnimationQuadColor &output=*reinterpret_cast<AnimationQuadColor *>(&g_AnimationQuad[0].color);
    if(distance>Fog().start)
    {
        float factor=(Fog().start-distance)/fogRange;
        if(factor>=1.0f)return -1;
        output.bytes.blue=color.bytes.blue-static_cast<unsigned char>((color.bytes.blue-static_cast<int>(Fog().channels[0]))*factor);
        output.bytes.green=color.bytes.green-static_cast<unsigned char>((color.bytes.green-static_cast<int>(Fog().channels[1]))*factor);
        output.bytes.red=color.bytes.red-static_cast<unsigned char>((color.bytes.red-static_cast<int>(Fog().channels[2]))*factor);
        output.bytes.alpha=static_cast<unsigned char>(color.bytes.alpha*(1.0f-factor));
    }
    else output=color;
    g_AnimationQuad[1].color=output.value;
    g_AnimationQuad[2].color=output.value;
    g_AnimationQuad[3].color=output.value;
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(input,2);
}
