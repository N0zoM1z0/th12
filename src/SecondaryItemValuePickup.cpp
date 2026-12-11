#include "SecondaryItemValuePickup.hpp"
#include "SecondaryGraze.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionValueQueue.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "SecondaryInstructionUi.hpp"

int __stdcall ApplySecondaryItemValuePickup(SecondaryItemView *item, int selector)
{
    SessionValueQueueView &queue = *reinterpret_cast<SessionValueQueueView *>(
        reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0xc);
    int index = queue.count;
    if (index >= 3)
    {
        SecondaryGrazeSettingsView &settings = reinterpret_cast<SecondaryGrazeSettingsView &>(g_SessionSettings);
        settings.value = static_cast<int>(static_cast<unsigned int>(settings.value) + 100000u);
        if (settings.value > settings.limit) settings.value = settings.limit;
        PublishActorInstructionPopup(1000, &item->position, 0xff80ff80u);
        return 0;
    }
    SecondaryHostFilesView *files = g_SecondaryActorFiles;
    CameraVector target;
    target.y = 440.0f;
    item->primaryVm.flags.value &= ~1u;
    item->secondaryVm.flags.value &= ~1u;
    target.z = 0.0f;
    AnimationVmId id = CreateSceneAnimationVmId(files->file, selector + 201, 23, 0, 0);
    queue.Push(selector + 1);
    if (queue.phase == 4) --index;
    target.x = static_cast<float>(index * 21 + 52.0);
    AnimationVmExecutionView *vm = reinterpret_cast<AnimationVmExecutionView *>(FindAnimationVmById(g_RenderBatch, id));
    ConfigureAnimationPositionTween(vm, 15, 4, &item->primaryVm.position, &target);
    RefreshSessionValueAnimationEvents(static_cast<SessionHostStorageView *>(g_SessionOwner43e4), index);
    return 0;
}
