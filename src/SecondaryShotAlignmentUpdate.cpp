#include "SecondaryShotAlignmentUpdate.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryActorNearest.hpp"
#include "SecondaryActorLookup.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "AnimationVmEvents.hpp"
#include "AngleMath.hpp"
#include "StageTween.hpp"

int __fastcall UpdateSecondaryAlignmentShot(SecondaryActorReferencesView *,
    SecondaryShotView *shot)
{
    if (shot->state == 2)
        return 0;

    SecondaryMasterView *master = g_SecondaryMaster;
    if (!master)
        shot->trackedActor = 0;
    if (shot->time.current < 1000 && shot->time.current >= 5)
    {
        if (master)
        {
            shot->trackedActor = FindNearestSecondaryActor(&shot->motion.position, 192.0f);
            if (shot->trackedActor)
                shot->trackedSerial = shot->trackedActor->unknown27b4;
        }
        if (!SecondaryActorIdExists(shot->trackedSerial))
        {
            shot->trackedActor = 0;
            shot->trackedSerial = 0;
        }
        SecondaryActorConstructionView *target = shot->trackedActor;
        if (target &&
            target->state.world.position.y >= static_cast<double>(shot->motion.position.y) - 16.0 &&
            target->state.world.position.y <= static_cast<double>(shot->motion.position.y) + 32.0)
        {
            shot->motion.speed = 0;
            shot->motion.velocity.x = 0;
            shot->motion.velocity.y = 0;
            SignalSecondaryAnimationEvent(AnimationVmId(shot->animationId), 2);
            SetStageTimer(&shot->time, 1000);
            // The event can change live state; the native body reloads the target.
            float direction = shot->trackedActor->state.world.position.x < shot->motion.position.x
                ? 3.1415927410125732f : 0.0f;
            *reinterpret_cast<float *>(&shot->unknown070) = direction;
        }
    }
    if (shot->time.current == 1004)
    {
        shot->motion.speed = 24.0f;
        shot->motion.angle = NormalizeAngle(NormalizeAngle(
            *reinterpret_cast<float *>(&shot->unknown070)));
    }
    return 0;
}
