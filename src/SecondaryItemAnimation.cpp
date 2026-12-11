#include "SecondaryItemAnimation.hpp"
#include "SecondaryProgramExtension.hpp"

void __stdcall BindSecondaryItemVm(SceneAnimationVmView *vm, SceneAnimationFileView *file, int script)
{
    vm->Reset();
    vm->unknown498[5] = 0x10;
    vm->unknown498[4] = 0x10;
    file->BindScript(vm, script);
}

int __stdcall ResetSecondaryItemPrimaryAnimation(SecondaryItemView *item)
{
    SecondaryHostFilesView *files = g_SecondaryActorFiles;
    int script = item->type;
    item->state = 2;
    SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(files->file);
    script += 0xa5;
    item->primaryVm.Reset();
    item->primaryVm.unknown498[5] = 0x10;
    item->primaryVm.unknown498[4] = 0x10;
    file->BindScript(&item->primaryVm, script);
    return 0;
}
