#include "AnimationVmRelatedScript.hpp"
#include "SceneAnimationVm.hpp"

SceneAnimationVmView *__stdcall FindRelatedAnimationVmByScript(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
    {
        if (node->vm->scriptId == script || (script == -1 && node->vm != root))
            return node->vm;
    }
    return 0;
}
