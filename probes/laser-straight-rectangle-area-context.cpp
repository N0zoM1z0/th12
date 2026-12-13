#include "LaserDataConstruction.hpp"

// Retain both genuine virtual owners in a non-runnable comparison graph.
extern "C" int __stdcall LaserStraightRectangleAreaProbe(LaserLineInf *line,
    LaserInfiniteInf *infinite, const CameraVector *center, const CameraVector *size,
    unsigned int flags, int respectProtection)
{
    int result = line->LaserLineInf::Slot18(center, size, flags, respectProtection);
    return result + infinite->LaserInfiniteInf::Slot18(center, size, flags, respectProtection);
}
