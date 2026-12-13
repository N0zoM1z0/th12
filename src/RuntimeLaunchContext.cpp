#include "RuntimeLaunchContext.hpp"
#include "InputBackend.hpp"
#include "FileSystem.hpp"
#include <shlobj.h>
#include <string.h>

extern HANDLE g_RuntimeInstanceMutex;

namespace
{
struct LaunchDeviceSettings
{
    unsigned char unknown000[0xb30];
    unsigned char forceRefreshOverride;
};
}

int __stdcall ResolveRuntimeShortcut(char *destination, const char *path)
{
    if (!destination) return 0;
    int result = 0;
    CoInitialize(NULL);
    IShellLinkA *link;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
        IID_IShellLinkA, reinterpret_cast<void **>(&link))))
    {
        IPersistFile *file;
        if (SUCCEEDED(link->QueryInterface(IID_IPersistFile, reinterpret_cast<void **>(&file))))
        {
            WCHAR *widePath = new WCHAR[MAX_PATH];
            MultiByteToWideChar(CP_ACP, 0, path, -1, widePath, MAX_PATH);
            if (SUCCEEDED(file->Load(widePath, STGM_READ)))
            {
                WIN32_FIND_DATAA data;
                if (SUCCEEDED(link->GetPath(destination, MAX_PATH, &data, 0)))
                    result = 1;
            }
            delete[] widePath;
            file->Release();
        }
        link->Release();
    }
    CoUninitialize();
    return result;
}

extern const char g_RuntimeShortcutExtension[] = ".lnk";

int __cdecl InspectRuntimeLaunchContext()
{
    STARTUPINFOA startup;
    startup.cb = sizeof(startup);
    memset(&startup.lpReserved, 0, sizeof(startup) - sizeof(startup.cb));
    char title[MAX_PATH + 1], module[MAX_PATH + 1];
    GetModuleFileNameA(NULL, module, sizeof(module));
    GetConsoleTitleA(title, sizeof(title));
    GetStartupInfoA(&startup);
    if (startup.lpTitle)
    {
        char *extension = strrchr(startup.lpTitle, '.');
        if (FileExists(startup.lpTitle) && extension)
        {
            if (!_stricmp(extension, g_RuntimeShortcutExtension))
            {
                // Native retries the original startup link, not a newly
                // resolved filename, until the resulting suffix differs.
                do
                {
                    ResolveRuntimeShortcut(title, startup.lpTitle);
                    extension = strrchr(title, '.');
                } while (!_stricmp(extension, g_RuntimeShortcutExtension));
            }
            else strcpy(title, startup.lpTitle);
            if (strcmp(module, title))
                reinterpret_cast<LaunchDeviceSettings *>(&g_MainRuntime)->forceRefreshOverride = 1;
        }
        g_InputRuntimeFlags &= ~0x40u;
    }
    else g_InputRuntimeFlags |= 0x40u;
    return g_RuntimeInstanceMutex ? 0 : -1;
}
