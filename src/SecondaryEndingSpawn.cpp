#include "SecondaryEndingSpawn.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <string.h>

const char *g_SecondaryEndingSpawnScripts[4] = {
    "UFO_Red", "UFO_Blue", "UFO_Green", "UFO_Rainbow"
};
int g_SecondaryEndingSpawnCounters[4] = {1600, 1900, 2100, 2300};

namespace
{
struct SecondaryEndingSpawnSettingsView
{
    unsigned char unknown000[8];
    int current;
    unsigned char unknown00c[0x88];
    int divisor;
};
typedef char EndingSpawnFields[(
    offsetof(SecondaryEndingSpawnSettingsView, divisor) == 0x94 &&
    offsetof(SecondaryEndingControllerView, unknown02c) == 0x2c &&
    offsetof(SecondaryEndingControllerView, unknown040) == 0x40 &&
    offsetof(SecondaryActorConstructionView, unknown103c) == 0x103c) ? 1 : -1];
}

void BeginSecondaryEndingController(SecondaryEndingControllerView *self, int mode)
{
    if (self->unknown02c) return;
    self->unknown02c = 1;

    SecondaryActorCreationParameters parameters;
    memset(&parameters, 0, sizeof(parameters));
    parameters.position.x = 0.0f;
    parameters.position.y = 128.0f;
    const SecondaryEndingSpawnSettingsView &settings =
        *reinterpret_cast<const SecondaryEndingSpawnSettingsView *>(&g_SessionSettings);
    parameters.primaryDrop = 0;
    parameters.value1604 = 0;
    parameters.counterValue = g_SecondaryEndingSpawnCounters[settings.current / settings.divisor];
    const int index = mode == -1 ? 3 : mode - 1;
    self->actor = CreateSecondaryActor(g_SecondaryEndingSpawnScripts[index], &parameters);
    self->secondaryActorId = self->actor->unknown27b4;
    self->actor->unknown103c = reinterpret_cast<unsigned int>(&SecondaryActorEndingCallback);
    self->mode = mode;

    RefreshSessionValueAnimationEvents(static_cast<SessionHostStorageView *>(g_SessionOwner43e4), -1);
    CreateSecondaryRetainedEffect(2, &parameters.position);
    AnimationVmId id = CreateSceneAnimationVmId(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile, 82, 23, NULL, 0);
    SceneAnimationVmView *banner = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, id));
    const short event = static_cast<short>((mode == -1 ? 3 : mode - 1) + 7);
    if (banner->callback)
        banner->callback(reinterpret_cast<AnimationEventVmView *>(banner), event);
    banner->event = event;

    reinterpret_cast<SceneVmTimer &>(self->time).SetFrame(-1);
    QueueMenuSound(0, 52);
    QueuePositionedSound(54, self->actor->state.world.position.x);

    const CameraVector *position = &self->actor->state.world.position;
    SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    if (!position)
    {
        const CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else
    {
        vm->offset.x = static_cast<float>(position->x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(position->y + 16.0);
        vm->offset.z = position->z;
    }
    file->BindScript(vm, 207);
    const unsigned int markerId = PublishSceneVmPrimaryBack(vm).value;
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    self->animationId = markerId;
    self->factor = 0.0f;
    self->firstCount = 0;
    self->secondCount = 0;
    self->unknown040 = CreateSceneAnimationVmId(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile, 134, 23, NULL, 0).value;
    self->notificationVmId = CreateSceneAnimationVmId(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile, 136, 23, NULL, 0).value;
    self->countdownEndFrame = 720;
}
