#include "RuntimeSnapshot.hpp"
#include "SharedFile.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
ErrorLogBufferView g_RuntimeLog;
HANDLE g_SharedFile = INVALID_HANDLE_VALUE;
void __cdecl InputAcquireHook(const char *, ...) {} // test-only logging observation

namespace
{
// Independent physical fixture, with the original writer's known offsets.
struct SnapshotFixture
{
    unsigned char prefix[0x6d0];
    uintptr_t thread;
    BITMAPFILEHEADER header;
    BITMAPINFO *info;
    unsigned char *pixels;
    char filename[260];
};
typedef char FixtureLayout[(offsetof(SnapshotFixture, header) == 0x6d4 &&
    offsetof(SnapshotFixture, info) == 0x6e4 && offsetof(SnapshotFixture, pixels) == 0x6e8 &&
    offsetof(SnapshotFixture, filename) == 0x6ec)?1:-1];
const unsigned int pixelBytes = 640 * 480 * 3;
unsigned char ExpectedByte(unsigned int index)
{ return static_cast<unsigned char>((index * 17 + index / 1920) & 255); }
void Populate(SnapshotFixture &fixture, const char *filename)
{
    fixture.thread = 1; // logical busy cell, not a real thread handle
    strcpy(fixture.filename, filename);
    memset(&fixture.header, 0, sizeof(fixture.header));
    fixture.header.bfType = 0x4d42;
    fixture.header.bfSize = 54 + pixelBytes;
    fixture.header.bfOffBits = 54;
    fixture.info = static_cast<BITMAPINFO *>(calloc(1, sizeof(BITMAPINFO)));
    fixture.pixels = static_cast<unsigned char *>(malloc(pixelBytes));
    assert(fixture.info && fixture.pixels);
    fixture.info->bmiHeader.biSize = 40;
    fixture.info->bmiHeader.biWidth = 640;
    fixture.info->bmiHeader.biHeight = 480;
    fixture.info->bmiHeader.biPlanes = 1;
    fixture.info->bmiHeader.biBitCount = 24;
    for (unsigned int i = 0; i < pixelBytes; ++i) fixture.pixels[i] = ExpectedByte(i);
}
void CheckReleased(SnapshotFixture &fixture)
{
    assert(!fixture.thread && !fixture.info && !fixture.pixels);
    for (int i = 0; i < 12; ++i) assert(g_MainRuntime.criticalDepth[i] == 0);
}
}

int main()
{
    assert(SetCurrentDirectoryA("build/tests/runtime-snapshot-writer"));
    const char path[] = "fixture.bmp";
    DeleteFileA(path);
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    SnapshotFixture &fixture = *reinterpret_cast<SnapshotFixture *>(&g_MainRuntime);
    Populate(fixture, path);
    WriteRuntimeSnapshot(0);
    CheckReleased(fixture);
    HANDLE file = CreateFileA(path, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE && GetFileSize(file, 0) == 54 + pixelBytes);
    BITMAPFILEHEADER header;
    BITMAPINFOHEADER info;
    DWORD read;
    assert(ReadFile(file, &header, sizeof(header), &read, 0) && read == sizeof(header));
    assert(header.bfType == 0x4d42 && header.bfOffBits == 54 && header.bfSize == 54 + pixelBytes);
    assert(!header.bfReserved1 && !header.bfReserved2);
    assert(ReadFile(file, &info, sizeof(info), &read, 0) && read == sizeof(info));
    assert(info.biSize == 40 && info.biWidth == 640 && info.biHeight == 480);
    assert(info.biPlanes == 1 && info.biBitCount == 24 && info.biCompression == BI_RGB);
    unsigned char row[1920];
    for (unsigned int y = 0; y < 480; ++y)
    {
        assert(ReadFile(file, row, sizeof(row), &read, 0) && read == sizeof(row));
        for (unsigned int x = 0; x < sizeof(row); ++x) assert(row[x] == ExpectedByte(y * sizeof(row) + x));
    }
    assert(CloseHandle(file));
    assert(DeleteFileA(path));
    // Native close retains the old closed value; fixture resets before retry.
    assert(g_SharedFile != INVALID_HANDLE_VALUE);
    g_SharedFile = INVALID_HANDLE_VALUE;
    // A path with a guaranteed missing parent (fixture.bmp was just removed).
    Populate(fixture, "fixture.bmp/impossible.bmp");
    WriteRuntimeSnapshot(0);
    CheckReleased(fixture);
    assert(g_SharedFile == INVALID_HANDLE_VALUE);
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    return 0;
}
