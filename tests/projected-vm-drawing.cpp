#include "ProjectedAnimation.hpp"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;RenderBatchView *g_RenderBatch;RenderVertex g_AnimationQuad[4];
namespace
{
SceneAnimationVmView *vm;RenderBatchView *renderer;StagePerspectiveCameraView cameras[2];
CameraVector center,right;D3DMATRIX *rotationOut;int projects,rotations,multiplies,submissions,submitResult;
bool swapCamera,mutateDimensions;int axis;D3DMATRIX lastWorld;
void Near(float value,float expected){assert(fabs(value-expected)<0.0001f);}
float NaN(){union{unsigned int bits;float value;} n;n.bits=0x7fc00000;return n.value;}
void Identity(D3DMATRIX &m){memset(&m,0,sizeof(m));m._11=m._22=m._33=m._44=1;}
void Reset()
{
    memset(vm,0,sizeof(*vm));memset(renderer,0,sizeof(AnimationDrawRendererView));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(cameras,0,sizeof(cameras));
    vm->flags.value=3;vm->width=8;vm->height=4;vm->scaleX=2;vm->scaleY=3;
    vm->position.x=1;vm->position.y=2;vm->position.z=3;vm->offset.x=10;vm->offset.y=20;vm->offset.z=30;
    vm->extraOffset.x=100;vm->extraOffset.y=200;vm->extraOffset.z=300;
    Identity(vm->transform);Identity(vm->savedTransform);
    StageRuntime(&g_MainRuntime).activeCamera=&cameras[0].view;
    reinterpret_cast<StageCameraVectorsView *>(&cameras[0])->right.x=1;
    reinterpret_cast<StageCameraVectorsView *>(&cameras[1])->right.y=1;
    center.x=100;center.y=200;center.z=0.5f;right.x=103;right.y=204;right.z=0.5f;
    projects=rotations=multiplies=submissions=0;submitResult=-7;swapCamera=mutateDimensions=false;
    for(int i=0;i<4;++i){g_AnimationQuad[i].x=-100-i;g_AnimationQuad[i].y=-200-i;g_AnimationQuad[i].z=-300-i;g_AnimationQuad[i].rhw=10+i;g_AnimationQuad[i].color=0xaa000000u+i;g_AnimationQuad[i].u=20+i;g_AnimationQuad[i].v=30+i;}
}
void BillboardExamples()
{
    Reset();assert(BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm))==0 && projects==2);
    const float xs[]={80,120,80,120},ys[]={185,185,215,215};
    for(int i=0;i<4;++i){Near(g_AnimationQuad[i].x,xs[i]);Near(g_AnimationQuad[i].y,ys[i]);assert(g_AnimationQuad[i].z==0.5f && g_AnimationQuad[i].rhw==10+i && g_AnimationQuad[i].color==0xaa000000u+i && g_AnimationQuad[i].u==20+i && g_AnimationQuad[i].v==30+i);}
    for(int x=0;x<3;++x)for(int y=0;y<3;++y)
    {
        Reset();vm->flags.value|=(x<<19)|(y<<21);BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm));
        const float left[]={80,100,60},top[]={185,200,170};
        Near(g_AnimationQuad[0].x,left[x]);Near(g_AnimationQuad[3].x,left[x]+40);Near(g_AnimationQuad[0].y,top[y]);Near(g_AnimationQuad[3].y,top[y]+30);
    }
    Reset();right.z=12.5f;BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm));Near(g_AnimationQuad[0].x,48);Near(g_AnimationQuad[0].y,161);
    Reset();vm->rotation.z=1.5707963705062866f;BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm));Near(g_AnimationQuad[0].x,115);Near(g_AnimationQuad[0].y,180);
    Reset();swapCamera=mutateDimensions=true;BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm));
    assert(projects==2 && StageRuntime(&g_MainRuntime).activeCamera==&cameras[1].view);Near(g_AnimationQuad[0].x,100);Near(g_AnimationQuad[0].y,190);Near(g_AnimationQuad[3].x,110);Near(g_AnimationQuad[3].y,200);
    const float rejected[]={-0.01f,1.01f};
    for(int k=0;k<2;++k){Reset();RenderVertex before[4];memcpy(before,g_AnimationQuad,sizeof(before));center.z=rejected[k];assert(BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm))==-1 && projects==1 && memcmp(before,g_AnimationQuad,sizeof(before))==0);}
    for(int k=0;k<2;++k){Reset();center.z=static_cast<float>(k);assert(BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm))==0 && projects==2);}
    Reset();center.z=NaN();assert(BuildBillboardAnimationVmQuad(reinterpret_cast<AnimationVmView *>(vm))==0 && projects==2);for(int i=0;i<4;++i)assert(_isnan(g_AnimationQuad[i].z));
}
void TransformExamples()
{
    Reset();RenderVertex before[4];memcpy(before,g_AnimationQuad,sizeof(before));
    vm->savedTransform._41=7;vm->savedTransform._42=8;vm->savedTransform._43=9;
    assert(PrepareProjectedAnimationVmTransform(renderer,reinterpret_cast<AnimationVmView *>(vm))==0 && !projects);
    D3DMATRIX &world=reinterpret_cast<ProjectedRendererView *>(renderer)->world;
    assert(world._41==118 && world._42==230 && world._43==333 && vm->savedTransform._41==7 && memcmp(before,g_AnimationQuad,sizeof(before))==0);
    Reset();vm->flags.value|=12;vm->rotation.x=1;vm->rotation.y=2;vm->rotation.z=3;vm->transform._11=2;vm->transform._22=3;
    PrepareProjectedAnimationVmTransform(renderer,reinterpret_cast<AnimationVmView *>(vm));
    assert(rotations==3 && multiplies==3 && !(vm->flags.value&12) && vm->savedTransform._11==4 && vm->savedTransform._22==9 && vm->savedTransform._12==6);
    Reset();vm->flags.value|=0x800c;vm->rotation.x=1;vm->savedTransform._11=7;
    PrepareProjectedAnimationVmTransform(renderer,reinterpret_cast<AnimationVmView *>(vm));assert(!rotations && (vm->flags.value&12)==12 && world._11==7);
}
void Wrappers()
{
    Reset();center.z=-1;assert(DrawBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-1 && !submissions);
    projects=0;center.z=0.5f;assert(DrawBillboardAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-7 && submissions==1);
    Reset();assert(DrawProjectedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(vm))==-7 && submissions==1 && !projects);
    for(int i=0;i<4;++i)assert(g_AnimationQuad[i].rhw==1 && g_AnimationQuad[i].x==-100-i && g_AnimationQuad[i].color==0xaa000000u+i);
}
}
// Projection/rotation markers test source dataflow, not original D3DX numerics.
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *out,const CameraVector *input,const D3DVIEWPORT9 *viewport,const D3DMATRIX *projection,const D3DMATRIX *view,const D3DMATRIX *world)
{
    ++projects;lastWorld=*world;assert(world->_11==1 && world->_22==1 && world->_33==1 && world->_44==1 && world->_41==111 && world->_42==222 && world->_43==333);
    StagePerspectiveCameraView &camera=cameras[projects==2 && swapCamera?1:0];assert(viewport==&camera.view.viewport && projection==&camera.view.projection && view==&camera.view.view);
    if(projects==1)
    {
        assert(input->x==0 && input->y==0 && input->z==0);*out=center;
        if(swapCamera){StageRuntime(&g_MainRuntime).activeCamera=&cameras[1].view;vm->rotation.z=1.5707963705062866f;vm->position.x=999;}
    }
    else
    {
        assert(projects==2 && input==&reinterpret_cast<StageCameraVectorsView *>(&camera)->right);*out=right;
        if(mutateDimensions){vm->width=4;vm->scaleX=1;vm->height=2;vm->scaleY=2;vm->flags.value=3|(1<<19)|(2<<21);}
    }
    return out;
}
D3DMATRIX *Rotate(D3DMATRIX *out,float angle,int which)
{assert(!(vm->flags.value&8) && (vm->flags.value&4) && angle==which);++rotations;axis=which;rotationOut=out;Identity(*out);return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *out,float v){return Rotate(out,v,1);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *out,float v){return Rotate(out,v,2);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *out,float v){return Rotate(out,v,3);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *out,const D3DMATRIX *left,const D3DMATRIX *right)
{assert(out==&vm->savedTransform && left==out && right==rotationOut);++multiplies;out->_12+=static_cast<float>(axis);return out;}
int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *input,unsigned char flags)
{assert(this==renderer && input==reinterpret_cast<AnimationVmView *>(vm) && !flags);++submissions;return submitResult;}
void __stdcall BuildRotatedAnimationVmQuad(AnimationVmView *,CameraVector *,CameraVector *,CameraVector *,CameraVector *){assert(false);}
int main()
{
    vm=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(*vm)));renderer=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));assert(vm && renderer);
    BillboardExamples();TransformExamples();Wrappers();free(vm);free(renderer);return 0;
}
