#include "PbgResFileRuntime.hpp"
#include "Archive.hpp"
#include "PbgLowLevelFile.hpp"

unsigned int __stdcall GetPbgArchivedResourceSize(ArchiveStateView *, const char *);

// Retain independent archive and file operations alongside the real lookup.
extern "C" void *__stdcall PbgResourceReadProbe(int operation, const char *name,
    ArchiveStateView *archive, unsigned char *destination, PbgLowLevelFileView *file,
    const char *mode, unsigned int length)
{
    if (operation == 0) return ReadPbgResourceByName(name);
    if (operation == 1) return reinterpret_cast<void *>(GetPbgResourceSizeByName(name));
    if (operation == 2) return ReadArchivedFile(archive, name, destination);
    if (operation == 3) return reinterpret_cast<void *>(GetPbgArchivedResourceSize(archive, name));
    if (operation == 4) return reinterpret_cast<void *>(file->Open(name, mode));
    return file->ReadWhole(length);
}
