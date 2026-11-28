#include "SecondaryEndingControllerMath.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SceneAnimationFactory.hpp"
#include "MainRuntime.hpp"
#include <string.h>

const char g_SecondaryEndingBreakScript[] = "UFO_EtBreak2";

namespace EndingMath = SecondaryEndingControllerMath;

void __cdecl RunSecondaryEndingController()
{
    SecondaryEndingControllerView *self = static_cast<SecondaryEndingControllerView *>(g_SessionOwner4534);
    SecondaryActorCreationParameters parameters;
    memset(&parameters, 0, sizeof(parameters));
    parameters.position.x = self->actor->state.world.position.x;
    parameters.position.y = self->actor->state.world.position.y;
    parameters.counterValue = 3000;
    parameters.primaryDrop = 0;
    parameters.value1604 = 0;
    CreateSecondaryActor(g_SecondaryEndingBreakScript, &parameters);
    QueuePositionedSound(6, self->actor->state.world.position.x);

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
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else
    {
        vm->offset.x = static_cast<float>(position->x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(position->y + 16.0);
        vm->offset.z = position->z;
    }
    file->BindScript(vm, 208);
    PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    CameraVector effectPosition;
    effectPosition.x = static_cast<float>(self->actor->state.world.position.x + 32.0 + 192.0);
    effectPosition.y = static_cast<float>(self->actor->state.world.position.y + 16.0);
    effectPosition.z = self->actor->state.world.position.z;
    for (int count = 0; count < 10; ++count)
        CreateSecondaryRetainedEffect(1, &effectPosition);

    SecondaryItemView *item = NULL;
    if (self->secondCount)
    {
        if (self->firstCount)
            item = CreateSecondaryItem(18, &self->actor->state.world.position, -1.57079637f, 0.0f);
        else
            item = CreateSecondaryItem(17, &self->actor->state.world.position, -1.57079637f, 0.0f);
    }
    else if (self->firstCount)
        item = CreateSecondaryItem(16, &self->actor->state.world.position, -1.57079637f, 0.0f);
    if (item)
    {
        EndingMath::Item(item).firstCount = self->firstCount;
        EndingMath::Item(item).secondCount = self->secondCount;
        EndingMath::Item(item).mode = self->mode;
    }
    SecondaryEndingControllerSettings *settings =
        reinterpret_cast<SecondaryEndingControllerSettings *>(&g_SessionSettings);
    switch (self->mode)
    {
    case 1:
        if (item)
        {
            EndingMath::Item(item).factor = settings->current < settings->limit ? 1.0f : 2.0f;
            EndingMath::Notify(self, item, true);
        }
        CreateSecondaryItem(4, &self->actor->state.world.position, -1.57079637f, 2.2f);
        CreateSecondaryItem(13, &self->actor->state.world.position, -1.57079637f, 2.2f);
        break;
    case 2:
        if (item)
        {
            EndingMath::Item(item).factor = EndingMath::Factor(2, self->factor);
            EndingMath::Notify(self, item, false);
        }
        CreateSecondaryItem(14, &self->actor->state.world.position, -1.57079637f, 2.2f);
        break;
    case 3:
        if (item)
        {
            EndingMath::Item(item).factor = 2.0f;
            EndingMath::Notify(self, item, false);
        }
        CreateSecondaryItem(5, &self->actor->state.world.position, -1.57079637f, 2.2f);
        CreateSecondaryItem(15, &self->actor->state.world.position, -1.57079637f, 2.2f);
        break;
    case -1:
        switch (settings->selection)
        {
        case 1: CreateSecondaryItem(13, &self->actor->state.world.position, -1.57079637f, 2.2f); break;
        case 2: CreateSecondaryItem(14, &self->actor->state.world.position, -1.57079637f, 2.2f); break;
        case 3: CreateSecondaryItem(15, &self->actor->state.world.position, -1.57079637f, 2.2f); break;
        }
        if (item)
        {
            EndingMath::Item(item).factor = EndingMath::Factor(-1, self->factor);
            EndingMath::Item(item).firstCount = self->firstCount;
            EndingMath::Item(item).secondCount = self->secondCount;
            EndingMath::Item(item).mode = self->mode;
            if (self->secondCount) EndingMath::Notify(self, item, false);
        }
        break;
    case 0:
        break;
    }
}
