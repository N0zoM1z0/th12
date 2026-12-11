#include "RuntimeMainLoop.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "MainWindow.hpp"
#include "ErrorLog.hpp"
#include "SharedFile.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
JoystickBindingsView g_JoystickBindings;
ErrorLogBufferView g_RuntimeLog;
ArchiveStateView g_GameArchive;
HANDLE g_SharedFile = INVALID_HANDLE_VALUE;

// Test-only trace and unused archive boundaries. All disk, log, default,
// and configuration operations use the maintained providers.
void __cdecl InputAcquireHook(const char *, ...) {}
unsigned char *__stdcall ReadArchivedFile(ArchiveStateView *, const char *, unsigned char *)
{ assert(false); return 0; }

namespace
{
const char path[] = "th12.cfg";
ReplaySettingsSnapshotView &Snapshot(MainRuntimeView &runtime)
{
    return *reinterpret_cast<ReplaySettingsSnapshotView *>(reinterpret_cast<unsigned char *>(&runtime) + 0x1c8);
}
int &Refresh(MainRuntimeView &runtime)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&runtime) + 0x57c);
}
void ClearLog()
{
    memset(&g_RuntimeLog, 0, sizeof(g_RuntimeLog));
    g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
}
void AssertLocks()
{
    for (int i = 0; i < 12; ++i) assert(!g_MainRuntime.criticalDepth[i]);
}
void WriteInput(const ReplaySettingsSnapshotView &snapshot, bool extra)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    DWORD written;
    assert(WriteFile(file, &snapshot, sizeof(snapshot), &written, 0) && written == sizeof(snapshot));
    if (extra) assert(WriteFile(file, "x", 1, &written, 0) && written == 1);
    assert(CloseHandle(file));
}
void CheckOutput(const ReplaySettingsSnapshotView &expected)
{
    HANDLE file = CreateFileA(path, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE && GetFileSize(file, 0) == sizeof(expected));
    unsigned char bytes[sizeof(expected)];
    DWORD read;
    assert(ReadFile(file, bytes, sizeof(bytes), &read, 0) && read == sizeof(bytes));
    assert(memcmp(bytes, &expected, sizeof(bytes)) == 0);
    assert(CloseHandle(file));
    assert(memcmp(&Snapshot(g_MainRuntime), &expected, sizeof(expected)) == 0);
    AssertLocks();
}
}

int main()
{
    assert(SetCurrentDirectoryA("build/tests/runtime-configuration"));
    DeleteFileA(path); RemoveDirectoryA(path);
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    for (int i = 0; i < 9; ++i) reinterpret_cast<short *>(&g_JoystickBindings)[i] = static_cast<short>(i + 1);
    ReplaySettingsSnapshotView defaults;
    assert(defaults.value00 == 0x120001 && defaults.flags38 == 0x100);
    assert(defaults.thresholdX == 600 && defaults.thresholdY == 600);
    ClearLog(); Refresh(g_MainRuntime) = 99;
    assert(LoadRuntimeConfiguration(&g_MainRuntime) == 0);
    assert(!Refresh(g_MainRuntime) && !g_RuntimeLog.hasError && g_RuntimeLog.buffer.end > g_RuntimeLog.buffer.text);
    CheckOutput(defaults);

    ReplaySettingsSnapshotView valid = defaults;
    for (int i = 0; i < 9; ++i) reinterpret_cast<short *>(&valid.bindings)[i] = static_cast<short>(20 + i);
    valid.value1a = 1; valid.value1b = 2; valid.value1c = 1;
    valid.value1d = 3; valid.value1e = 2; valid.value1f = 2;
    valid.flags38 = 0x7f;
    valid.value28 = 123; valid.value2c = -456;
    WriteInput(valid, false); ClearLog();
    reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime)->windowed = TRUE;
    assert(LoadRuntimeConfiguration(&g_MainRuntime) == 0 && Refresh(g_MainRuntime) == 1);
    assert(memcmp(&g_JoystickBindings, &valid.bindings, sizeof(g_JoystickBindings)) == 0);
    assert(!g_RuntimeLog.hasError && strlen(g_RuntimeLog.buffer.text) > 100);
    CheckOutput(valid);

    // The default provider consumes the most recently accepted bindings.
    ReplaySettingsSnapshotView currentDefaults;
    for (int field = 0; field < 8; ++field)
    {
        ReplaySettingsSnapshotView invalid = valid;
        if (field < 6)
        {
            const unsigned char limits[] = {2,3,2,4,3,3};
            reinterpret_cast<unsigned char *>(&invalid)[0x1a + field] = limits[field];
        }
        else if (field == 6) invalid.value00 = 0;
        else invalid.flags38 = 0;
        WriteInput(invalid, field == 7); ClearLog();
        assert(LoadRuntimeConfiguration(&g_MainRuntime) == 0 && !Refresh(g_MainRuntime));
        assert(!g_RuntimeLog.hasError && strlen(g_RuntimeLog.buffer.text));
        CheckOutput(currentDefaults);
    }

    // The configuration block is global, while option reads and initial
    // refresh reset are from the actual stack receiver.
    MainRuntimeView alternate;
    memset(&alternate, 0, sizeof(alternate));
    Snapshot(alternate).flags38 = 0x20;
    Refresh(alternate) = 17; Refresh(g_MainRuntime) = 29;
    WriteInput(valid, false); ClearLog();
    assert(LoadRuntimeConfiguration(&alternate) == 0);
    assert(!Refresh(alternate) && Refresh(g_MainRuntime) == 1);
    CheckOutput(valid);

    // A directory at the generated filename rejects both file open and write.
    // Avoid the deliberately unchecked native short-file copy in this fixture.
    assert(DeleteFileA(path)); assert(CreateDirectoryA(path, 0));
    ClearLog();
    assert(LoadRuntimeConfiguration(&g_MainRuntime) == -1 && g_RuntimeLog.hasError);
    assert(strstr(g_RuntimeLog.buffer.text, path));
    AssertLocks();
    assert(RemoveDirectoryA(path));
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    return 0;
}
