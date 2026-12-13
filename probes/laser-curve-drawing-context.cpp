#include "LaserDataConstruction.hpp"

extern "C" int __stdcall LaserCurveDrawingProbe(LaserCurveInf *curve)
{
    return curve->LaserCurveInf::Slot0c();
}
