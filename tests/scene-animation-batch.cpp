#include "SceneAnimationBatch.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale = 1.0f;

namespace
{
SceneAnimationVmView *batch;
AnimationDocumentSlotsView *replacementSlots;
int notifyCalls, executeCalls;
SceneAnimationVmView *executed[8];
short executedScripts[8];
bool binding;

void __fastcall Notify(AnimationEventVmView *vm, int event)
{
    assert(vm == reinterpret_cast<AnimationEventVmView *>(&batch[0]));
    assert(vm->event == -99 && event == -123);
    ++notifyCalls;
    // A subsequent array entry must consult the new live renderer.
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(replacementSlots);
}
}

int __stdcall ExecuteAnimationVm(AnimationVmView *value)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(value);
    assert(executeCalls < 8);
    executed[executeCalls] = vm;
    executedScripts[executeCalls++] = vm->scriptId;
    if (binding)
    {
        assert(vm->scriptStart && vm->instruction == vm->scriptStart);
        assert(vm->file && vm->fileId == vm->file->index);
        assert(vm->unknown3e8 == 0);
        vm->spriteId = static_cast<short>(vm->scriptId + 40);
    }
    return -1; // The batch deliberately ignores interpreter status.
}

int main()
{
    AnimationDocumentSlotsView *slots = static_cast<AnimationDocumentSlotsView *>(calloc(1, sizeof(*slots)));
    replacementSlots = static_cast<AnimationDocumentSlotsView *>(calloc(1, sizeof(*replacementSlots)));
    assert(slots && replacementSlots);
    SceneAnimationVmView vms[5];
    batch = vms;
    AnimationSpriteView sprites[5] = {0};
    AnimationDocumentView live = {0}, noTextures = {0};
    AnimationDocumentTextureView texture = {0};
    live.textures = &texture;
    slots->files[0] = &live;
    replacementSlots->files[1] = &live;
    replacementSlots->files[2] = &noTextures;
    for (int i = 0; i < 5; ++i)
    {
        vms[i].sprite = &sprites[i];
        vms[i].event = -99;
        sprites[i].fileIndex = i == 2 ? 1 : (i == 3 ? 2 : 0);
    }
    vms[0].callback = Notify;
    vms[4].sprite = 0;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(slots);
    NotifySceneAnimationBatch(0, 0, -123);
    NotifySceneAnimationBatch(vms, 5, -123);
    assert(notifyCalls == 1);
    assert(vms[0].event == -123 && vms[1].event == -99 && vms[2].event == -123);
    assert(vms[3].event == -99 && vms[4].event == -99);
    vms[2].sprite->fileIndex = -1;
    NotifySceneAnimationBatch(&vms[2], 1, 3);
    assert(vms[2].event == -123);

    // Nonnegative script IDs run even with no sprite or document.
    vms[0].scriptId = -1; vms[1].scriptId = 0; vms[2].scriptId = -32768;
    vms[3].scriptId = 7; vms[4].scriptId = 32767;
    ExecuteSceneAnimationBatch(0, 0);
    ExecuteSceneAnimationBatch(vms, 5);
    assert(executeCalls == 3 && executed[0] == &vms[1] &&
        executed[1] == &vms[3] && executed[2] == &vms[4]);
    assert(executedScripts[0] == 0 && executedScripts[1] == 7 &&
        executedScripts[2] == 32767);

    // The existing real reset and script binder are linked. Only execution
    // is a test observer, so this fixture checks the array's call protocol.
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file));
    unsigned char scriptA[4] = {0}, scriptB[4] = {0};
    unsigned char *scripts[4] = {0, scriptA, scriptB, 0};
    file.index = 6;
    file.scripts = scripts;
    binding = true;
    executeCalls = 0;
    vms[0].layer = 17; vms[0].offset.x = 12.5f;
    vms[3].event = 77;
    BindSceneAnimationBatch(0, 1, 0, 0);
    BindSceneAnimationBatch(vms, 1, &file, 3);
    assert(executeCalls == 2 && executed[0] == &vms[0] && executed[1] == &vms[1]);
    assert(executedScripts[0] == 1 && executedScripts[1] == 2);
    assert(vms[0].spriteId == 41 && vms[0].unknown3e8 == 41);
    assert(vms[1].spriteId == 42 && vms[1].unknown3e8 == 42);
    assert(vms[0].layer == 17 && vms[0].offset.x == 12.5f);
    assert(vms[2].scriptStart == 0 && vms[2].unknown3e8 == 0);
    assert(vms[3].event == 77);
    assert(reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts == 2);

    free(replacementSlots); free(slots);
    return 0;
}
