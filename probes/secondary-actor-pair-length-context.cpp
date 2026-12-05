#include "SecondaryActorPairLength.hpp"
#include "SecondaryMotion.hpp"

// The native caller passes a two-component field at object+9Ch. This bounded
// probe supplies the same physical XY input without claiming caller closure.
extern "C" float __stdcall SecondaryActorPairLengthProbe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryActorPairLength(&pairs[index]);
}
