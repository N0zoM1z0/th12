#include "SessionDistortionFrame.hpp"
#include "AsciiSceneLifetime.hpp"
#include "StageTween.hpp"

extern "C" int __stdcall SessionDistortionFrameProbe(int operation, SessionDistortionFields *self,
    StageTimerView *timer, RenderBatchView *renderer, unsigned int id, short event,
    AsciiSceneView *ascii, const CameraVector *position, const char *format, int number)
{
    switch (operation)
    {
    case 0: return SessionDistortionUpdateCallback(self);
    case 1: return SessionDistortionDrawCallback(self);
    case 2: return reinterpret_cast<int>(&SessionDistortionUpdateCallback);
    case 3: return reinterpret_cast<int>(&SessionDistortionDrawCallback);
    case 4: return AdvanceStageTimer(timer);
    case 5: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 6: SignalSecondaryAnimationEvent(AnimationVmId(id), event); return 0;
    default: ascii->QueueTextFormat(position, format, number, number); return 0;
    }
}
