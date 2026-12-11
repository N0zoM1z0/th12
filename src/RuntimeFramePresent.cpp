#include "RuntimeFramePresent.hpp"
#include "RuntimeSnapshot.hpp"
#include "AnimationBackBufferCopy.hpp"
#include "FileSystem.hpp"
#include "InputBackend.hpp"
#include "FrameClock.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRenderTargets.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeDeviceState.hpp"
#include "DeviceInitialization.hpp"
#include "PauseRecordRelease.hpp"
#include "PauseRecordFrameTiming.hpp"
#include "SessionDistortionTiming.hpp"
#include "StageSceneObjects.hpp"
#include <direct.h>
#include <stdio.h>

namespace
{
struct RuntimePresentFields
{
    unsigned char unknown000[0x1eb];
    unsigned char syncMode;
    unsigned char unknown1ec[0x574 - 0x1ec];
    int resetState;
};
typedef char RuntimePresentLayout[(offsetof(RuntimePresentFields,syncMode)==0x1eb &&
    offsetof(RuntimePresentFields,resetState)==0x574)?1:-1];
__forceinline RuntimePresentFields &PresentFields()
{ return *reinterpret_cast<RuntimePresentFields *>(&g_MainRuntime); }
__forceinline void PresentAndRecover()
{
    PrepareRuntimePresent();
    if (FAILED(DeviceRuntime().device->Present(0, 0, 0, 0)))
    {
        ReleaseRuntimeSurfaces();
        ReleaseAnimationRenderTargets();
        DeviceRuntime().device->Reset(&DeviceRuntime().presentation);
        RecreateAnimationRenderTargets();
        CaptureRuntimeSurfaces(reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime));
        InitializeRuntimeDeviceState();
        PresentFields().resetState = 2;
    }
}
__forceinline void SampleSessionTiming()
{
    if (g_PauseRecordTiming) UpdatePauseRecordFrameTiming();
    if (g_StageDistortionGate) UpdateSessionDistortionTiming();
}
}

void __cdecl PrepareRuntimePresent()
{
    FlushAnimationBackBufferCopies();
    if (g_InputState.pressed & 0x40000u)
    {
        char filename[MAX_PATH];
        _mkdir("snapshot");
        int index;
        for (index = 0; index < 1000; ++index)
        {
            sprintf(filename, "snapshot/th%.3d.bmp", index);
            if (!FileExists(filename)) break;
        }
        if (index < 1000) CaptureRuntimeSnapshot(filename);
    }
}

void __cdecl PresentRuntimeFrame()
{
    PresentAndRecover();
    SampleSessionTiming();
}

void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self)
{
    double now = GetFrameClockSeconds();
    self->start = now;
    if (PresentFields().syncMode == 1)
    {
        double elapsed = now - self->lastPresent;
        if (elapsed < 1.0 / 60.0 && elapsed > 0.0)
        {
            int delay = static_cast<int>((self->lastPresent + 1.0 / 60.0 - now) * 1000.0 - 3.5);
            if (delay > 0) Sleep(delay);
        }
    }
    self->lastRaster = GetFrameClockSeconds();
    PresentAndRecover();
    self->lastPresent = GetFrameClockSeconds();
    SampleSessionTiming();
}

void __stdcall PresentRuntimeFrameAdaptive(RuntimeFramePacingView *self)
{
    double now = GetFrameClockSeconds();
    self->start = now;
    int requested = static_cast<int>((self->lastPresent + 1.0 / 60.0 - now) * 1000.0 - 2.5);
    self->requestedSleep = requested;
    RuntimeFramePacingView::SleepProfile *profiles = self->sleepProfiles;
    if (profiles[self->profile].current < requested)
    {
        ++profiles[self->profile].streak;
        if (profiles[self->profile].streak >= 15)
        {
            if (profiles[self->profile].current < profiles[self->profile].maximum)
                ++profiles[self->profile].current;
            profiles[self->profile].streak = 0;
        }
    }
    else
    {
        profiles[self->profile].current = requested < 0 ? 0 : requested;
        profiles[self->profile].streak = 0;
    }
    if (self->requestedSleep < 0) self->requestedSleep = 0;
    D3DRASTER_STATUS raster;
    raster.ScanLine = 0;
    now = GetFrameClockSeconds();
    if (now < self->lastRaster) self->lastRaster = now;
    if (now - self->lastRaster < 1.0 / 59.0)
    {
        while (GetFrameClockSeconds() - self->lastRaster < 0.013)
            Sleep(1);
        DWORD previous = raster.ScanLine;
        raster.InVBlank = FALSE;
        while (DeviceRuntime().device->GetRasterStatus(0, &raster) == D3D_OK &&
            previous <= raster.ScanLine && raster.ScanLine != 0 && !raster.InVBlank)
            previous = raster.ScanLine;
    }
    else if (profiles[self->profile].current > 0)
        --profiles[self->profile].current;
    self->lastRaster = GetFrameClockSeconds();
    PresentAndRecover();
    SampleSessionTiming();
    GetFrameClockSeconds();
    if (profiles[self->profile].current > 0) Sleep(profiles[self->profile].current);
    self->lastPresent = GetFrameClockSeconds();
}
