#include "SecondaryTrailEffect.hpp"

extern "C" void __stdcall SecondaryTrailPolarProbe(SecondaryTrailPoint *point,float angle,float radius)
{
    point->Set(angle,radius);
}
