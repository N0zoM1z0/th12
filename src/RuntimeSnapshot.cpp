#include "RuntimeSnapshot.hpp"
#include "DeviceInitialization.hpp"
#include "SharedFile.hpp"
#include "ErrorLog.hpp"
#include <process.h>
#include <stdlib.h>
#include <string.h>

void __cdecl TraceRuntimeScene(const char *, ...);

namespace
{
struct RuntimeSnapshotFields
{
    unsigned char unknown000[0x6d0];
    uintptr_t thread;
    BITMAPFILEHEADER header;
    BITMAPINFO *info;
    unsigned char *pixels;
    char filename[260];
};
typedef char SnapshotLayout[(offsetof(RuntimeSnapshotFields,thread)==0x6d0 &&
    offsetof(RuntimeSnapshotFields,header)==0x6d4 && offsetof(RuntimeSnapshotFields,info)==0x6e4 &&
    offsetof(RuntimeSnapshotFields,pixels)==0x6e8 && offsetof(RuntimeSnapshotFields,filename)==0x6ec)?1:-1];
__forceinline RuntimeSnapshotFields &Snapshot()
{ return *reinterpret_cast<RuntimeSnapshotFields *>(&g_MainRuntime); }
}

void __cdecl WriteRuntimeSnapshot(void *)
{
    RuntimeSnapshotFields &snapshot = Snapshot();
    OpenSharedFileForWrite(snapshot.filename);
    if (g_SharedFile != INVALID_HANDLE_VALUE)
    {
        DWORD written;
        WriteFile(g_SharedFile, &snapshot.header, sizeof(snapshot.header), &written, 0);
        if (written != sizeof(snapshot.header))
        {
            CloseHandle(g_SharedFile);
            UnlockSharedFile();
        }
    }
    WriteSharedFile(snapshot.info, sizeof(BITMAPINFOHEADER));
    WriteSharedFile(snapshot.pixels, 640 * 480 * 3);
    CloseSharedFile();
    if (snapshot.info)
    {
        free(snapshot.info);
        snapshot.info = 0;
    }
    if (snapshot.pixels)
    {
        free(snapshot.pixels);
        snapshot.pixels = 0;
    }
    snapshot.thread = 0;
}

int __stdcall CaptureRuntimeSnapshot(const char *filename)
{
    RuntimeSnapshotFields &snapshot = Snapshot();
    while (snapshot.thread) Sleep(10);
    TraceRuntimeScene("SnapShot! %s\n", filename);
    IDirect3DSurface9 *surface = 0;
    DeviceRuntime().device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surface);
    memset(&snapshot.header, 0, sizeof(snapshot.header));
    snapshot.header.bfType = 0x4d42;
    snapshot.header.bfSize = 54;
    snapshot.header.bfOffBits = 54;
    strcpy(snapshot.filename, filename);
    switch (DeviceRuntime().presentation.BackBufferFormat)
    {
    case D3DFMT_R5G6B5:
        AppendLog(&g_RuntimeLog.buffer, "16bit \202\315\216\346\202\350\215\236\202\337\202\310\202\242\r\n");
        break;
    case D3DFMT_X8R8G8B8:
        snapshot.info = static_cast<BITMAPINFO *>(malloc(sizeof(BITMAPINFO)));
        if (snapshot.info)
        {
            memset(snapshot.info, 0, sizeof(BITMAPINFO));
            snapshot.pixels = static_cast<unsigned char *>(malloc(640 * 480 * 3));
            if (snapshot.pixels)
            {
                snapshot.header.bfSize += 640 * 480 * 3;
                snapshot.info->bmiHeader.biBitCount = 24;
                snapshot.info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                snapshot.info->bmiHeader.biWidth = 640;
                snapshot.info->bmiHeader.biHeight = 480;
                snapshot.info->bmiHeader.biPlanes = 1;
                snapshot.info->bmiHeader.biCompression = BI_RGB;
                D3DLOCKED_RECT locked;
                surface->LockRect(&locked, 0, 0);
                int rowOffset = 0;
                for (int y = 479; y >= 0; --y)
                {
                    const unsigned char *source = static_cast<const unsigned char *>(locked.pBits) + locked.Pitch * y;
                    unsigned char *destination = snapshot.pixels + rowOffset;
                    for (int x = 0; x < 640; ++x, source += 4, destination += 3)
                    {
                        *reinterpret_cast<unsigned short *>(destination) = *reinterpret_cast<const unsigned short *>(source);
                        destination[2] = source[2];
                    }
                    rowOffset += 640 * 3;
                }
                surface->UnlockRect();
                snapshot.thread = _beginthread(WriteRuntimeSnapshot, 0, 0);
                break;
            }
        }
        AppendLog(&g_RuntimeLog.buffer, "snapShotScreen : \212m\225\333\202\265\202\255\202\350\r\n");
        break;
    default:
        AppendLog(&g_RuntimeLog.buffer, "error ? .\\src\\game\\mother.cpp\r\n");
        return 1;
    }
    if (surface) surface->Release();
    return 0;
}
