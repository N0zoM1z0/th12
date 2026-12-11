#include "RandomFourSteps.hpp"

unsigned int __stdcall RandomFourSteps(RandomStateView *self)
{
    union Result
    {
        unsigned short words[4];
        unsigned int values[2];
    } result;
    result.words[0] = RandomNext16(self);
    result.words[1] = RandomNext16(self);
    result.words[2] = RandomNext16(self);
    result.words[3] = RandomNext16(self);
    return result.values[0];
}
