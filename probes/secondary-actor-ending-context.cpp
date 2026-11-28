#include "SecondaryActorEnding.hpp"
#include "SecondaryItemFactory.hpp"
#include "Random.hpp"

// Independent actual owner/lower inputs retain the distribution, generator and
// factory contracts instead of specializing them to one actor/default motion.
// This address-anchor image is never run and cannot close the controller cycle.
extern "C" int __stdcall SecondaryActorEndingProbe(int operation,
    SecondaryActorConstructionView *self,SecondaryDropDistributionView *drops,
    const CameraVector *position,RandomStateView *random,int type,float angle,float speed)
{
    switch(operation)
    {
    case 0: return EndSecondaryActor(self);
    case 1: DistributeSecondaryDrops(drops,position);return 0;
    case 2: return RandomNext32(random);
    }
    return reinterpret_cast<int>(CreateSecondaryItem(type,position,angle,speed));
}
