#include "AnimationDocumentMap.hpp"
#include "Archive.hpp"
#include "SharedFile.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
unsigned int g_InputRuntimeFlags;
CRITICAL_SECTION g_FileCriticalSection;
unsigned char g_FileCriticalDepth;
ArchiveStateView g_GameArchive;
HANDLE g_SharedFile = INVALID_HANDLE_VALUE;
extern const char g_AnimationPathFormat[] = "%s";

// The test uses only the actual disk branch. No archive data is required.
void __cdecl InputAcquireHook(const char *, ...) {}
unsigned char *__stdcall ReadArchivedFile(ArchiveStateView *, const char *, unsigned char *)
{
    assert(false);
    return 0;
}

namespace
{
const char path[] = "companion_fixture.anm";
const char mapPath[] = "companion_fixture.map";
const unsigned int offsets[] = {0, 4, 16, 0x1234, 0xfffffffc, 0xabcdef01};
struct GuardedDocument { unsigned int before; AnimationDocumentView file; unsigned int after; };
void CreateMap()
{
    HANDLE handle = CreateFileA(mapPath, GENERIC_WRITE, 0, 0,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    assert(handle != INVALID_HANDLE_VALUE);
    DWORD written;
    assert(WriteFile(handle, offsets, sizeof(offsets), &written, 0) &&
        written == sizeof(offsets));
    assert(CloseHandle(handle));
}
void Check(int scripts, int sprites, bool present)
{
    GuardedDocument document, expected;
    memset(&document, 0xa5, sizeof(document));
    document.file.scriptCount = scripts;
    document.file.spriteCount = sprites;
    memcpy(&expected, &document, sizeof(document));
    LoadAnimationDocumentMap(&document.file, path);
    assert((document.file.extraStorage != 0) == present);
    expected.file.extraStorage = document.file.extraStorage;
    assert(!memcmp(&document, &expected, sizeof(document)));
    if (present)
    {
        unsigned int *map = static_cast<unsigned int *>(document.file.extraStorage);
        unsigned int base = reinterpret_cast<unsigned int>(map);
        for (int i = 0; i < sizeof(offsets) / sizeof(offsets[0]); ++i)
            assert(map[i] == (i < scripts + sprites ? offsets[i] + base : offsets[i]));
        free(map);
    }
    assert(!g_FileCriticalDepth && !g_MainRuntime.criticalDepth[2]);
}
}

int main()
{
    assert(SetCurrentDirectoryA("build/tests/animation-document-map"));
    DeleteFileA(mapPath);
    InitializeCriticalSection(&g_FileCriticalSection);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[2]);
    for (int locking = 0; locking < 2; ++locking)
    {
        g_InputRuntimeFlags = g_MainRuntime.flags = locking ? 0x8000 : 0;
        Check(2, 3, false);
        CreateMap();
        Check(2, 3, true);
        Check(0, 0, true);
        Check(-1, 0, true);
        Check(6, 0, true);
        assert(DeleteFileA(mapPath));
        Check(0, 0, false);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[2]);
    DeleteCriticalSection(&g_FileCriticalSection);
    return 0;
}
