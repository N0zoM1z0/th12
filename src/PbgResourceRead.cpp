#include "PbgResFileRuntime.hpp"
#include "PbgLowLevelFile.hpp"
#include "Archive.hpp"
#include <string.h>

extern const unsigned int g_PbgFileVtable[];
extern const char g_PbgFileReadMode[];
unsigned int __stdcall GetPbgArchivedResourceSize(ArchiveStateView *, const char *);

namespace
{
struct PbgDiskResource : PbgLowLevelFileView
{
    PbgDiskResource()
    {
        vtable = g_PbgFileVtable;
        handle = INVALID_HANDLE_VALUE;
        access = 0;
    }
};
}

void *__fastcall ReadPbgResourceByName(const char *filename)
{
    PbgResResourceRecordView *record = FindPbgResourceRecord(filename);
    if (record)
    {
        const char *slash = strchr(filename, '/');
        return ReadArchivedFile(reinterpret_cast<ArchiveStateView *>(record),
            slash ? slash + 1 : filename, 0);
    }

    PbgDiskResource file;
    file.Open(filename, g_PbgFileReadMode);
    unsigned int length = file.handle == INVALID_HANDLE_VALUE ? 0 :
        GetFileSize(file.handle, 0);
    return file.ReadWhole(length);
}

unsigned int __fastcall GetPbgResourceSizeByName(const char *filename)
{
    PbgResResourceRecordView *record = FindPbgResourceRecord(filename);
    if (record)
    {
        const char *slash = strchr(filename, '/');
        if (slash) filename = slash + 1;
        return GetPbgArchivedResourceSize(reinterpret_cast<ArchiveStateView *>(record), filename);
    }

    PbgDiskResource file;
    file.Open(filename, g_PbgFileReadMode);
    unsigned int length = 0;
    if (file.handle != INVALID_HANDLE_VALUE)
        length = GetFileSize(file.handle, 0);
    return length;
}
