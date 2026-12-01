// Qualified virtual calls keep both concrete owners reachable; never executed.
#include "LaserDataConstruction.hpp"
extern "C" int __stdcall LaserVectorControlsProbe(LaserLineInf *line, LaserCurveInf *curve, int family)
{
    if (family) return curve->LaserCurveInf::Slot2c();
    return line->LaserLineInf::Slot2c();
}
