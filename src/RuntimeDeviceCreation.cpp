#include "RuntimeDeviceCreation.hpp"
#include "DeviceInitialization.hpp"
#include "RuntimeDeviceState.hpp"
#include "Camera.hpp"
#include "ErrorLog.hpp"
#include "DirectInputSetup.hpp"
#include <string.h>

namespace
{
// Independent physical projection of the device initialization fields. The
// established runtime owner is unchanged; unused storage is not interpreted.
struct DeviceCreationFields
{
    unsigned char unknown000[4];
    IDirect3D9 *d3d;
    IDirect3DDevice9 *device;
    unsigned char unknown00c[0x5c - 0xc];
    D3DMATRIX view, projection;
    D3DVIEWPORT9 viewport;
    D3DPRESENT_PARAMETERS presentation;
    unsigned char unknown12c[0x19c - 0x12c];
    D3DDISPLAYMODE display;
    unsigned char unknown1ac[0x1e2 - 0x1ac];
    unsigned char colorDepth, unknown1e3[2], windowed, unknown1e6[5], syncMode;
    unsigned char unknown1ec[0x200 - 0x1ec];
    unsigned int settings;
    unsigned char unknown204[0x57c - 0x204];
    int refreshOverride, refreshAttempt, frameState;
    unsigned char unknown588[8];
    unsigned int flags;
    unsigned char unknown594[8];
    D3DCAPS9 caps;
};
typedef char DeviceCreationLayout[(offsetof(DeviceCreationFields,d3d)==4 &&
    offsetof(DeviceCreationFields,view)==0x5c && offsetof(DeviceCreationFields,projection)==0x9c &&
    offsetof(DeviceCreationFields,presentation)==0xf4 && offsetof(DeviceCreationFields,display)==0x19c &&
    offsetof(DeviceCreationFields,colorDepth)==0x1e2 && offsetof(DeviceCreationFields,windowed)==0x1e5 &&
    offsetof(DeviceCreationFields,syncMode)==0x1eb && offsetof(DeviceCreationFields,settings)==0x200 &&
    offsetof(DeviceCreationFields,refreshOverride)==0x57c && offsetof(DeviceCreationFields,flags)==0x590 &&
    offsetof(DeviceCreationFields,caps)==0x59c && offsetof(DeviceCreationFields,caps)+offsetof(D3DCAPS9,TextureOpCaps)==0x62c &&
    offsetof(DeviceCreationFields,caps)+offsetof(D3DCAPS9,MaxTextureWidth)==0x5f4)?1:-1];
struct DeviceCreationTail
{
    unsigned char unknown000[0xb0c];
    unsigned int frameCounter;
    unsigned char unknownb10[0xb30 - 0xb10];
    unsigned char forceRefreshOverride;
    unsigned char unknownb31[0xf];
    unsigned int options;
};
typedef char DeviceCreationTailLayout[(offsetof(DeviceCreationTail,frameCounter)==0xb0c &&
    offsetof(DeviceCreationTail,forceRefreshOverride)==0xb30 && offsetof(DeviceCreationTail,options)==0xb40)?1:-1];
}

int __cdecl CreateRuntimeDevice()
{
    DeviceCreationFields &runtime = *reinterpret_cast<DeviceCreationFields *>(&g_MainRuntime);
    DeviceCreationTail &tail = *reinterpret_cast<DeviceCreationTail *>(&g_MainRuntime);
    bool hardware = true;
    D3DPRESENT_PARAMETERS parameters;
    memset(&parameters, 0, sizeof(parameters));
    D3DDISPLAYMODE mode;
    runtime.d3d->GetAdapterDisplayMode(0, &mode);
    runtime.display = mode;
    if (runtime.windowed && mode.RefreshRate != 60)
    {
        AppendLog(&g_RuntimeLog.buffer, "\203\212\203t\203\214\203b\203V\203\205\203\214\201[\203g\202\25260Hz\202\305\202\315\202\240\202\350\202\334\202\271\202\361\r\n");
        tail.options &= ~0x10u;
    }
    if (runtime.windowed)
    {
        parameters.BackBufferFormat = mode.Format;
        parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
        parameters.Windowed = TRUE;
        if ((tail.options & 0x10) || runtime.syncMode == 3 || mode.RefreshRate != 60)
            parameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        else parameters.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    }
    else
    {
        if (runtime.settings & 1)
        {
            parameters.BackBufferFormat = D3DFMT_R5G6B5;
            runtime.colorDepth = 1;
        }
        else if (runtime.colorDepth == 0xff)
        {
            parameters.BackBufferFormat = D3DFMT_X8R8G8B8;
            runtime.colorDepth = 0;
            AppendLog(&g_RuntimeLog.buffer, "\217\211\211\361\213N\223\256\201A\211\346\226\312\202\360 32Bits \202\305\217\211\212\372\211\273\202\265\202\334\202\265\202\275\r\n");
        }
        else parameters.BackBufferFormat = runtime.colorDepth ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
        if (tail.forceRefreshOverride) runtime.refreshOverride = 1;
        if (!runtime.refreshOverride)
        {
            parameters.FullScreen_RefreshRateInHz = 60;
            parameters.PresentationInterval = (tail.options & 0x10) || runtime.syncMode == 3 ?
                D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
            AppendLog(&g_RuntimeLog.buffer, "\203\212\203t\203\214\203b\203V\203\205\203\214\201[\203g\202\36060Hz\202\311\225\317\215X\202\360\216\216\202\335\202\334\202\267\r\n");
            parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
        }
        else
        {
            parameters.FullScreen_RefreshRateInHz = 0;
            parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
            parameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            AppendLog(&g_RuntimeLog.buffer, "VSync\224\361\223\257\212\372\211\302\224\\\202\251\202\307\202\244\202\251\202\360\216\216\202\335\202\334\202\267\r\n");
        }
    }
    runtime.flags |= 2;
    parameters.BackBufferWidth = 640;
    parameters.BackBufferHeight = 480;
    parameters.EnableAutoDepthStencil = TRUE;
    parameters.AutoDepthStencilFormat = D3DFMT_D16;
    parameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    runtime.refreshAttempt = 1;
    bool retried = false;
    for (;;)
    {
        if (!(runtime.settings & 2))
        {
            if (SUCCEEDED(runtime.d3d->CreateDevice(0, D3DDEVTYPE_HAL, g_InputWindow,
                D3DCREATE_HARDWARE_VERTEXPROCESSING, &parameters, &runtime.device)))
            {
                AppendLog(&g_RuntimeLog.buffer, "T&L HAL \202\305\223\256\215\354\202\265\202\334\201`\202\267\r\n");
                runtime.flags |= 1;
                break;
            }
            if (retried) AppendLog(&g_RuntimeLog.buffer, "T&L HAL \202\315\216g\227p\202\305\202\253\202\310\202\242\202\346\202\244\202\305\202\267\r\n");
            if (SUCCEEDED(runtime.d3d->CreateDevice(0, D3DDEVTYPE_HAL, g_InputWindow,
                D3DCREATE_SOFTWARE_VERTEXPROCESSING, &parameters, &runtime.device)))
            {
                AppendLog(&g_RuntimeLog.buffer, "HAL \202\305\223\256\215\354\202\265\202\334\202\267\r\n");
                runtime.flags &= ~1u;
                break;
            }
            if (retried) AppendLog(&g_RuntimeLog.buffer, "HAL \202\340\216g\227p\202\305\202\253\202\310\202\242\202\346\202\244\202\305\202\267\r\n");
        }
        if (SUCCEEDED(runtime.d3d->CreateDevice(0, D3DDEVTYPE_REF, g_InputWindow,
            D3DCREATE_SOFTWARE_VERTEXPROCESSING, &parameters, &runtime.device)))
        {
            AppendLog(&g_RuntimeLog.buffer, "REF \202\305\223\256\215\354\202\265\202\334\202\267\202\252\201A\217d\202\267\202\254\202\304\213\260\202\347\202\255\203Q\201[\203\200\202\311\202\310\202\350\202\334\202\271\202\361...\r\n");
            runtime.flags &= ~1u;
            hardware = false;
            break;
        }
        if (!runtime.refreshOverride)
        {
            AppendLog(&g_RuntimeLog.buffer, "\203\212\203t\203\214\203b\203V\203\205\203\214\201[\203g\202\252\225\317\215X\202\305\202\253\202\334\202\271\202\361\r\n");
            parameters.FullScreen_RefreshRateInHz = 0;
            runtime.refreshAttempt = 0;
            retried = true;
        }
        else if (parameters.PresentationInterval == D3DPRESENT_INTERVAL_ONE)
            parameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        else
        {
            AppendErrorLog(&g_RuntimeLog, "Direct3D \202\314\217\211\212\372\211\273\202\311\216\270\224s\201A\202\261\202\352\202\305\202\315\203Q\201[\203\200\202\315\217o\227\210\202\334\202\271\202\361\r\n");
            if (runtime.d3d)
            {
                runtime.d3d->Release();
                runtime.d3d = 0;
            }
            return 1;
        }
    }
    CameraVector eye;
    eye.x = 320.0f;
    eye.y = -240.0f;
    runtime.presentation = parameters;
    // The original rounds the camera distance before negating the value.
    float distance = static_cast<float>(240.0 / CameraTangent(0.2617993950843811f));
    const volatile float &roundedDistance = distance;
    eye.z = -roundedDistance;
    CameraVector at = {320.0f, -240.0f, 0.0f};
    CameraVector up = {0.0f, 1.0f, 0.0f};
    D3DXMatrixLookAtLH(&runtime.view, &eye, &at, &up);
    D3DXMatrixPerspectiveFovLH(&runtime.projection, 0.5235987901687622f, 1.3333333730697632f, 100.0f, 10000.0f);
    runtime.device->SetTransform(D3DTS_VIEW, &runtime.view);
    runtime.device->SetTransform(D3DTS_PROJECTION, &runtime.projection);
    runtime.device->SetViewport(&runtime.viewport);
    runtime.device->GetDeviceCaps(&runtime.caps);
    if (!(runtime.caps.TextureOpCaps & D3DTEXOPCAPS_ADD)) AppendLog(&g_RuntimeLog.buffer, "D3DTEXOPCAPS_ADD \202\360\203T\203|\201[\203g\202\265\202\304\202\242\202\334\202\271\202\361\201A\220F\211\301\216Z\203G\203~\203\205\203\214\201[\203g\203\202\201[\203h\202\305\223\256\215\354\202\265\202\334\202\267\r\n");
    if (runtime.caps.MaxTextureWidth <= 256) AppendLog(&g_RuntimeLog.buffer, "512 \210\310\217\343\202\314\203e\203N\203X\203`\203\203\202\360\203T\203|\201[\203g\202\265\202\304\202\242\202\334\202\271\202\361\201B\226w\202\307\202\314\212G\202\252\203{\203P\202\304\225\\\216\246\202\263\202\352\202\334\202\267\201B\r\n");
    if (!(runtime.settings & 1) && hardware)
    {
        if (runtime.d3d->CheckDeviceFormat(0, D3DDEVTYPE_HAL, parameters.BackBufferFormat,
            0, D3DRTYPE_TEXTURE, D3DFMT_A8R8G8B8) == 0)
            runtime.flags |= 4;
        else
        {
            runtime.flags &= ~4u;
            runtime.settings |= 1;
            AppendLog(&g_RuntimeLog.buffer, "D3DFMT_A8R8G8B8 \202\360\203T\203|\201[\203g\202\265\202\304\202\242\202\334\202\271\202\361\201A\214\270\220F\203\202\201[\203h\202\305\223\256\215\354\202\265\202\334\202\267\r\n");
        }
    }
    InitializeRuntimeDeviceState();
    ResetMainViewport();
    tail.frameCounter = 0;
    runtime.frameState = 0;
    return 0;
}
