#include "RuntimeMainLoop.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "ResourceFile.hpp"
#include "WholeFile.hpp"
#include "ErrorLog.hpp"

extern "C" int __stdcall RuntimeConfigurationProbe(int operation, MainRuntimeView *runtime,
    ReplaySettingsSnapshotView *snapshot, const char *filename, unsigned int *size, int fromDisk,
    const void *data, LogBufferView *log, ErrorLogBufferView *error)
{
    switch (operation)
    {
    case 0: return LoadRuntimeConfiguration(runtime);
    case 1: snapshot->Initialize(); return 0;
    case 2: return reinterpret_cast<int>(LoadResourceFile(filename,size,fromDisk));
    case 3: return WriteWholeFile(filename,data,*size);
    case 4: AppendLog(log,filename,*size); return 0;
    default: AppendErrorLog(error,filename,*size); return 0;
    }
}
