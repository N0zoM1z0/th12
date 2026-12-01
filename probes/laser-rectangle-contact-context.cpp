// Qualified virtual calls with independent position/radius inputs; never run.
#include "LaserDataConstruction.hpp"
extern "C" int __stdcall LaserRectangleContactProbe(LaserLineInf *line,
    LaserInfiniteInf *infinite, LaserCurveInf *curve, const CameraVector *center,
    float radius, int family)
{
    if (family == 1) return infinite->LaserInfiniteInf::Slot24(center, radius);
    if (family == 2) return curve->LaserCurveInf::Slot24(center, radius);
    return line->LaserLineInf::Slot24(center, radius);
}
