#include "SceneAnimationVm.hpp"

void SceneAnimationFileView::RebindScript(SceneAnimationVmView *vm, int script)
{
    unsigned char *body = scripts[script];
    if (body && !busy)
    {
        vm->scriptId = static_cast<short>(script);
        vm->file = this;
        if (vm->flags.value & 0x400)
        {
            vm->flags.value = (vm->flags.value | 8) ^ 0x400;
            vm->scaleX = static_cast<float>(vm->scaleX * -1.0);
        }
        vm->flags.words.low = 7;
        vm->color = 0xffffffffu;
        vm->time.Clear();
        vm->tween0.Clear(); vm->tween1.Clear(); vm->tween2.Clear(); vm->tween3.Clear();
        vm->tween4.Clear(); vm->tween5.Clear(); vm->tween6.Clear(); vm->tween7.Clear();
        vm->flags.value &= ~0xc00u;
        vm->fileId = static_cast<unsigned short>(index);
        vm->file = this;
        vm->scriptStart = body;
        vm->instruction = body;
        vm->time.SetFrame(-1);
        vm->flags.value &= ~1u;
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        ++reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts;
    }
}
