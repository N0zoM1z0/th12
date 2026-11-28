#include "LaserDataConstruction.hpp"
#include <new>

// Constructor/ABI diagnostic only. Unimplemented concrete virtual entries
// remain unresolved address anchors, so this image is never a runtime fixture.
extern "C" LaserLineInf *__stdcall LaserDataConstructionProbe(void *baseStorage)
{
    new (baseStorage) LaserDataInf;
    return new LaserLineInf;
}
