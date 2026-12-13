#include "LaserDataConstruction.hpp"
// Retain concrete virtual owners; this diagnostic image is never executed.
extern "C" void __stdcall LaserPackedCommandsProbe(LaserLineInf *line,
    LaserCurveInf *curve, int family)
{
    if (family) curve->LaserCurveInf::Slot00();
    else line->LaserLineInf::Slot00();
}
