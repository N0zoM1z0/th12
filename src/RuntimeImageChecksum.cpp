#include "RuntimeMainLoop.hpp"
#include "ResourceFile.hpp"
#include <stdlib.h>

namespace
{
struct RuntimeImageChecksumFields
{
    unsigned char unknown000[0x998];
    unsigned int checksum, size;
};
typedef char RuntimeImageChecksumLayout[(offsetof(RuntimeImageChecksumFields,checksum)==0x998 &&
    offsetof(RuntimeImageChecksumFields,size)==0x99c)?1:-1];
}

int __cdecl ComputeRuntimeImageChecksum()
{
    char filename[MAX_PATH+1];
    if (GetModuleFileNameA(0, filename, sizeof(filename)))
    {
        unsigned int checksum = 0;
        unsigned int size;
        unsigned int *words = reinterpret_cast<unsigned int *>(LoadResourceFile(filename, &size, 1));
        // Preserve the base allocation independently of the advancing cursor.
        // The native owner retains it in a local memory cell across the sum.
        unsigned int *volatile allocation = words;
        if (!words) return -1;
        int count = static_cast<int>(size) / 4 - 1;
        for (int i = 0; i < count; ++i, ++words) checksum += *words;
        free(allocation);
        RuntimeImageChecksumFields &runtime = *reinterpret_cast<RuntimeImageChecksumFields *>(&g_MainRuntime);
        runtime.size = size;
        runtime.checksum = checksum;
        return static_cast<int>(checksum);
    }
    return -1;
}
