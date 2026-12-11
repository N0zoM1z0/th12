#include "RuntimeMainLoop.hpp"
#include "ResourceFile.hpp"

extern "C" int __stdcall RuntimeImageChecksumProbe(int operation, const char *filename, unsigned int *size, int fromDisk)
{
    if (!operation) return ComputeRuntimeImageChecksum();
    return reinterpret_cast<int>(LoadResourceFile(filename, size, fromDisk));
}
