#include "TextSurfaceRendering.hpp"
#include "SpriteText.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};
// Synthetic resource inputs; these do not define canonical font/table data.
const TextPixelFormat g_TextPixelFormats[] = {
    {D3DFMT_A4R4G4B4, 16, 0xf000, 0x0f00, 0x00f0, 0x000f},
    {D3DFMT_A8R8G8B8, 32, 0xff000000, 0xff0000, 0xff00, 0xff},
    {-1, 0, 0, 0, 0, 0}
};
const char g_FontFaceGothic[] = "Arial", g_FontFaceMincho[] = "Times New Roman";
HFONT g_LargeGothicFont, g_LargeMinchoFont, g_SmallGothicFont, g_SmallMinchoFont;

namespace
{
RECT uploadedSource, uploadedDestination;
int uploads;
SceneAnimationVmView *observedVm;
int formatterUploads;
HRESULT uploadResult;
}

// SDK boundary only: observe arguments, then execute the same DLL/API imported
// by the target. Real Wine D3D9 surfaces/GDI replace no owned source provider.
extern "C" HRESULT WINAPI D3DXLoadSurfaceFromMemory(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRect,
    const void *sourceMemory, D3DFORMAT sourceFormat, UINT sourcePitch,
    const PALETTEENTRY *sourcePalette, const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey)
{
    static HMODULE module = LoadLibraryA("d3dx9_40.dll"); assert(module);
    typedef HRESULT (WINAPI *Function)(IDirect3DSurface9 *, const PALETTEENTRY *, const RECT *,
        const void *, D3DFORMAT, UINT, const PALETTEENTRY *, const RECT *, DWORD, D3DCOLOR);
    static Function function = reinterpret_cast<Function>(GetProcAddress(module, "D3DXLoadSurfaceFromMemory"));
    assert(function && destination && !destinationPalette && !sourcePalette && filter == 4 && colorKey == 0);
    assert(sourceMemory == g_TextSurface.pixels && sourceFormat == g_TextSurface.format &&
        sourcePitch == static_cast<UINT>(g_TextSurface.pitch));
    if (observedVm)
    {
        assert(!(observedVm->flags.value & 1)); // Native visibility update follows the whole draw.
        ++formatterUploads;
    }
    uploadedSource = *sourceRect; uploadedDestination = *destinationRect; ++uploads;
    uploadResult = function(destination, destinationPalette, destinationRect, sourceMemory,
        sourceFormat, sourcePitch, sourcePalette, sourceRect, filter, colorKey);
    return uploadResult;
}

namespace
{
void FillTextureInput(IDirect3DTexture9 *texture)
{
    D3DLOCKED_RECT locked; assert(SUCCEEDED(texture->LockRect(0, &locked, NULL, 0)));
    for (int row = 0; row < 64; ++row)
    {
        unsigned int *pixels = reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(locked.pBits) + row * locked.Pitch);
        for (int column = 0; column < 1024; ++column) pixels[column] = 0x11223344;
    }
    assert(SUCCEEDED(texture->UnlockRect(0)));
}
void CopyTextureOutput(IDirect3DTexture9 *texture, unsigned int *output)
{
    D3DLOCKED_RECT locked; assert(SUCCEEDED(texture->LockRect(0, &locked, NULL, D3DLOCK_READONLY)));
    for (int row = 0; row < 64; ++row)
        memcpy(output + row * 1024, static_cast<unsigned char *>(locked.pBits) + row * locked.Pitch, 1024 * 4);
    assert(SUCCEEDED(texture->UnlockRect(0)));
}
void RightAlignedFormatter(IDirect3DTexture9 *texture)
{
    unsigned char *workspace = static_cast<unsigned char *>(malloc(g_TextSurface.imageBytes));
    unsigned int *image = static_cast<unsigned int *>(malloc(1024 * 64 * 4));
    unsigned int *reference = static_cast<unsigned int *>(malloc(1024 * 64 * 4));
    assert(workspace && image && reference);
    AnimationDocumentTextureView textureView; memset(&textureView, 0, sizeof(textureView)); textureView.texture = texture;
    AnimationSpriteView sprite; memset(&sprite, 0, sizeof(sprite)); sprite.texture = &textureView;
    sprite.left = 10.75f; sprite.top = 5.25f; sprite.right = 106.125f; sprite.bottom = 25.875f;
    sprite.width = 96.75f; // Width is read independently of the rounded destination edges.
    for (int scenario = 0; scenario < 7; ++scenario)
    {
        SceneAnimationVmView vm;
        vm.sprite = &sprite; vm.flags.value = 0x40;
        vm.flags2 = scenario == 2 ? 0x108 : 0x100;
        unsigned char size = scenario == 0 ? 0 : scenario == 1 ? 9 : scenario == 3 ? 4 : 17;
        vm.unknown498[4] = size;
        SceneAnimationVmView expected; memcpy(&expected, &vm, sizeof(vm)); expected.flags.value |= 1;
        FillTextureInput(texture);
        int before = uploads;
        observedVm = &vm;
        int font = scenario == 2 ? 3 : scenario == 1 ? 2 : 0;
        unsigned int spacing = scenario == 1 ? 10 : 0;
        const char *text; int expectedX;
        if (scenario == 0)
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "%s:%d", "AB", 7); text = "AB:7"; expectedX = 64; }
        else if (scenario == 1)
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "X%02d", 7); text = "X07"; expectedX = 84; }
        else if (scenario == 2)
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "%s", "HI"); text = "HI"; expectedX = 80; }
        else if (scenario == 3)
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "OK"); text = "OK"; expectedX = 93; }
        else if (scenario == 4)
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "%s/%03d/%.1f", "A", 7, 2.5); text = "A/007/2.5"; expectedX = 24; }
        else if (scenario == 5)
        {
            int countSetting = _set_printf_count_output(1);
            vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, "ABCD%n",
                reinterpret_cast<int *>(vm.unknown498 + 4));
            _set_printf_count_output(countSetting);
            expected.unknown498[4] = 4;
            text = "ABCD"; expectedX = 64; // Height17 was captured before the real vsprintf writes4.
        }
        else
        { vm.FormatRightAlignedText(RGB(255,255,255), 0, font, spacing, ""); text = ""; expectedX = 96; }
        observedVm = NULL;
        assert(!memcmp(&expected, &vm, sizeof(vm)));
        assert(uploads == before + (scenario == 3 ? 0 : 1));
        if (scenario != 3) assert(SUCCEEDED(uploadResult));
        memcpy(workspace, g_TextSurface.pixels, g_TextSurface.imageBytes);
        CopyTextureOutput(texture, image);
        FillTextureInput(texture);
        RenderSpriteText(size ? size : 17, texture, &sprite, expectedX,
            RGB(255,255,255), 0, scenario == 2 ? 1 : 0, spacing, text, font);
        assert(!memcmp(workspace, g_TextSurface.pixels, g_TextSurface.imageBytes));
        if (scenario != 3) assert(SUCCEEDED(uploadResult));
        CopyTextureOutput(texture, reference);
        assert(!memcmp(image, reference, 1024 * 64 * 4));
        printf("formatter scenario %d passed\n", scenario); fflush(stdout);
    }
    assert(formatterUploads == 6);
    free(workspace); free(image); free(reference);
}
}

int main()
{
    // Native heights1..8 return before touching sprite/texture/text inputs.
    RenderSpriteText(1, NULL, NULL, 0, 0, 0, 0, 0, NULL, 0);
    RenderSpriteText(8, NULL, NULL, 0, 0, 0, 1, 0, NULL, 0);
    assert(!uploads);
    HMODULE module = LoadLibraryA("d3d9.dll"); assert(module);
    typedef IDirect3D9 *(WINAPI *CreateD3D)(UINT);
    CreateD3D create = reinterpret_cast<CreateD3D>(GetProcAddress(module, "Direct3DCreate9")); assert(create);
    IDirect3D9 *d3d = create(D3D_SDK_VERSION); assert(d3d);
    HWND window = CreateWindowExA(0, "STATIC", "TH12 text source test", WS_OVERLAPPEDWINDOW,
        0, 0, 64, 64, NULL, NULL, GetModuleHandleA(NULL), NULL); assert(window);
    D3DPRESENT_PARAMETERS presentation; memset(&presentation, 0, sizeof(presentation));
    presentation.Windowed = TRUE; presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
    presentation.hDeviceWindow = window; presentation.BackBufferWidth = presentation.BackBufferHeight = 64;
    IDirect3DDevice9 *device = NULL;
    HRESULT result = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, window,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &presentation, &device);
    if (FAILED(result)) result = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_REF, window,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &presentation, &device);
    printf("device result %08lx\n", result); fflush(stdout); assert(SUCCEEDED(result) && device);
    IDirect3DTexture9 *texture = NULL;
    result = device->CreateTexture(1024, 64, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &texture, NULL);
    assert(SUCCEEDED(result) && texture);
    InitializeTextResources();
    assert(g_TextSurface.dc && g_TextSurface.pixels && g_TextSurface.width == 1024 && g_TextSurface.height == 64);
    assert(g_LargeGothicFont && g_LargeMinchoFont && g_SmallGothicFont && g_SmallMinchoFont);
    for (int scenario = 0; scenario < 10; ++scenario)
    {
        D3DLOCKED_RECT locked;
        assert(SUCCEEDED(texture->LockRect(0, &locked, NULL, 0)));
        for (int row = 0; row < 64; ++row)
        {
            unsigned int *pixels = reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(locked.pBits) + row * locked.Pitch);
            for (int column = 0; column < 1024; ++column) pixels[column] = 0x11223344;
        }
        assert(SUCCEEDED(texture->UnlockRect(0)));
        HGDIOBJ previous = GetCurrentObject(g_TextSurface.dc, OBJ_FONT);
        // A byte snapshot: the workspace type releases its handles on destruction.
        unsigned char snapshot[sizeof(TextSurfaceView)];
        memcpy(snapshot, &g_TextSurface, sizeof(snapshot));
        RECT destination = {10, 5, 106, 25};
        if (scenario == 6) { destination.left = destination.top = 0; destination.right = 600; destination.bottom = 18; }
        int height = scenario == 0 ? 12 : scenario == 6 ? 20 : 17;
        if (scenario >= 7)
        {
            if (scenario == 8)
            { destination.left = destination.top = 0; destination.right = 96; destination.bottom = 20; }
            AnimationSpriteView sprite; memset(&sprite, 0, sizeof(sprite));
            sprite.left = scenario == 8 ? -0.875f : destination.left + 0.875f;
            sprite.top = scenario == 8 ? -0.25f : destination.top + 0.25f;
            sprite.right = destination.right + 0.125f; sprite.bottom = destination.bottom + 0.75f;
            int requestedHeight = scenario == 7 ? 0 : scenario == 8 ? -9 : 9;
            RenderSpriteText(requestedHeight, texture, &sprite, 4, RGB(255, 255, 255),
                RGB(32, 32, 32), scenario == 8 ? -7 : 0, scenario == 7 ? 10 : 0, "ABCD",
                scenario == 8 ? 1 : 2);
        }
        else if (scenario == 4 || scenario == 5)
            RenderSolidTextSurface(scenario == 4 ? 0 : 3, &destination, 2, height,
                scenario == 4 ? RGB(255, 255, 255) : RGB(210, 40, 100), "TH12", texture);
        else
            RenderOutlinedTextSurface(4,
                scenario == 3 ? "" : "ABCD", scenario == 3 ? -1 : scenario % 3, &destination, height, RGB(255, 255, 255), RGB(32, 32, 32), texture,
                scenario == 1 || scenario == 2 || scenario == 3 ? 10 : 0);
        printf("scenario %d upload %08lx format %d\n", scenario, uploadResult, g_TextSurface.format);
        fflush(stdout);
        assert(uploads == scenario + 1 && SUCCEEDED(uploadResult));
        assert(!memcmp(snapshot, &g_TextSurface, sizeof(snapshot)) && GetCurrentObject(g_TextSurface.dc, OBJ_FONT) == previous);
        assert(GetBkMode(g_TextSurface.dc) == TRANSPARENT);
        assert(!memcmp(&uploadedDestination, &destination, sizeof(destination)));
        assert(uploadedSource.left == 0 && uploadedSource.top == 0 &&
            uploadedSource.right == (scenario == 6 ? 1024 : 214) &&
            uploadedSource.bottom == (scenario == 6 ? 42 : 36));
        assert(SUCCEEDED(texture->LockRect(0, &locked, NULL, D3DLOCK_READONLY)));
        int changed = 0, colored = 0;
        for (int row = 0; row < 64; ++row)
        {
            unsigned int *pixels = reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(locked.pBits) + row * locked.Pitch);
            for (int column = 0; column < 1024; ++column)
            {
                if (column < destination.left || column >= destination.right || row < destination.top || row >= destination.bottom)
                    assert(pixels[column] == 0x11223344);
                else
                {
                    changed += pixels[column] != 0x11223344;
                    colored += (pixels[column] & 0xffffff) != 0;
                }
            }
        }
        assert(changed && (scenario == 3 ? !colored : colored));
        assert(SUCCEEDED(texture->UnlockRect(0)));
    }
    RightAlignedFormatter(texture);
    DeleteObject(g_LargeGothicFont); DeleteObject(g_LargeMinchoFont);
    DeleteObject(g_SmallGothicFont); DeleteObject(g_SmallMinchoFont);
    assert(ReleaseTextSurface());
    texture->Release(); device->Release(); d3d->Release(); DestroyWindow(window);
    return 0;
}
