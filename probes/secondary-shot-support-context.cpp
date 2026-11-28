#include "SecondaryShots.hpp"

// Independent actual XY/angle/radius inputs; this diagnostic image is not run.
extern "C" void __stdcall SecondaryShotOffsetProbe(SecondaryShotOffset *out,
    float angle,float radius)
{
    out->Set(angle,radius);
}
