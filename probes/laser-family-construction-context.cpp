#include "LaserDataConstruction.hpp"

// Native factory allocation form, for constructor/ABI comparison only. Missing
// concrete virtual bodies remain anchors; this image is never executed.
extern "C" LaserDataInf *__stdcall LaserFamilyConstructionProbe(int family)
{
    switch (family)
    {
    case 1: return new LaserInfiniteInf;
    case 2: return new LaserCurveInf;
    }
    return 0;
}
