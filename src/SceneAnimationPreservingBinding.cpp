#include "SceneAnimationPreservingBinding.hpp"
#include <string.h>

void __stdcall BindSceneAnimationScriptPreservingVm(SceneAnimationFileView *file,
    SceneAnimationVmView *vm, int script)
{
    if (file->scripts[script] && !file->busy)
    {
        vm->scriptId = static_cast<short>(script);
        vm->fileId = static_cast<unsigned short>(file->index);
        vm->flags.value &= ~0xc00u;
        vm->file = file;
        vm->instruction = vm->scriptStart = file->scripts[script];
        vm->time.SetFrame(-1);
        vm->flags.value &= ~1u;
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        ++reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts;
    }
    else memset(vm, 0, sizeof(*vm));
}
