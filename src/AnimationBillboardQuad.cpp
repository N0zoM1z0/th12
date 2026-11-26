#include "ProjectedAnimation.hpp"
#include <math.h>

int __stdcall BuildBillboardAnimationVmQuad(AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    float angle=vm->rotation.z;
    D3DMATRIX world={};world._11=world._22=world._33=world._44=1;
    world._41=vm->offset.x+vm->position.x+vm->extraOffset.x;
    world._42=vm->offset.y+vm->position.y+vm->extraOffset.y;
    world._43=vm->offset.z+vm->position.z+vm->extraOffset.z;
    CameraVector origin={0,0,0},center,right;
    CameraView *camera=StageRuntime(&g_MainRuntime).activeCamera;
    D3DXVec3Project(&center,&origin,&camera->viewport,&camera->projection,&camera->view,&world);
    // Native AH,05/JNP rejects ordered outside depth; NaN continues.
    if(center.z<0.0f || center.z>1.0f)return -1;
    camera=StageRuntime(&g_MainRuntime).activeCamera;
    const StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(camera);
    D3DXVec3Project(&right,&vectors.right,&camera->viewport,&camera->projection,&camera->view,&world);
    CameraVector difference={right.x-center.x,right.y-center.y,right.z-center.z};
    float squared=difference.x*difference.x+difference.y*difference.y+difference.z*difference.z;
    float halfScale=static_cast<float>(SecondaryScriptSquareRoot(squared)*0.5);
    float width=vm->width*halfScale*vm->scaleX;
    float height=halfScale*vm->height*vm->scaleY;
    float cosine=static_cast<float>(cos(static_cast<double>(angle)));
    float sine=static_cast<float>(sin(static_cast<double>(angle)));
    float x[4],y[4];
    switch((vm->flags.value>>19)&3)
    {
    case 0:x[0]=x[2]=static_cast<float>(-width*0.5);x[1]=x[3]=static_cast<float>(width*0.5);break;
    case 1:x[0]=x[2]=0;x[1]=x[3]=width;break;
    case 2:x[0]=x[2]=-width;x[1]=x[3]=0;break;
    }
    switch((vm->flags.value>>21)&3)
    {
    case 0:y[0]=y[1]=static_cast<float>(-height*0.5);y[2]=y[3]=static_cast<float>(height*0.5);break;
    case 1:y[0]=y[1]=0;y[2]=y[3]=height;break;
    case 2:y[0]=y[1]=-height;y[2]=y[3]=0;break;
    }
    for(int i=0;i<4;++i)
    {
        g_AnimationQuad[i].x=center.x+(cosine*x[i]-sine*y[i]);
        g_AnimationQuad[i].y=center.y+cosine*y[i]+sine*x[i];
        g_AnimationQuad[i].z=center.z;
    }
    return 0;
}
