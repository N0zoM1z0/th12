#include "SecondaryShotMath.hpp"
#include "SecondaryMotion.hpp"

// Independent dynamic typed input; no original caller is claimed.
extern "C" float __stdcall SecondaryShotVelocityLengthProbe(
    const SecondaryMotionView *motions, int index)
{
    return SecondaryShotVelocityLength(&motions[index]);
}
