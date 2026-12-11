#include "RuntimeFrameSchedule.hpp"
#include "FrameClock.hpp"
#include "StageSceneDrawing.hpp"
#include "DeviceInitialization.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "RenderBatchReset.hpp"
#include "RuntimeFog.hpp"
#include "Chain.hpp"

namespace
{
#pragma pack(push,4)
struct FrameScheduleFields
{
    unsigned char unknown000[0x14];
    signed char drawCounter;
    unsigned char unknown015[0x40-0x15];
    double start, previousClock, nextTick;
};
struct FrameScheduleRuntimeTail
{
    unsigned char unknown000[0x9b8];
    double processingSeconds;
    unsigned char unknown9c0[0xb40-0x9c0];
    unsigned int options;
};
#pragma pack(pop)
struct FrameScheduleRuntimeFields
{
    unsigned char unknown000[0x1e6];
    unsigned char frameSkip;
};
typedef char FrameScheduleLayout[(offsetof(FrameScheduleFields,drawCounter)==0x14 &&
    offsetof(FrameScheduleFields,start)==0x40 && offsetof(FrameScheduleFields,previousClock)==0x48 &&
    offsetof(FrameScheduleFields,nextTick)==0x50 && offsetof(FrameScheduleRuntimeTail,processingSeconds)==0x9b8 &&
    offsetof(FrameScheduleRuntimeTail,options)==0xb40)?1:-1];
__forceinline FrameScheduleFields &Schedule(RuntimeFramePacingView *self)
{ return *reinterpret_cast<FrameScheduleFields *>(self); }
__forceinline FrameScheduleRuntimeTail &Tail()
{ return *reinterpret_cast<FrameScheduleRuntimeTail *>(&g_MainRuntime); }
__forceinline void PrepareUpdate()
{
    FlushRenderBatch(g_RenderBatch);
    StageRuntimeView &runtime = StageRuntime(&g_MainRuntime);
    runtime.activeCamera = &runtime.cameras[1].view;
    ApplyCamera(&runtime.cameras[1].view);
    DeviceRuntime().device->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = 1;
}
__forceinline void StopWorker()
{ reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker.Stop(); }
__forceinline bool DrawDue(FrameScheduleFields &self)
{
    ++self.drawCounter;
    return reinterpret_cast<FrameScheduleRuntimeFields *>(&g_MainRuntime)->frameSkip + 1 <= self.drawCounter;
}
__forceinline void DrawFrame(FrameScheduleFields &self)
{
    DeviceRuntime().device->BeginScene();
    ResetRenderBatchBuffers();
    StageRuntime(&g_MainRuntime).fogEnabled = 0xff;
    DisableRuntimeFog(&g_MainRuntime);
    ExecuteDrawChain();
    FlushRenderBatch(g_RenderBatch);
    DeviceRuntime().device->SetTexture(0, 0);
    DeviceRuntime().device->EndScene();
    self.drawCounter = 0;
}
}

int __stdcall ScheduleRuntimeFrameAdaptive(RuntimeFramePacingView *self)
{
    FrameScheduleFields &timing = Schedule(self);
    if (Tail().options & 0x10)
    {
        while (timing.nextTick < timing.start)
            timing.nextTick += 1.0 / 60.0;
    }
    PrepareUpdate();
    int status = g_ChainManager->ExecuteUpdateChain();
    if (status == 0) { StopWorker(); return 1; }
    if (status == -1) { StopWorker(); return 2; }
    if (DrawDue(timing))
    {
        DrawFrame(timing);
        PresentRuntimeFrameAdaptive(self);
    }
    Tail().processingSeconds = GetFrameClockSeconds() - timing.start;
    return 0;
}

int __stdcall ScheduleRuntimeFrameFixed(RuntimeFramePacingView *self)
{
    FrameScheduleFields &timing = Schedule(self);
    double now = GetFrameClockSeconds();
    timing.start = now;
    if (now < timing.previousClock) timing.nextTick = now;
    timing.previousClock = now;
    if ((timing.nextTick - now) * 1000.0 >= 1.5) Sleep(1);
    if (timing.nextTick < timing.start)
    {
        while (timing.nextTick < timing.start)
            timing.nextTick += 1.0 / 60.0;
        PrepareUpdate();
        int status = g_ChainManager->ExecuteUpdateChain();
        if (status == 0) { StopWorker(); return 1; }
        if (status == -1) { StopWorker(); return 2; }
        if (DrawDue(timing))
        {
            DrawFrame(timing);
            PresentRuntimeFrame();
        }
        Tail().processingSeconds = GetFrameClockSeconds() - timing.start;
    }
    return 0;
}

int __stdcall ScheduleRuntimeFramePaced(RuntimeFramePacingView *self)
{
    FrameScheduleFields &timing = Schedule(self);
    PrepareUpdate();
    int status = g_ChainManager->ExecuteUpdateChain();
    if (status == 0) { StopWorker(); return 1; }
    if (status == -1) { StopWorker(); return 2; }
    if (DrawDue(timing))
    {
        DrawFrame(timing);
        PresentRuntimeFramePaced(self);
    }
    Tail().processingSeconds = GetFrameClockSeconds() - timing.start;
    return 0;
}
