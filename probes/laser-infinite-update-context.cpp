#include "LaserDataConstruction.hpp"

// Keep the actual command and update owners in the comparison image.
extern "C" int __stdcall LaserInfiniteUpdateProbe(LaserInfiniteInf *laser)
{
    return laser->LaserInfiniteInf::Slot08();
}
