#include "RuntimeLaunchContext.hpp"
#include "FileSystem.hpp"
#include <shlobj.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
unsigned int g_InputRuntimeFlags;
CRITICAL_SECTION g_FileCriticalSection;
unsigned char g_FileCriticalDepth;
HANDLE g_RuntimeInstanceMutex;

namespace
{
void Shortcut(const char *module)
{
    assert(ResolveRuntimeShortcut(NULL, NULL) == 0);
    char path[MAX_PATH];
    DWORD n = GetFullPathNameA("build\\tests\\runtime-launch-context\\fixture.lnk",
        MAX_PATH, path, NULL);
    assert(n && n < MAX_PATH);
    WCHAR wide[MAX_PATH];
    assert(MultiByteToWideChar(CP_ACP, 0, path, -1, wide, MAX_PATH));
    DeleteFileA(path);
    assert(SUCCEEDED(CoInitialize(NULL)));
    IShellLinkA *link;
    assert(SUCCEEDED(CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
        IID_IShellLinkA, reinterpret_cast<void **>(&link))));
    assert(SUCCEEDED(link->SetPath(module)));
    IPersistFile *file;
    assert(SUCCEEDED(link->QueryInterface(IID_IPersistFile, reinterpret_cast<void **>(&file))));
    assert(SUCCEEDED(file->Save(wide, TRUE)));
    file->Release();
    link->Release();
    CoUninitialize();

    char destination[MAX_PATH];
    memset(destination, 0, sizeof(destination));
    assert(ResolveRuntimeShortcut(destination, path) == 1);
    assert(!_stricmp(destination, module));
    assert(DeleteFileA(path));
    assert(ResolveRuntimeShortcut(destination, path) == 0);
}
int Child(const char *expected)
{
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    assert(startup.lpTitle && !strcmp(startup.lpTitle, expected));
    // The test title is either the actual executable or a nonexistent path.
    // No write to the unallocated extended runtime tail is expected.
    assert(!strcmp(expected, "missing-launch-context.fixture") || FileExists(expected));
    g_InputRuntimeFlags = 0x140;
    g_RuntimeInstanceMutex = reinterpret_cast<HANDLE>(1);
    assert(InspectRuntimeLaunchContext() == 0 && g_InputRuntimeFlags == 0x100);
    g_RuntimeInstanceMutex = NULL;
    assert(InspectRuntimeLaunchContext() == -1 && g_InputRuntimeFlags == 0x100);
    return 0;
}
void Launch(const char *module, char *title)
{
    STARTUPINFOA startup;
    memset(&startup, 0, sizeof(startup));
    startup.cb = sizeof(startup);
    startup.lpTitle = title;
    char command[3 * MAX_PATH];
    sprintf(command, "\"%s\" child \"%s\"", module, title);
    PROCESS_INFORMATION process;
    assert(CreateProcessA(module, command, NULL, NULL, FALSE, 0,
        NULL, NULL, &startup, &process));
    assert(WaitForSingleObject(process.hProcess, 30000) == WAIT_OBJECT_0);
    DWORD result;
    assert(GetExitCodeProcess(process.hProcess, &result) && result == 0);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
}
}

int main(int argc, char **argv)
{
    if (argc == 3 && !strcmp(argv[1], "child")) return Child(argv[2]);
    char module[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, module, MAX_PATH);
    assert(n && n < MAX_PATH);
    Shortcut(module);
    Launch(module, module);
    char missing[] = "missing-launch-context.fixture";
    assert(!FileExists(missing));
    Launch(module, missing);
    return 0;
}
