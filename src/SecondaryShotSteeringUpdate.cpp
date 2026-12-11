#include "SecondaryShotSteeringUpdate.hpp"
#include "SecondaryActorNearest.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryShotPositionAngle.hpp"
#include "AngleDifferenceCopies.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "AngleMath.hpp"
#include <math.h>

// Native table entry 004A EBD8. The owner argument is the real callback
// input, but this update consults the global secondary actor master.
int __fastcall UpdateSecondarySteeringShot(SecondaryActorReferencesView *,
    SecondaryShotView *shot)
{
    if (shot->state == 2)
        return 0;

    SecondaryMasterView *master = g_SecondaryMaster;
    if (!master)
        shot->trackedActor = 0;
    else if (!shot->trackedActor)
    {
        CameraVector position = shot->motion.position;
        shot->trackedActor = FindNearestSecondaryActor(&position, 256.0f);
        if (shot->trackedActor)
            shot->trackedSerial = shot->trackedActor->unknown27b4;
    }

    SecondaryActorConstructionView *target = shot->trackedActor;
    if (target)
    {
        unsigned int serial = shot->trackedSerial;
        SecondaryMasterActorNodeView *node = serial ? master->first : 0;
        while (node)
        {
            SecondaryActorConstructionView *actor =
                reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
            if (actor->unknown27b4 == serial)
                break;
            node = node->next;
        }
        if (!node)
        {
            shot->trackedActor = 0;
            shot->trackedSerial = 0;
        }
        else if ((target->state.flags & 0x21) || (target->state.flags & 0x6000000))
            shot->trackedActor = 0;
        else
        {
            float difference = SecondaryShotAngleDifference(
                SecondaryShotPositionAngle(&shot->motion.position, &target->state.world.position),
                shot->motion.angle);
            float speed = shot->motion.speed;
            if (shot->time.current < 60)
            {
                float magnitude = static_cast<float>(fabs(static_cast<double>(difference)));
                if (magnitude >= static_cast<double>(0.7853981852531433f))
                {
                    speed = static_cast<float>(speed - static_cast<double>(0.2f));
                    if (speed < 4.0f) speed = 4.0f;
                }
                else if (magnitude < 0.2617993950843811f)
                {
                    speed = static_cast<float>(speed + static_cast<double>(0.2f));
                    if (speed > 16.0f) speed = 16.0f;
                }
                float adjustment = static_cast<float>(difference * static_cast<double>(0.08f));
                float angle = adjustment + shot->motion.angle;
                SetActorInstructionMotionAngle(&shot->motion, NormalizeAngle(angle));
                shot->motion.speed = speed;
            }
            else
                shot->motion.speed = static_cast<float>(speed + static_cast<double>(0.2f));
            return 0;
        }
    }
    float speed = static_cast<float>(shot->motion.speed + static_cast<double>(0.1f));
    if (speed > 16.0f) speed = 16.0f;
    shot->motion.speed = speed;
    return 0;
}
