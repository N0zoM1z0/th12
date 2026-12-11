#include "PauseRecordFrameTiming.hpp"
#include "PauseRecordRelease.hpp"
#include "FrameClock.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"

namespace
{
#pragma pack(push,4)
struct PauseRecordFrameTimingFields
{
    unsigned char unknown000[0x14];
    double last;
    int overRateCount;
    unsigned int frames;
    double elapsed, limit;
    float rate;
};
#pragma pack(pop)
struct PauseRecordDialogueFields
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
struct PauseRecordRuntimeFields
{
    unsigned char unknown000[0x1e6];
    unsigned char frameSkip;
};
typedef char PauseRecordFrameTimingLayout[(offsetof(PauseRecordFrameTimingFields,last)==0x14 &&
    offsetof(PauseRecordFrameTimingFields,frames)==0x20 &&
    offsetof(PauseRecordFrameTimingFields,elapsed)==0x24 &&
    offsetof(PauseRecordFrameTimingFields,limit)==0x2c &&
    offsetof(PauseRecordFrameTimingFields,rate)==0x34)?1:-1];
}

int __cdecl UpdatePauseRecordFrameTiming()
{
    PauseRecordFrameTimingFields *self = reinterpret_cast<PauseRecordFrameTimingFields *>(g_PauseRecordTiming);
    double now = GetFrameClockSeconds();
    if (now < self->last) self->last = now;
    double delta = now - self->last;
    if (delta >= 1.0)
    {
        self->last += delta;
        float rate = static_cast<float>(self->frames / delta);
        self->rate = rate;
        if (rate > 65.0f) ++self->overRateCount;
        else self->overRateCount = 0;
        PauseRecordDialogueFields *dialogue = reinterpret_cast<PauseRecordDialogueFields *>(g_SecondaryDialogueSession);
        if (dialogue)
        {
            if (!(dialogue->flags & 0x14))
            {
                self->limit += 60.0;
                if (rate > 57.0)
                    self->elapsed += 60.0;
                else self->elapsed += rate;
            }
            dialogue->flags &= ~0x80u;
        }
        self->frames = 0;
    }
    self->frames += reinterpret_cast<PauseRecordRuntimeFields *>(&g_MainRuntime)->frameSkip + 1;
    return 1;
}
