#include "LaserDataConstruction.hpp"

extern "C" int __stdcall LaserCurveUpdateProbe(LaserCurveInf *curve)
{
    return curve->LaserCurveInf::Slot08();
}
