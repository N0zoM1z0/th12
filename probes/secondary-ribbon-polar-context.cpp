#include "SecondaryRibbonMath.hpp"

extern "C" void __stdcall SecondaryRibbonPolarProbe(SecondaryRibbonPair *pair, float angle, float radius)
{
    pair->SetPolar(angle, radius);
}
