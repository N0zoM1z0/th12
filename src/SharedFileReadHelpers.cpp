#include "SharedFile.hpp"
#include <stdlib.h>

extern unsigned int g_InputRuntimeFlags;
extern CRITICAL_SECTION g_FileCriticalSection;
extern unsigned char g_FileCriticalDepth;

unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size)
{
    if (g_SharedFile == INVALID_HANDLE_VALUE)
        return 0;
    HANDLE file = g_SharedFile;
    unsigned char *buffer = static_cast<unsigned char *>(malloc(size));
    if (!buffer)
    {
        CloseHandle(file);
        return 0;
    }
    DWORD read;
    ReadFile(file, buffer, size, &read, 0);
    return buffer;
}
int __cdecl CloseSharedReplayReader()
{
    if (g_SharedFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(g_SharedFile);
        if (g_InputRuntimeFlags & 0x8000)
        {
            LeaveCriticalSection(&g_FileCriticalSection);
            --g_FileCriticalDepth;
        }
    }
    return 0;
}
