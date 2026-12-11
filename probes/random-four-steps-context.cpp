#include "RandomFourSteps.hpp"

// Independent input and direct generator use preserve its real ABI.
extern "C" unsigned int __stdcall RandomFourStepsProbe(RandomStateView *self,
    RandomStateView *other, int direct)
{
    if (direct) return RandomNext16(other);
    return RandomFourSteps(self);
}
