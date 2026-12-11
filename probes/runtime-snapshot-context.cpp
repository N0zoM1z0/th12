#include "RuntimeSnapshot.hpp"
#include "SharedFile.hpp"
#include "ErrorLog.hpp"

extern "C" int __stdcall RuntimeSnapshotProbe(int operation, const char *filename,
    const void *bytes, unsigned int size, LogBufferView *log, const char *format)
{
    if (operation == 0) return CaptureRuntimeSnapshot(filename);
    if (operation == 1) return OpenSharedFileForWrite(filename);
    if (operation == 2) return WriteSharedFile(bytes, size);
    AppendLog(log, format, size);
    return 0;
}
