#include "SecondaryEndingItemPickup.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include <math.h>

extern unsigned int g_StageVariant;

float __stdcall SecondaryEndingItemAngle(const CameraVector *position)
{
    SecondaryEndingControllerView *controller =
        static_cast<SecondaryEndingControllerView *>(g_SessionOwner4534);
    unsigned int id = controller->secondaryActorId;
    if (id)
    {
        for (SecondaryMasterActorNodeView *node = g_SecondaryMaster->first; node; node = node->next)
        {
            const SecondaryActorConstructionView *candidate =
                reinterpret_cast<const SecondaryActorConstructionView *>(node->actor);
            if (candidate->unknown27b4 == id)
            {
                // The list entry validates the ID; the controller's actor supplies the target.
                const SecondaryActorConstructionView *target = controller->actor;
                __declspec(align(8)) float delta[2];
                delta[1] = target->state.world.position.x - position->x;
                delta[0] = target->state.world.position.y - position->y;
                if (delta[0] == 0.0f && delta[1] == 0.0f)
                    return 1.5707963705062866f;
                volatile float &angle = delta[1];
                angle = static_cast<float>(atan2(static_cast<double>(delta[0]),
                                                  static_cast<double>(delta[1])));
                return angle;
            }
        }
    }
    return 0.0f;
}

void __stdcall CollectSecondaryEndingItem(int type)
{
    SecondaryEndingControllerView *controller =
        static_cast<SecondaryEndingControllerView *>(g_SessionOwner4534);
    switch (type)
    {
    case 1:
    {
        int mode = controller->mode;
        int &count = mode == -1 ? controller->secondCount : controller->firstCount;
        count = static_cast<int>(static_cast<unsigned int>(count) + 1);
        if (controller->factor >= 1.0f) return;
        switch (mode)
        {
        case -1: case 1: case 2: case 3: goto AddStageScaledFactor;
        }
        break;
    }
    case 2:
    {
        int mode = controller->mode;
        int &count = mode == -1 ? controller->firstCount : controller->secondCount;
        count = static_cast<int>(static_cast<unsigned int>(count) + 1);
        if (controller->factor >= 1.0f) return;
        switch (mode)
        {
        case -1: case 1: case 2: case 3: goto AddStageScaledFactor;
        }
        break;
    }
    case 10: case 11: case 12:
        if (controller->factor >= 1.0f) return;
        switch (controller->mode)
        {
        case -1: case 1: case 2: case 3:
            controller->factor = static_cast<float>(controller->factor + 0.10000000149011612);
        }
        break;
    AddStageScaledFactor:
        controller->factor = static_cast<float>(0.03200000151991844 -
            static_cast<int>(g_StageVariant) * 0.0020000000949949026 + controller->factor);
        break;
    }

    if (!(controller->factor >= 1.0f)) return;
    controller->factor = 1.0f;
    QueuePositionedSound(48, controller->actor->state.world.position.x);
    SignalSecondaryAnimationEvent(AnimationVmId(controller->animationId), 2);

    switch (controller->mode)
    {
    case 1:
        CreateSecondaryItem(4, &controller->actor->state.world.position, -1.5707963705062866f, 2.2f);
        break;
    case 3:
        CreateSecondaryItem(7, &controller->actor->state.world.position, -1.5707963705062866f, 2.2f);
        break;
    case -1:
    {
        const SecondaryEndingControllerSettings *settings =
            reinterpret_cast<const SecondaryEndingControllerSettings *>(&g_SessionSettings);
        switch (settings->selection)
        {
        case 1:
            CreateSecondaryItem(13, &controller->actor->state.world.position, -1.5707963705062866f, 2.2f);
            break;
        case 2:
            CreateSecondaryItem(14, &controller->actor->state.world.position, -1.5707963705062866f, 2.2f);
            break;
        case 3:
            CreateSecondaryItem(15, &controller->actor->state.world.position, -1.5707963705062866f, 2.2f);
            break;
        }
        break;
    }
    }
}
