#include "SecondaryEndingControllerAngle.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include <math.h>

float __stdcall SecondaryEndingControllerAwayAngle(
    const SecondaryEndingControllerView *controller, const CameraVector *position)
{
    unsigned int id = controller->secondaryActorId;
    if (id)
    {
        for (SecondaryMasterActorNodeView *node = g_SecondaryMaster->first; node; node = node->next)
        {
            const SecondaryActorConstructionView *candidate =
                reinterpret_cast<const SecondaryActorConstructionView *>(node->actor);
            if (candidate->unknown27b4 == id)
            {
                // The list validates the ID; the live controller pointer supplies
                // the position, which need not be the list entry's actor.
                const SecondaryActorConstructionView *target = controller->actor;
                __declspec(align(8)) float delta[2];
                delta[1] = position->x - target->state.world.position.x;
                delta[0] = position->y - target->state.world.position.y;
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
