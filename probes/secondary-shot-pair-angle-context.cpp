#include "SecondaryShotMath.hpp"
#include "SecondaryMotion.hpp"

// Independent dynamic typed input; no original caller is claimed.
extern "C" float __stdcall SecondaryShotPairAngleProbe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryShotPairAngle(&pairs[index]);
}
