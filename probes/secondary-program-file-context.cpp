#include "SecondaryProgramFile.hpp"
#include "ResourceFile.hpp"

// The independent resource-load arm preserves dynamic size/mode arguments;
// the real program-file caller supplies null size and archive mode zero.
extern "C" int __stdcall SecondaryProgramFileProbe(int operation,
    SecondaryProgramWithExtensions *program, const char *filename,
    unsigned int *size, int fromDisk)
{
    if (operation)
        return reinterpret_cast<int>(LoadResourceFile(filename, size, fromDisk));
    return program->SecondaryProgramWithExtensions::LoadFile(filename);
}
