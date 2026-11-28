#include "SecondaryDropEmission.hpp"
#include "SecondaryItemFactory.hpp"

void __stdcall EmitSecondaryDrops(SecondaryDropDistributionView *drops,
    const CameraVector *position)
{
    if (drops->primaryType)
        CreateSecondaryItem(drops->primaryType, position,
            -1.5707963705062866f, 2.200000047683716f);
    DistributeSecondaryDrops(drops, position);
    drops->primaryType = 0;
}
