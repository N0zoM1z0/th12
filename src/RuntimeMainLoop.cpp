#include "RuntimeMainLoop.hpp"
#include "RuntimeLaunchContext.hpp"
#include "RuntimeSceneStartup.hpp"
#include "RuntimeFrameSchedule.hpp"
#include "RuntimeWindowStartup.hpp"
#include "RuntimeDeviceCreation.hpp"
#include "RuntimeChainLifetime.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRenderTargets.hpp"
#include "MainRuntimeShutdown.hpp"
#include "MainWindow.hpp"
#include "SceneRendererConstruction.hpp"
#include "DeviceInitialization.hpp"
#include "JoystickInput.hpp"
#include "FrameClock.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"
#include <mmsystem.h>
#include <new>

extern BOOL g_SavedScreenSaverActive, g_SavedLowPowerActive, g_SavedPowerOffActive;
extern int *g_RuntimeStartupCell;
extern HANDLE g_RuntimeInstanceMutex;
extern RuntimeWorkerView g_RuntimeSoundStartupWorker;
void __cdecl InitializeFrameClockAndPowerSettings();
void __cdecl ClearKeyboardStateHighBits();
int __stdcall StartSoundManager(HWND);
int __cdecl StopSoundManager();
int __cdecl ReleaseSoundManager();
extern "C" BOOL WINAPI WINNLSEnableIME(HWND, BOOL);

namespace
{
struct RuntimeLoopDeviceFields
{
    unsigned char unknown000[0x10];
    RECT windowRect;
    unsigned char unknown020[0xf4-0x20];
    D3DPRESENT_PARAMETERS presentation, savedPresentation;
    unsigned char unknown164[0x19c-0x164];
    D3DDISPLAYMODE mode;
    IDirect3DSurface9 *primary, *secondary, *backBuffer;
    unsigned char unknown1b8[0x1c8-0x1b8];
    unsigned char configuration[0x3c];
};
struct RuntimeLoopConfiguration
{
    unsigned char unknown000[0x1e2];
    unsigned char colorDepth, unknown1e3[2], windowMode, frameSkip;
    unsigned char unknown1e7[9];
    LONG windowX, windowY;
    unsigned char unknown1f8[8];
    unsigned int settings;
};
#pragma pack(push,4)
struct RuntimeLoopTiming
{
    HWND window;
    int quit;
    HINSTANCE instance;
    unsigned int active, inactive;
    signed char drawCounter;
    unsigned char unknown015[0x38-0x15];
    unsigned int options;
    int resetDelay;
    double start, previousClock, nextTick, unknown058, lastPresent, lastRaster;
};
#pragma pack(pop)
struct RuntimeLoopResetFields
{
    unsigned char unknown000[0x574];
    int resetState;
};
typedef char RuntimeLoopLayout[(offsetof(RuntimeLoopDeviceFields,presentation)==0xf4 &&
    offsetof(RuntimeLoopDeviceFields,savedPresentation)==0x12c &&
    offsetof(RuntimeLoopDeviceFields,mode)==0x19c && offsetof(RuntimeLoopDeviceFields,primary)==0x1ac &&
    offsetof(RuntimeLoopDeviceFields,configuration)==0x1c8 &&
    offsetof(RuntimeLoopConfiguration,windowMode)==0x1e5 && offsetof(RuntimeLoopConfiguration,windowX)==0x1f0 &&
    offsetof(RuntimeLoopConfiguration,settings)==0x200 && offsetof(RuntimeLoopTiming,options)==0x38 &&
    offsetof(RuntimeLoopTiming,resetDelay)==0x3c && offsetof(RuntimeLoopTiming,start)==0x40 &&
    offsetof(RuntimeLoopTiming,lastRaster)==0x68)?1:-1];
__forceinline RuntimeLoopDeviceFields &LoopDevice()
{ return *reinterpret_cast<RuntimeLoopDeviceFields *>(&g_MainRuntime); }
__forceinline RuntimeLoopConfiguration &LoopConfiguration()
{ return *reinterpret_cast<RuntimeLoopConfiguration *>(&g_MainRuntime); }
__forceinline RuntimeLoopTiming &LoopTiming()
{ return *reinterpret_cast<RuntimeLoopTiming *>(&g_InputWindow); }
__forceinline WindowRuntimeView &LoopWindow()
{ return *reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime); }
struct RuntimeChainManagerStorage : ChainManagerView
{
    RuntimeChainManagerStorage()
    {
        updateHead.callback = updateHead.unknown0c = updateHead.auxiliaryCallback = 0;
        updateHead.priority = 0;
        updateHead.flags &= ~1u;
        updateHead.link.element = &updateHead;
        updateHead.link.next = updateHead.link.previous = 0;
        drawHead.flags &= ~1u;
        drawHead.callback = drawHead.unknown0c = drawHead.auxiliaryCallback = 0;
        drawHead.priority = 0;
        drawHead.link.element = &drawHead;
        drawHead.link.next = drawHead.link.previous = 0;
        updatesPaused = 0;
    }
};
__forceinline void HideRuntimeCursor()
{
    WINNLSEnableIME(0, FALSE);
    while (ShowCursor(FALSE) >= 0) {}
    SetCursor(0);
}
__forceinline void ShowRuntimeCursor()
{ while (ShowCursor(TRUE) < 0) {} }
__forceinline void ReleaseSurface(IDirect3DSurface9 *&surface)
{
    if (surface) { surface->Release(); surface = 0; }
}
}

int WINAPI RunMainRuntime(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    int result = 0;
    MSG message;
    BYTE keys[256];
    g_InputInstance = instance;
    timeBeginPeriod(1);
    int *startupCell = static_cast<int *>(operator new(sizeof(int)));
    if (startupCell) *startupCell = 0;
    g_RuntimeStartupCell = startupCell;
    g_MainRuntime.flags |= 0x8000;
    {
        CRITICAL_SECTION *section = g_MainRuntime.criticalSections;
        for (int remaining = 12; remaining; --remaining, ++section) InitializeCriticalSection(section);
    }
    AppendLog(&g_RuntimeLog.buffer, "\223\214\225\373\223\256\215\354\213L\230^ --------------------------------------------- \r\n");
    g_RuntimeInstanceMutex = CreateMutexA(0, TRUE, "Touhou 12 App");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        AppendErrorLog(&g_RuntimeLog, "\223\361\202\302\202\315\213N\223\256\202\305\202\253\202\334\202\271\202\361\r\n");
        goto releaseDevices;
    }
    if (InspectRuntimeLaunchContext() == -1) goto releaseDevices;
    g_MainRuntime.instance = instance;
    InitializeFrameClockAndPowerSettings();
    if (LoadRuntimeConfiguration(&g_MainRuntime) != 0) goto releaseDevices;
    GetKeyboardState(keys);
    if ((LoopConfiguration().settings & 0x100) || (keys[VK_SHIFT] & 0x80))
        DialogBoxParamA(instance, MAKEINTRESOURCEA(203), 0, RuntimeOptionsDialog, 0);
    if (LoopWindow().resizeFlags & 0x60) goto releaseDevices;
    LoopWindow().resizeFlags ^= ((static_cast<unsigned int>(LoopConfiguration().windowMode) << 2) ^ LoopWindow().resizeFlags) & 0xc;
    ComputeRuntimeImageChecksum();

restart:
    {
        void *storage = operator new(sizeof(RuntimeChainManagerStorage));
        g_ChainManager = storage ? new (storage) RuntimeChainManagerStorage : 0;
    }
    g_MainRuntime.d3dInterface = Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_MainRuntime.d3dInterface)
    {
        AppendErrorLog(&g_RuntimeLog, "Direct3D \203I\203u\203W\203F\203N\203g\202\315\211\275\214\314\202\251\215\354\220\254\217o\227\210\202\310\202\251\202\301\202\275\r\n");
        goto releaseDevices;
    }
    if (CreateMainRuntimeWindow(instance) != 0) goto releaseDevices;
    InitializeWinmmJoystickCapabilities();
    ClearKeyboardStateHighBits();
    InitializeInputDevices();
    g_RuntimeSoundStartupWorker.Stop();
    StartSoundManager(g_InputWindow);
    if (CreateRuntimeDevice() != 0) goto releaseDevices;
    {
        void *storage = operator new(sizeof(SceneRendererView));
        g_RenderBatch = storage ? reinterpret_cast<RenderBatchView *>(new (storage) SceneRendererView) : 0;
    }
    if (!LoopDevice().presentation.Windowed) HideRuntimeCursor();
    g_FrameClockOrigin = 0.0;
    {
        double now = GetFrameClockSeconds();
        LoopTiming().nextTick = now;
        LoopTiming().start = now;
        LoopTiming().previousClock = now;
        now = GetFrameClockSeconds();
        LoopTiming().lastRaster = now;
        LoopTiming().lastPresent = now;
    }
    SetForegroundWindow(g_InputWindow);
    result = InitializeRuntimeScene();
    if (result != 0)
    {
        if (result != -1) result = 2;
        goto releaseScene;
    }
    LoopWindow().resizeFlags |= 1;
    result = 0;
    LoopTiming().drawCounter = -4;
    while (!LoopTiming().quit)
    {
        if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessageA(&message);
            continue;
        }
        HRESULT cooperative = DeviceRuntime().device->TestCooperativeLevel();
        unsigned int options = LoopWindow().resizeFlags;
        if (cooperative == D3D_OK && !(options & 2))
        {
            RuntimeFramePacingView *pacing = reinterpret_cast<RuntimeFramePacingView *>(&g_InputWindow);
            if (options & 0x10) result = ScheduleRuntimeFrameAdaptive(pacing);
            else if (LoopDevice().presentation.PresentationInterval == D3DPRESENT_INTERVAL_ONE && !LoopConfiguration().frameSkip)
                result = ScheduleRuntimeFramePaced(pacing);
            else result = ScheduleRuntimeFrameFixed(pacing);
            if (result) break;
            g_MainRuntime.flags &= ~0x10u;
            continue;
        }
        if (cooperative != D3D_OK && cooperative != D3DERR_DEVICENOTRESET) continue;
        LoopTiming().resetDelay = 10;
        if (options & 2)
        {
            D3DPRESENT_PARAMETERS &parameters = LoopDevice().presentation;
            if (!(options & 0xc))
            {
                GetWindowRect(g_InputWindow, &LoopDevice().windowRect);
                LoopDevice().savedPresentation = parameters;
                parameters.PresentationInterval = (LoopWindow().resizeFlags & 0x10) ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                parameters.FullScreen_RefreshRateInHz = 60;
                parameters.Windowed = FALSE;
                parameters.BackBufferFormat = LoopConfiguration().colorDepth ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
            }
            else
            {
                parameters.BackBufferFormat = LoopDevice().mode.Format;
                parameters.FullScreen_RefreshRateInHz = 0;
                if (LoopWindow().resizeFlags & 0x10) parameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
                else parameters.PresentationInterval = LoopDevice().mode.RefreshRate == 60 ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
                parameters.Windowed = TRUE;
            }
        }
        ReleaseRuntimeSurfaces();
        ReleaseAnimationRenderTargets();
        HRESULT reset = DeviceRuntime().device->Reset(&LoopDevice().presentation);
        if (reset != D3D_OK)
        {
            if (reset == D3DERR_DEVICELOST) continue;
            break;
        }
        InitializeRuntimeDeviceState();
        RecreateAnimationRenderTargets();
        g_MainRuntime.flags |= 0x10;
        reinterpret_cast<RuntimeLoopResetFields *>(&g_MainRuntime)->resetState = 3;
        if (LoopWindow().resizeFlags & 2)
        {
            unsigned int scale = (LoopWindow().resizeFlags >> 2) & 3;
            if (scale)
            {
                int width, height;
                if (scale == 3)
                {
                    width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 1280;
                    height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 960;
                }
                else if (scale == 2)
                {
                    width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 960;
                    height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 720;
                }
                else
                {
                    width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 640;
                    height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 480;
                }
                height += GetSystemMetrics(SM_CYCAPTION);
                SetWindowLongA(g_InputWindow, GWL_STYLE, 0x10cb0000);
                SetWindowPos(g_InputWindow, 0, LoopDevice().windowRect.left, LoopDevice().windowRect.top, width, height, 0x60);
                ShowWindow(g_InputWindow, SW_SHOWNORMAL);
                WINNLSEnableIME(0, TRUE);
                ShowRuntimeCursor();
            }
            else
            {
                SetWindowLongA(g_InputWindow, GWL_STYLE, 0x90000000u);
                SetWindowPos(g_InputWindow, 0, 0, 0, 640, 480, 0x20);
                HideRuntimeCursor();
                LoopWindow().inactive = 0;
            }
        }
        CaptureRuntimeSurfaces(reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime));
        LoopWindow().resizeFlags &= ~2u;
    }

releaseScene:
    LoopConfiguration().windowMode = static_cast<unsigned char>((LoopWindow().resizeFlags >> 2) & 3);
    if (LoopConfiguration().windowMode)
    {
        GetWindowRect(g_InputWindow, &LoopDevice().windowRect);
        LoopConfiguration().windowX = LoopDevice().windowRect.left;
        LoopConfiguration().windowY = LoopDevice().windowRect.top;
    }
    ShutdownMainRuntime(reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime));
    if (g_ChainManager)
    {
        ChainManagerView *manager = g_ChainManager;
        DestroyRuntimeChainManager(manager);
        operator delete(manager);
    }
    g_ChainManager = 0;
releaseDevices:
    g_RuntimeShutdownPhase = 2;
    StopSoundManager();
    ReleaseSoundManager();
    if (g_RenderBatch)
    {
        SceneRendererView *renderer = reinterpret_cast<SceneRendererView *>(g_RenderBatch);
        renderer->~SceneRendererView();
        operator delete(renderer);
    }
    g_RenderBatch = 0;
    ReleaseSurface(LoopDevice().primary);
    ReleaseSurface(LoopDevice().secondary);
    ReleaseSurface(LoopDevice().backBuffer);
    if (g_MainRuntime.d3dDevice)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Release();
        g_MainRuntime.d3dDevice = 0;
    }
    if (g_MainRuntime.d3dInterface)
    {
        static_cast<IDirect3D9 *>(g_MainRuntime.d3dInterface)->Release();
        g_MainRuntime.d3dInterface = 0;
    }
    if (g_InputWindow)
    {
        ShowWindow(g_InputWindow, SW_HIDE);
        MoveWindow(g_InputWindow, 0, 0, 0, 0, FALSE);
        DestroyWindow(g_InputWindow);
        g_InputWindow = 0;
    }
    ShowRuntimeCursor();
    if (result == 2)
    {
        g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
        g_RuntimeLog.buffer.text[0] = 0;
        AppendLog(&g_RuntimeLog.buffer, "\215\304\213N\223\256\202\360\227v\202\267\202\351\203I\203v\203V\203\207\203\223\202\252\225\317\215X\202\263\202\352\202\275\202\314\202\305\215\304\213N\223\256\202\265\202\334\202\267\r\n");
        if (!LoopDevice().presentation.Windowed) WINNLSEnableIME(0, TRUE);
        for (int i = 0; i < 60; ++i)
            if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        g_MainRuntime.flags &= ~0x180u;
        goto restart;
    }
    WriteWholeFile("th12.cfg", LoopDevice().configuration, sizeof(LoopDevice().configuration));
    timeEndPeriod(1);
    SaveRuntimeLog();
    g_MainRuntime.flags &= ~0x8000u;
    {
        CRITICAL_SECTION *section = g_MainRuntime.criticalSections;
        for (int remaining = 12; remaining; --remaining, ++section) DeleteCriticalSection(section);
    }
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_SavedScreenSaverActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, g_SavedLowPowerActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, g_SavedPowerOffActive, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
    if (g_RuntimeStartupCell) delete g_RuntimeStartupCell;
    return 0;
}
