#include "RuntimeSceneStartup.hpp"
#include "PbgResourceSession.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
extern "C" int __stdcall RuntimeGameArchiveProbe(int operation, PbgResourceSessionView *archive,
    const char *name, unsigned int *size, int fromDisk, ErrorLogBufferView *error)
{
    if (operation == 0) return OpenRuntimeGameArchive();
    if (operation == 1) return OpenPbgFileSession(archive, name);
    if (operation == 2) return reinterpret_cast<int>(LoadResourceFile(name, size, fromDisk));
    AppendErrorLog(error, name, fromDisk);
    return 0;
}
