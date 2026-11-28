// Virtual slots reached through a dynamic receiver; never executed.
#include "LaserDataConstruction.hpp"
extern "C" int __stdcall LaserCurveControlsProbe(LaserCurveInf *laser, int slot)
{
    if (slot) return laser->LaserCurveInf::Slot50();
    return laser->LaserCurveInf::Slot30();
}
