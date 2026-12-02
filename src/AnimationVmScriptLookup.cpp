#include "AnimationVmScriptLookup.hpp"
#include "SceneAnimationVm.hpp"

AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *id,int script)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(*id)));
    if(!vm) *id=0;
    for(SceneVmNodeView *node=&vm->drawNode;node;node=node->next)
    {
        SceneAnimationVmView *child=node->vm;
        if(child->scriptId==script || script==-1)
            return AnimationVmId(child->id);
    }
    return AnimationVmId(0);
}
