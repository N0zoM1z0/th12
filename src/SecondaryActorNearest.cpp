#include "SecondaryActorNearest.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"

SecondaryActorConstructionView *__stdcall FindNearestSecondaryActor(
    const CameraVector *position, float radius)
{
    radius *= radius;
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    SecondaryActorConstructionView *nearest = 0;
    while (node)
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryMasterActorNodeView *next = node->next;
        unsigned int flags = actor->state.flags;
        if (!(flags & 0x21) && !(flags & 0x6000000))
        {
            const CameraVector &other = actor->state.world.position;
            float distance = static_cast<float>(
                (static_cast<double>(position->x) - other.x) *
                (static_cast<double>(position->x) - other.x) +
                (static_cast<double>(position->y) - other.y) *
                (static_cast<double>(position->y) - other.y));
            if (distance < radius)
            {
                radius = distance;
                nearest = actor;
            }
        }
        node = next;
    }
    return nearest;
}
