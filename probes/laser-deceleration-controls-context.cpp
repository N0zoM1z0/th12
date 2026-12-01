// Qualified virtual owners and a variable sound request; never executed.
#include "LaserDataConstruction.hpp"
#include "SoundEffectEnqueue.hpp"
extern "C" int __stdcall LaserDecelerationControlsProbe(LaserLineInf *line,
    LaserCurveInf *curve, int family, int sound)
{
    if (sound >= 0) QueueMenuSound(sound);
    if (family) return curve->LaserCurveInf::Slot34();
    return line->LaserLineInf::Slot34();
}
