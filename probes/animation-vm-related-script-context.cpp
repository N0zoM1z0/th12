#include "AnimationVmRelatedScript.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationVm.hpp"

// The menu callers select a VM from the root's draw-node chain before
// updating the selected VM event. This bounded probe retains that use.
extern "C" int __stdcall AnimationVmRelatedScriptProbe(SceneAnimationVmView *root, int script, short event)
{
    SceneAnimationVmView *vm = FindRelatedAnimationVmByScript(root, script);
    if (!vm) return 0;
    vm->Notify(event);
    return vm->id;
}
