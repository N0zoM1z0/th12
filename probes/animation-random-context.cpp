#include "AnimationRandom.hpp"

extern "C" float __stdcall AnimationRandomProbe(int kind, RandomStateView *random,
    float maximum)
{
    switch (kind)
    {
    case 0: return AnimationRandomUnit(random);
    case 1: return AnimationRandomSignedUnit(random);
    case 2: return AnimationRandomRange(random, maximum);
    case 3: return AnimationRandomSignedRange(random, maximum);
    }
    return static_cast<float>(RandomNext32(random));
}
