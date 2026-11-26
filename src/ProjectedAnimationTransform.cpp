#include "ProjectedAnimation.hpp"

int __stdcall PrepareProjectedAnimationVmTransform(RenderBatchView *renderer,AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    if(!(vm->flags.value&0x8000) && (vm->flags.value&0xc))
    {
        vm->savedTransform=vm->transform;
        vm->savedTransform._11=vm->scaleX*vm->savedTransform._11;
        vm->savedTransform._22=vm->scaleY*vm->savedTransform._22;
        vm->flags.value&=~8u;
        D3DMATRIX rotation;
        if(vm->rotation.x!=0){D3DXMatrixRotationX(&rotation,vm->rotation.x);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        if(vm->rotation.y!=0){D3DXMatrixRotationY(&rotation,vm->rotation.y);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        if(vm->rotation.z!=0){D3DXMatrixRotationZ(&rotation,vm->rotation.z);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        vm->flags.value&=~4u;
    }
    D3DMATRIX world=vm->savedTransform;
    world._41=vm->offset.x+vm->position.x+vm->extraOffset.x+world._41;
    world._42=vm->offset.y+vm->position.y+vm->extraOffset.y+world._42;
    world._43=vm->offset.z+vm->position.z+vm->extraOffset.z;
    reinterpret_cast<ProjectedRendererView *>(renderer)->world=world;
    return 0;
}
