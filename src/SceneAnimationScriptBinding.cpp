#include "SceneAnimationVm.hpp"
#include <string.h>

void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{
    if (scripts[script] && !busy)
    {
        vm->Reset();
        vm->scriptId = static_cast<short>(script);
        vm->fileId = static_cast<unsigned short>(index);
        vm->flags.value &= ~0xc00u;
        vm->file = this;
        // Capture the script after Reset and publish it to both cursors.
        vm->instruction = vm->scriptStart = scripts[script];
        vm->time.SetFrame(-1);
        vm->flags.value &= ~1u;
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        ++reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts;
    }
    else memset(vm, 0, sizeof(*vm));
}
void SceneAnimationFileView::BindScriptAtPosition(SceneAnimationVmView *vm,
    int script, const CameraVector *position)
{
    if (scripts[script] && !busy)
    {
        vm->Reset();
        vm->position = *position;
        vm->scriptId = static_cast<short>(script);
        vm->fileId = static_cast<unsigned short>(index);
        vm->flags.value &= ~0xc00u;
        vm->file = this;
        vm->instruction = vm->scriptStart = scripts[script];
        vm->time.SetFrame(-1);
        vm->flags.value &= ~1u;
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        ++reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts;
    }
    else memset(vm, 0, sizeof(*vm));
}
