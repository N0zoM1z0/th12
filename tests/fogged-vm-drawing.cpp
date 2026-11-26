#include "FoggedAnimation.hpp"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
RenderVertex g_AnimationQuad[4];
namespace
{
RenderBatchView *renderer;SceneAnimationVmView *vm;
StagePerspectiveCameraView cameras[2];
int projects,transforms,submissions,rotations;float depth;
bool projected,replaceCamera,replaceColor;unsigned int submitted[4];
RenderVertex before[4];
FogRendererView &Geometry(){return *reinterpret_cast<FogRendererView *>(renderer);}
AnimationDrawRendererView &State(){return *reinterpret_cast<AnimationDrawRendererView *>(renderer);}
void Identity(D3DMATRIX &m){memset(&m,0,sizeof(m));m._11=m._22=m._33=m._44=1;}
float NaN(){union{unsigned int bits;float value;} n;n.bits=0x7fc00000;return n.value;}
void Reset()
{
    memset(renderer,0,sizeof(AnimationDrawRendererView));memset(vm,0,sizeof(*vm));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(cameras,0,sizeof(cameras));
    vm->flags.value=3;vm->color=0x503c2814;vm->alternateColor=0x80402010;
    vm->position.x=75;vm->width=8;vm->height=4;vm->scaleX=vm->scaleY=1;
    Identity(vm->transform);Identity(vm->savedTransform);
    StageRuntime(&g_MainRuntime).activeCamera=&cameras[0].view;
    cameras[0].fogStart=0;cameras[0].fogEnd=100;cameras[0].fogColor=0xaabbccdd;
    cameras[1].fogStart=1000;cameras[1].fogEnd=2000;cameras[1].fogColor=0x10203040;
    FoggedAnimation::Fog().start=0;FoggedAnimation::Fog().end=100;
    FoggedAnimation::Fog().channels[0]=5.75f;FoggedAnimation::Fog().channels[1]=25.5f;FoggedAnimation::Fog().channels[2]=45.75f;
    const float localX[]={-75,-50,0,25};
    for(int i=0;i<4;++i)
    {
        Geometry().vertices[i].position.x=localX[i];Geometry().vertices[i].u=10+i;Geometry().vertices[i].v=20+i;
        g_AnimationQuad[i].x=100+i;g_AnimationQuad[i].y=200+i;g_AnimationQuad[i].z=300+i;
        g_AnimationQuad[i].rhw=3+i;g_AnimationQuad[i].color=0xaa000000u+i;g_AnimationQuad[i].u=30+i;g_AnimationQuad[i].v=40+i;
    }
    memcpy(before,g_AnimationQuad,sizeof(before));projects=transforms=submissions=rotations=0;depth=0.5f;
    projected=replaceCamera=replaceColor=false;
}
void Uniform(unsigned int color)
{for(int i=0;i<4;++i){if(submitted[i]!=color)fprintf(stderr,"color %d: expected %08x, got %08x\n",i,color,submitted[i]);assert(submitted[i]==color);}}
void BillboardExamples()
{
    Reset();assert(DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-7);
    assert(projects==2 && !transforms && submissions==1);Uniform(0x14311d09);
    for(int i=0;i<4;++i)assert(g_AnimationQuad[i].rhw==-10.0f-i);
    Reset();vm->position.x=0;DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(vm->color);
    Reset();FoggedAnimation::CameraPosition(&cameras[0].view).x=100;
    DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0x3c392511);
    Reset();vm->flags.value|=0x10000;vm->alternateColor=0x503c2814;
    DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0x14311d09);
    Reset();vm->position.x=0;State().tintEnabled=1;State().tint.value=0x40ff0080;
    DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0x28770014);
    Reset();vm->position.x=0;vm->color=0xffffffff;State().tintEnabled=1;State().tint.value=0xffffffff;
    DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0xffffffff);
    Reset();vm->position.x=100;assert(DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-1 && !submissions && projects==2);
    for(int i=0;i<4;++i)assert(g_AnimationQuad[i].color==before[i].color);
    Reset();depth=2;assert(DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-1 && projects==1 && !submissions && memcmp(before,g_AnimationQuad,sizeof(before))==0);
    Reset();vm->position.x=NaN();DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(vm->color);
    Reset();vm->position.x=0;vm->extraOffset.x=75;DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0x14311d09);
}
void ProjectedExamples()
{
    Reset();projected=true;State().tintEnabled=1;State().tint.value=0;
    assert(DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-7 && transforms==4 && !projects && submissions==1);
    const unsigned int colors[]={0x503c2814,0x50392511,0x50321e0a,0x50bbccdd};
    for(int i=0;i<4;++i)assert(submitted[i]==colors[i] && g_AnimationQuad[i].rhw==1);
    Reset();projected=true;vm->flags.value|=0x10000;vm->alternateColor=0x503c2814;
    DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));for(int k=0;k<4;++k)assert(submitted[k]==colors[k]);
    Reset();projected=true;FoggedAnimation::CameraPosition(&cameras[0].view).x=100;
    DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));for(int k=0;k<4;++k)assert(submitted[k]==colors[k]);
    Reset();projected=true;replaceCamera=true;Geometry().vertices[3].position.x=125;
    DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));
    assert(submitted[0]==0x5035210d && submitted[1]==0x50392511 && submitted[2]==0x50392511 && submitted[3]==0x50203040);
    assert(StageRuntime(&g_MainRuntime).activeCamera==&cameras[1].view && vm->color==0x01020304);
    Reset();projected=true;vm->flags.value|=12;vm->rotation.x=1;replaceColor=true;
    DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));assert(rotations==1 && (vm->flags.value&0x10000));
    for(int k=0;k<4;++k)assert(submitted[k]==colors[k]);
    Reset();projected=true;vm->position.x=NaN();DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(vm->color);
}
void RoundingExamples()
{
    unsigned int saved=_control87(0,0);
    const unsigned int modes[]={_RC_NEAR,_RC_DOWN,_RC_UP,_RC_CHOP};
    for(int i=0;i<4;++i)
    {
        _control87(modes[i],_MCW_RC);Reset();
        DrawFoggedBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));Uniform(0x14311d09);assert((_control87(0,0)&_MCW_RC)==modes[i]);
        Reset();projected=true;DrawFoggedProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm));
        assert(submitted[2]==0x50321e0a && (_control87(0,0)&_MCW_RC)==modes[i]);
    }
    _control87(saved,_MCW_RC);
}
}
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *out,const CameraVector *,const D3DVIEWPORT9 *,const D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *)
{out->x=projects++%2?1.0f:0.0f;out->y=0;out->z=depth;return out;}
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *out,const CameraVector *in,const D3DMATRIX *matrix)
{
    assert(transforms<4 && in==&Geometry().vertices[transforms].position && matrix==&Geometry().world);
    out->x=in->x*matrix->_11+in->y*matrix->_21+in->z*matrix->_31+matrix->_41;
    out->y=in->x*matrix->_12+in->y*matrix->_22+in->z*matrix->_32+matrix->_42;
    out->z=in->x*matrix->_13+in->y*matrix->_23+in->z*matrix->_33+matrix->_43;out->w=7;
    if(replaceCamera && !transforms)
    {StageRuntime(&g_MainRuntime).activeCamera=&cameras[1].view;FoggedAnimation::CameraPosition(&StageRuntime(&g_MainRuntime).cameras[0].view).x=50;vm->color=0x01020304;}
    ++transforms;return out;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *out,float)
{Identity(*out);++rotations;if(replaceColor){vm->flags.value|=0x10000;vm->alternateColor=0x503c2814;vm->color=0;}return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *out,float){Identity(*out);return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *out,float){Identity(*out);return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *out,const D3DMATRIX *left,const D3DMATRIX *){*out=*left;return out;}
int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *input,unsigned char flags)
{
    assert(this==renderer && input==reinterpret_cast<AnimationVmView *>(vm) && flags==2);++submissions;
    for(int i=0;i<4;++i)
    {
        if(projected)assert(g_AnimationQuad[i].x==before[i].x && g_AnimationQuad[i].y==before[i].y && g_AnimationQuad[i].z==before[i].z && g_AnimationQuad[i].u==before[i].u && g_AnimationQuad[i].v==before[i].v && g_AnimationQuad[i].rhw==before[i].rhw);
        submitted[i]=g_AnimationQuad[i].color;g_AnimationQuad[i].rhw=-10.0f-i;
    }
    return -7;
}
int main()
{
    renderer=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));vm=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(SceneAnimationVmView)));assert(renderer && vm);
    BillboardExamples();ProjectedExamples();RoundingExamples();free(renderer);free(vm);return 0;
}
