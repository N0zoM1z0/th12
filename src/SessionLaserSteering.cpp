#include "SessionLaserSteering.hpp"
#include "SessionObjectPolar.hpp"
#include "SecondaryRotatedContactGeometry.hpp"
#include "SecondaryRibbonMath.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(fabs)

int __stdcall SteerStartupInfiniteLasers(const SessionLaserSteeringInputView *input)
{
    SessionLaserSteeringListView *owner = static_cast<SessionLaserSteeringListView *>(g_SessionOwner44f4);
    LaserDataInf *node = owner->first;
    owner->cursor = node;
    while (node)
    {
        if (node->unknown010 == 1 && node->transitionState == 3)
        {
            LaserInfiniteInf *laser = static_cast<LaserInfiniteInf *>(node);
            LaserInfiniteInitialDataView &settings =
                *reinterpret_cast<LaserInfiniteInitialDataView *>(laser->extension.bytes);
            const SessionLaserStartupView &timing = *reinterpret_cast<const SessionLaserStartupView *>(laser);
            CameraVector point;
            float distance = static_cast<float>(laser->length / 10.0);
            reinterpret_cast<SessionObjectPolarPair *>(&point)->SetPolar(laser->angle, distance);
            point.x = laser->position.x + point.x;
            point.y = laser->position.y + point.y;
            // The native third scratch lane has no established initial value.
            // The actual geometry provider consumes only X/Y, so supply a
            // defined Z without inventing a dependence on the stack contents.
            point.z = laser->position.z;
            settings.angle = NormalizeAngle(static_cast<float>(settings.angle - input->angleDelta));
            int contact = ClassifyRotatedSecondaryContactGeometry(&point, laser->angle, 5.0f, laser->length);
            // Contact short-circuits the native signed startup-frame test.
            if (contact != 1 &&
                (laser->firstTime.current < static_cast<int>(static_cast<unsigned int>(timing.startup) - 60u) ||
                 laser->transitionState != 3))
            {
                laser->firstVm.flags.value &= ~0x10000u;
                laser->unknown65c = 0;
                float difference = SecondaryRibbonSegmentAngleDifference(settings.angle, laser->angle);
                float magnitude = static_cast<float>(fabs(difference));
                if (magnitude < 0.04908738657832146)
                    laser->angle += difference;
                else
                    laser->angle = static_cast<float>(difference * 0.10000000149011612 + laser->angle);
                laser->angle = NormalizeAngle(laser->angle);
            }
            else
            {
                laser->firstVm.flags.value |= 0x10000u;
                laser->firstVm.alternateColor = 0xffff4040u;
            }
            owner = static_cast<SessionLaserSteeringListView *>(g_SessionOwner44f4);
        }
        if (!owner->cursor) break;
        node = owner->cursor->next;
        owner->cursor = node;
    }
    return 0;
}
