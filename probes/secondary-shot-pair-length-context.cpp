#include "SecondaryShotMath.hpp"
#include "SecondaryMotion.hpp"

// Independent dynamic typed input; no original caller is claimed.
extern "C" float __stdcall SecondaryShotPairLengthProbe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryShotPairLength(&pairs[index]);
}
