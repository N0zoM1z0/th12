#include "SessionDistortionTiming.hpp"
#include "SessionDistortionTimingCode.hpp"
#include "SessionDistortion.hpp"
#include "FrameClock.hpp"
#include "ReplayStartup.hpp"
#include <math.h>
#pragma intrinsic(fmod)

namespace
{
#pragma pack(push,4)
struct DistortionTimingFields
{
    unsigned char unknown000[0x7c];
    unsigned int flags;
    unsigned char unknown080[0x0c];
    int sequenceIndex, state, savedState;
    double start, elapsed;
    int encoded;
};
#pragma pack(pop)
typedef char DistortionTimingLayout[(offsetof(DistortionTimingFields, flags) == 0x7c &&
    offsetof(DistortionTimingFields, sequenceIndex) == 0x8c &&
    offsetof(DistortionTimingFields, start) == 0x98 &&
    offsetof(DistortionTimingFields, elapsed) == 0xa0 &&
    offsetof(DistortionTimingFields, encoded) == 0xa8) ? 1 : -1];
}

void __cdecl UpdateSessionDistortionTiming()
{
    DistortionTimingFields *gate = reinterpret_cast<DistortionTimingFields *>(g_StageDistortionGate);
    if (gate->flags & 1)
    {
        if (!(gate->flags & 0x40))
        {
            gate->start = GetFrameClockSeconds();
            gate->flags |= 0x40;
        }
        return;
    }
    if (!(gate->flags & 0x40)) return;
    gate->savedState = gate->state;
    double elapsed = GetFrameClockSeconds() - gate->start;
    gate->elapsed = elapsed;
    double remainder = fmod(elapsed, 0.0167);
    gate->elapsed = elapsed - remainder;
    if (remainder >= 0.00835)
        gate->elapsed += 0.0167;
    double whole = floor(gate->elapsed);
    int first = static_cast<int>(whole);
    if (first >= 1000) first = 999;
    int second = static_cast<int>((gate->elapsed - whole) * 100.0);
    gate->elapsed = 0.0;
    gate->flags &= ~0x40u;
    gate->encoded = ((first + second + 22) * 1000 + (first + 66) % 1000) * 100
        + (second + 33) % 100;
    if (!*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_SecondaryDialogueSession) + 0x74))
        static_cast<ReplayStartupStageView *>(g_ReplaySession->channelBuffers[g_StageVariant])->sequence[gate->sequenceIndex] = gate->encoded;
    else
    {
        ReplayPreparationCursorView &cursor = *reinterpret_cast<ReplayPreparationCursorView *>(&g_ReplaySession->cursors[g_StageVariant]);
        gate->encoded = reinterpret_cast<ReplayStartupStageView *>(cursor.stage)->sequence[gate->sequenceIndex];
        SessionDistortionTimingCodeView *code = reinterpret_cast<SessionDistortionTimingCodeView *>(gate);
        if (IsDistortionTimingCodeInvalid(code)) SetDistortionTimingCode(999, 99, code);
    }
    ++gate->sequenceIndex;
}
