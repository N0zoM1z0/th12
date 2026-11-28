#include "SecondaryDropEmission.hpp"
#include "Random.hpp"

// Retain the real distribution and RNG receiver contracts with independent
// inputs. The diagnostic address-anchor image is not executed.
extern "C" unsigned int __stdcall SecondaryDropEmissionProbe(int kind,
    SecondaryDropDistributionView *drops, const CameraVector *position,
    RandomStateView *random)
{
    if (kind) return RandomNext32(random);
    EmitSecondaryDrops(drops, position);
    return 0;
}
