#include "SceneAnimationPreservingBinding.hpp"

extern "C" void __stdcall SceneAnimationPreservingBindingProbe(SceneAnimationFileView *file,
    SceneAnimationVmView *vm, int script)
{
    BindSceneAnimationScriptPreservingVm(file, vm, script);
}
