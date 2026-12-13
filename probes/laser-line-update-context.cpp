#include "LaserDataConstruction.hpp"

extern "C" int __stdcall LaserLineUpdateProbe(LaserLineInf *laser)
{
    return laser->LaserLineInf::Slot08();
}
