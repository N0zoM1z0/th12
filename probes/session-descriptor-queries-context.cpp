#include "SessionDescriptorQueries.hpp"

extern "C" int __stdcall SessionDescriptorQueriesProbe(int operation, int index, float *extent)
{
    switch (operation)
    {
    case 0: return GetSessionDistortionIndex();
    case 1: return GetSessionEmissionScript(index);
    default: *extent = GetSessionEmissionExtent(index); return 0;
    }
}
