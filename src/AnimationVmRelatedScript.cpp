#include "AnimationVmRelatedScript.hpp"
#include "SceneAnimationVm.hpp"

SceneAnimationVmView *__stdcall FindRelatedAnimationVmByScript(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
    {
        SceneAnimationVmView *vm = node->vm;
        if (vm->scriptId == script || (script == -1 && vm != root))
            return vm;
    }
    return 0;
}
