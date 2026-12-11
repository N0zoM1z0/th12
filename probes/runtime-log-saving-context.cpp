#include "RuntimeWindowStartup.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"
extern "C" int __stdcall RuntimeLogSavingProbe(int operation, LogBufferView *log, const char *filename, const void *buffer, unsigned int size)
{
    if (operation == 0) SaveRuntimeLog();
    else if (operation == 1) return WriteWholeFile(filename, buffer, size);
    else AppendLog(log, filename, size);
    return 0;
}
