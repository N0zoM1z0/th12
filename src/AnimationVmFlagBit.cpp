#include "AnimationVmFlagBit.hpp"

void __stdcall SetSecondaryAnimationFlagBit1(const unsigned int *id)
{
    AnimationBindingVmView *vm=reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(g_RenderBatch,*reinterpret_cast<const AnimationVmId *>(id)));
    if(vm)
    {
        vm->flags|=2;
        if(!vm->marker018)
            for(AnimationBindingNodeView *node=vm->related;node;node=node->next)
                node->vm->flags|=2;
    }
}
void __stdcall ClearSecondaryAnimationFlagBit1(const unsigned int *id)
{
    AnimationBindingVmView *vm=reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(g_RenderBatch,*reinterpret_cast<const AnimationVmId *>(id)));
    if(vm)
    {
        vm->flags&=~2u;
        if(!vm->marker018)
            for(AnimationBindingNodeView *node=vm->related;node;node=node->next)
                node->vm->flags&=~2u;
    }
}
