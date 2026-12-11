#include "SecondaryItemAnimation.hpp"

// Retain independent real file/VM/script inputs to the two existing providers.
extern "C" int __stdcall SecondaryItemAnimationProbe(int operation, SecondaryItemView *item,
    SceneAnimationVmView *vm, SceneAnimationFileView *file, int script)
{
    switch (operation)
    {
    case 0: BindSecondaryItemVm(vm, file, script); break;
    case 1: return ResetSecondaryItemPrimaryAnimation(item);
    case 2: vm->Reset(); break;
    case 3: file->BindScript(vm, script); break;
    }
    return 0;
}
