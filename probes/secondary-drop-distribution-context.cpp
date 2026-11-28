#include "SecondaryDropDistribution.hpp"
#include "Random.hpp"

// Independent generator input retains its actual receiver contract instead
// of specializing every call to the distributor's text-global state.
// This address-anchor image is never run.
extern "C" unsigned int __stdcall SecondaryDropDistributionProbe(int operation,
    SecondaryDropDistributionView *drops,const CameraVector *position,RandomStateView *random)
{
    if(operation) return RandomNext32(random);
    DistributeSecondaryDrops(drops,position);return 0;
}
