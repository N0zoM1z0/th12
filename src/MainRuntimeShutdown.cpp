#include "MainRuntimeShutdown.hpp"
#include "PauseRecordRelease.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include "SoundQueue.hpp"
#include "TextSurface.hpp"
#include "Archive.hpp"
#include "PbgResourceSession.hpp"
#include <new>
#include <stdlib.h>

const char g_RuntimeShutdownSoundText[] = "dummy";

namespace
{
struct ShutdownInputMethods
{
    void *unknown000[2];
    ULONG (__stdcall *Release)(DirectInputDeviceView *);
    void *unknown00c[5];
    HRESULT (__stdcall *Unacquire)(DirectInputDeviceView *);
};
inline ShutdownInputMethods *ShutdownMethods(DirectInputDeviceView *device)
{
    return reinterpret_cast<ShutdownInputMethods *>(device->vtable);
}
}

int __stdcall ShutdownMainRuntime(InputDeviceOwnerView *self)
{
    while (ProcessSoundQueue()) {}
    g_RuntimeShutdownPhase = 2;
    RuntimeShutdownStateView *runtime = reinterpret_cast<RuntimeShutdownStateView *>(&g_MainRuntime);
    runtime->worker.Stop();
    if (runtime->temporary)
    {
        free(runtime->temporary);
        runtime->temporary = 0;
    }
    ReleaseRuntimeSceneOwners();
    PauseRecordTimingView *record = g_PauseRecordTiming;
    if (record)
    {
        ReleasePauseRecordTiming(record);
        operator delete(record);
    }
    IDirect3DVertexBuffer9 *&worldVertices =
        reinterpret_cast<SceneWorldQuadBufferView *>(g_RenderBatch)->worldVertices;
    if (worldVertices)
    {
        worldVertices->Release();
        worldVertices = 0;
    }
    EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, g_RuntimeShutdownSoundText);
    ReleaseTextSurface();
    DeleteObject(g_LargeGothicFont);
    DeleteObject(g_SmallGothicFont);
    DeleteObject(g_LargeMinchoFont);
    DeleteObject(g_SmallMinchoFont);
    if (self->keyboard)
    {
        ShutdownMethods(self->keyboard)->Unacquire(self->keyboard);
        if (self->keyboard)
        {
            ShutdownMethods(self->keyboard)->Release(self->keyboard);
            self->keyboard = 0;
        }
    }
    if (self->joystick)
    {
        ShutdownMethods(self->joystick)->Unacquire(self->joystick);
        if (self->joystick)
        {
            ShutdownMethods(self->joystick)->Release(self->joystick);
            self->joystick = 0;
        }
    }
    if (self->directInput8)
    {
        self->directInput8->vtable->Release(self->directInput8);
        self->directInput8 = 0;
    }
    ReleasePbgResourceSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive));
    delete runtime->firstVm;
    runtime->firstVm = 0;
    delete runtime->secondVm;
    runtime->secondVm = 0;
    delete runtime->thirdVm;
    runtime->thirdVm = 0;
    return 0;
}
