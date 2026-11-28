#include "SecondaryActorArea.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"

namespace
{
struct ActorAreaDelta
{
    float x, y;
};

__forceinline bool OutsideActorAreaItemScreen(const CameraVector &at)
{
    return at.x + 2.0 <= -192.0 || at.x - 2.0 >= 192.0 ||
        at.y + 2.0 <= 0.0 || at.y - 2.0 >= 448.0;
}
}

void __stdcall DamageSecondaryActorsInCircle(const CameraVector *center,
    float radius, int emitItems)
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryMasterActorNodeView *next = node->next;
        if (actor->state.flags & 0x800)
        {
            const CameraVector &position = actor->state.world.position;
            ActorAreaDelta delta = {position.x - center->x, position.y - center->y};
            float reach = radius + 16.0;
            float squared = delta.x * delta.x + delta.y * delta.y;
            if (squared <= reach * reach)
            {
                actor->state.counter.Subtract(99999);
                if (!OutsideActorAreaItemScreen(position) && emitItems)
                    CreateSecondaryItem(9, &position,
                        -1.5707963705062866f, 0.6000000238418579f);
            }
        }
        node = next;
    }
}
