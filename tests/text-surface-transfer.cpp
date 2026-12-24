#include "TextSurfaceTransfer.hpp"
#include <assert.h>
#include <string.h>

// These helpers take an explicit workspace without the creator unit.
TextSurfaceView::TextSurfaceView() {}
TextSurfaceView::~TextSurfaceView() {}

namespace
{
TextSurfaceView workspace;
unsigned char cpu[96], gpu[144], expected[144];
void *methods[17];
struct SurfaceFixture { void **methods; } fixture;
D3DFORMAT format;
int descCalls, lockCalls, unlockCalls;
DWORD lockFlags;
HRESULT lockResult;
IDirect3DSurface9 *Surface()
{
    return reinterpret_cast<IDirect3DSurface9 *>(&fixture);
}
HRESULT WINAPI Describe(IDirect3DSurface9 *self, D3DSURFACE_DESC *desc)
{
    assert(self == Surface() && !descCalls && !lockCalls);
    ++descCalls;
    memset(desc, 0, sizeof(*desc));
    desc->Format = format;
    desc->Width = 6;
    desc->Height = 6;
    return D3D_OK;
}
HRESULT WINAPI Lock(IDirect3DSurface9 *self, D3DLOCKED_RECT *lock, const RECT *rect, DWORD flags)
{
    assert(self == Surface() && descCalls == 1 && !lockCalls);
    ++lockCalls;
    assert(rect->left == 0 && rect->top == 0 && rect->right == workspace.width &&
        rect->bottom == workspace.height && flags == lockFlags);
    lock->Pitch = 24;
    lock->pBits = gpu;
    return lockResult;
}
HRESULT WINAPI Unlock(IDirect3DSurface9 *self)
{
    assert(self == Surface() && lockCalls == 1 && !unlockCalls);
    ++unlockCalls;
    return D3D_OK;
}
void Reset(D3DFORMAT pixelFormat, DWORD flags)
{
    memset(&workspace, 0, sizeof(workspace));
    memset(cpu, 0x35, sizeof(cpu));
    memset(gpu, 0x42, sizeof(gpu));
    workspace.format = format = pixelFormat;
    workspace.width = 4; workspace.height = 4;
    workspace.pitch = 20;
    workspace.bitmap = reinterpret_cast<HBITMAP>(1);
    workspace.pixels = cpu;
    lockFlags = flags;
    lockResult = D3D_OK;
    descCalls = lockCalls = unlockCalls = 0;
}
void Calls(int expectedUnlocks)
{
    assert(descCalls == 1 && lockCalls == 1 && unlockCalls == expectedUnlocks);
}
void Transfers()
{
    Reset(D3DFMT_A8R8G8B8, D3DLOCK_READONLY);
    for (unsigned int i = 0; i < sizeof(gpu); ++i) gpu[i] = static_cast<unsigned char>(i);
    memcpy(expected, cpu, sizeof(cpu));
    for (int row = 0; row < 4; ++row) memcpy(expected + row * 20, gpu + row * 24, 20);
    assert(ReadTextSurface(&workspace, Surface())); Calls(1);
    assert(!memcmp(cpu, expected, sizeof(cpu)));

    Reset(D3DFMT_A8R8G8B8, 0);
    for (unsigned int i = 0; i < sizeof(cpu); ++i) cpu[i] = static_cast<unsigned char>(i);
    memcpy(expected, gpu, sizeof(gpu));
    for (int row = 0; row < 4; ++row) memcpy(expected + row * 24, cpu + row * 20, 20);
    assert(WriteTextSurface(&workspace, Surface())); Calls(1);
    assert(!memcmp(gpu, expected, sizeof(gpu)));

    Reset(D3DFMT_A8R8G8B8, 0);
    format = D3DFMT_A1R5G5B5;
    memcpy(expected, gpu, sizeof(gpu));
    assert(WriteTextSurface(&workspace, Surface())); Calls(1);
    assert(!memcmp(gpu, expected, sizeof(gpu)));
    Reset(D3DFMT_A8R8G8B8, D3DLOCK_READONLY);
    format = D3DFMT_A1R5G5B5;
    memcpy(expected, cpu, sizeof(cpu));
    assert(ReadTextSurface(&workspace, Surface())); Calls(1);
    assert(!memcmp(cpu, expected, sizeof(cpu)));

    Reset(D3DFMT_A8R8G8B8, 0);
    workspace.bitmap = 0;
    assert(!ReadTextSurface(&workspace, Surface()) && !WriteTextSurface(&workspace, Surface()) &&
        !BlendTextSurface(&workspace, 0, Surface(), 0, 2, 2));
    assert(!descCalls && !lockCalls && !unlockCalls);
    Reset(D3DFMT_A8R8G8B8, 0);
    lockResult = E_FAIL;
    assert(!WriteTextSurface(&workspace, Surface())); Calls(0);
}
void Blend32()
{
    Reset(D3DFMT_A8R8G8B8, 0);
    const unsigned char values[8] = { 200, 0, 128, 128, 0, 0, 0, 0 };
    memcpy(cpu, values, 8);
    const unsigned char second[8] = { 255, 0, 42, 255, 0, 255, 0, 64 };
    memcpy(cpu + 20, second, 8);
    memcpy(expected, gpu, sizeof(gpu));
    // Independently calculated signed, rounded-down /256 channel blends.
    unsigned char row0[8] = {133,33,97,66,66,66,66,66};
    unsigned char row1[8] = {254,0,42,66,49,113,49,66};
    memcpy(expected + 28, row0, 8);
    memcpy(expected + 52, row1, 8);
    assert(BlendTextSurface(&workspace, 1, Surface(), 1, 2, 2)); Calls(1);
    assert(!memcmp(expected, gpu, sizeof(gpu)));
}
void Blend16()
{
    Reset(D3DFMT_A1R5G5B5, 0);
    unsigned short pixels[2] = {0x8123, 0x7fff};
    memcpy(cpu, pixels, 4);
    pixels[0] = 0x8000; pixels[1] = 0xffff;
    memcpy(cpu + 20, pixels, 4);
    memcpy(expected, gpu, sizeof(gpu));
    *reinterpret_cast<unsigned short *>(expected + 26) = 0x8123;
    *reinterpret_cast<unsigned short *>(expected + 50) = 0x8000;
    *reinterpret_cast<unsigned short *>(expected + 52) = 0xffff;
    assert(BlendTextSurface(&workspace, 1, Surface(), 1, 2, 2)); Calls(1);
    assert(!memcmp(expected, gpu, sizeof(gpu)));

    Reset(D3DFMT_A4R4G4B4, 0);
    cpu[0] = 0xa8; cpu[1] = 0x8c;
    cpu[2] = 0xff; cpu[3] = 0x0f;
    gpu[26] = 0x42; gpu[27] = 0x35;
    gpu[28] = 0x42; gpu[29] = 0x15;
    memcpy(expected, gpu, sizeof(gpu));
    expected[26] = 0x74; expected[27] = 0xf8;
    // Even alpha zero clears the old low blue nibble and expands old alpha.
    expected[28] = 0x40; expected[29] = 0x45;
    assert(BlendTextSurface(&workspace, 1, Surface(), 1, 2, 1)); Calls(1);
    assert(!memcmp(expected, gpu, sizeof(gpu)));
}
void BlendExitPaths()
{
    Reset(D3DFMT_A8R8G8B8, 0);
    lockResult = E_FAIL;
    assert(!BlendTextSurface(&workspace, 1, Surface(), 1, 2, 2)); Calls(0);
    Reset(D3DFMT_X8R8G8B8, 0);
    assert(!BlendTextSurface(&workspace, 1, Surface(), 1, 2, 2)); Calls(0);
    Reset(D3DFMT_A8R8G8B8, 0);
    format = D3DFMT_A4R4G4B4;
    memcpy(expected, gpu, sizeof(gpu));
    assert(BlendTextSurface(&workspace, 1, Surface(), 1, 2, 2)); Calls(1);
    assert(!memcmp(expected, gpu, sizeof(gpu)));
    Reset(D3DFMT_A8R8G8B8, 0);
    memcpy(expected, gpu, sizeof(gpu));
    assert(BlendTextSurface(&workspace, 1, Surface(), 1, 0, 2)); Calls(1);
    assert(!memcmp(expected, gpu, sizeof(gpu)));
}
}
int main()
{
    fixture.methods = methods;
    methods[12] = reinterpret_cast<void *>(Describe);
    methods[13] = reinterpret_cast<void *>(Lock);
    methods[14] = reinterpret_cast<void *>(Unlock);
    Transfers(); Blend32(); Blend16(); BlendExitPaths();
    return 0;
}
