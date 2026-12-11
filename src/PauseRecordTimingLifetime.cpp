#include "PauseRecordTimingLifetime.hpp"
#include "ChainRegistration.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include <new>
#include <string.h>

namespace
{
struct PauseTimingChain : ChainElement
{
    PauseTimingChain()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0;
        link.element = this; link.next = 0; link.previous = 0;
    }
};
struct PauseRecordTimingStorage : PauseRecordTimingView
{
    PauseRecordTimingStorage()
    {
        memset(this, 0, sizeof(*this));
        flags |= 2;
        g_PauseRecordTiming = this;
    }
};
}
int __stdcall InitializePauseRecordTiming(PauseRecordTimingView *self)
{
    ChainElement *element = new PauseTimingChain;
    element->flags |= 3;
    element->SetCallback(PauseRecordTimingDrawCallback);
    element->context = self;
    AddToDrawChain(element, 62);
    self->drawChain = element;
    return 0;
}

PauseRecordTimingView *__cdecl CreatePauseRecordTiming()
{
    PauseRecordTimingView *self = new PauseRecordTimingStorage;
    if (InitializePauseRecordTiming(self))
    {
        if (self)
        {
            ReleasePauseRecordTiming(self);
            operator delete(self);
        }
        return 0;
    }
    return self;
}

PauseRecordTimingView *__stdcall DestroyAndFreePauseRecordTiming(PauseRecordTimingView *self)
{
    ReleasePauseRecordTiming(self);
    operator delete(self);
    return self;
}

void __cdecl DeleteGlobalPauseRecordTiming()
{
    PauseRecordTimingView *self = g_PauseRecordTiming;
    if (self)
    {
        ReleasePauseRecordTiming(self);
        operator delete(self);
    }
}

int __stdcall DrawPauseRecordTiming(PauseRecordTimingView *self)
{
    int mode = reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode;
    if (mode == 15 || mode == 4) return 1;
    float rate = self->rate;
    AsciiSceneView *ascii = g_AsciiScene;
    if (ascii)
    {
        unsigned int color;
        if (rate < 30.0) color = 0xff5050ffu;
        else if (rate < 40.0f) color = 0xffa0a0ffu;
        else color = 0xffffffffu;
        CameraVector position = {588.0f, 470.0f, 0.0f};
        ascii->selectedIndex = color;
        ascii->QueueSmallTextFormat(&position, "%2.1ffps", rate + 0.05);
        g_AsciiScene->selectedIndex = -1;
    }
    return 1;
}

int __fastcall PauseRecordTimingDrawCallback(void *context)
{
    return DrawPauseRecordTiming(static_cast<PauseRecordTimingView *>(context));
}
