#include "FoggedAnimation.hpp"
using namespace FoggedAnimation;

int __stdcall DrawFoggedProjectedAnimationVm(RenderBatchView *renderer,AnimationVmView *input)
{
    PrepareProjectedAnimationVmTransform(renderer,input);
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    StagePerspectiveCameraView &camera=ActiveCamera();
    float fogRange=camera.fogStart-camera.fogEnd;
    AnimationQuadColor color;
    color.value=(vm->flags.value&0x10000)?vm->alternateColor:vm->color;
    FogRendererView *state=reinterpret_cast<FogRendererView *>(renderer);
    FogTransformVector transformed[4];
    for(int i=0;i<4;++i)
    {
        D3DXVec3Transform(&transformed[i],&state->vertices[i].position,&state->world);
        const CameraVector &eye=CameraPosition(&StageRuntime(&g_MainRuntime).cameras[0].view);
        CameraVector delta={transformed[i].x-eye.x,transformed[i].y-eye.y,transformed[i].z-eye.z};
        float squared=delta.x*delta.x+delta.y*delta.y+delta.z*delta.z;
        float distance=SecondaryScriptSquareRoot(squared);
        if(distance>Fog().start)
        {
            float factor=(Fog().start-distance)/fogRange;
            if(factor>=1.0f)
            {
                g_AnimationQuad[i].color=ActiveCamera().fogColor;
                reinterpret_cast<AnimationQuadColor *>(&g_AnimationQuad[i].color)->bytes.alpha=color.bytes.alpha;
            }
            else
            {
                AnimationQuadColor &output=*reinterpret_cast<AnimationQuadColor *>(&g_AnimationQuad[i].color);
                output.bytes.blue=color.bytes.blue-static_cast<unsigned char>((color.bytes.blue-Fog().channels[0])*factor);
                output.bytes.green=color.bytes.green-static_cast<unsigned char>((color.bytes.green-Fog().channels[1])*factor);
                output.bytes.alpha=color.bytes.alpha;
                output.bytes.red=color.bytes.red-static_cast<unsigned char>((color.bytes.red-Fog().channels[2])*factor);
            }
        }
        else g_AnimationQuad[i].color=color.value;
    }
    int result=reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(input,2);
    g_AnimationQuad[0].rhw=g_AnimationQuad[1].rhw=g_AnimationQuad[2].rhw=g_AnimationQuad[3].rhw=1.0f;
    return result;
}
