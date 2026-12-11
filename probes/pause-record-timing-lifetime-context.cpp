#include "PauseRecordTimingLifetime.hpp"
#include "ChainRegistration.hpp"
#include "AsciiSceneLifetime.hpp"
extern "C" int __stdcall PauseRecordTimingLifetimeProbe(int operation, PauseRecordTimingView *self,
    ChainElement *element, int priority, AsciiSceneView *ascii, const CameraVector *position, const char *format, double value)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(CreatePauseRecordTiming());
    case 1: return InitializePauseRecordTiming(self);
    case 2: return reinterpret_cast<int>(DestroyAndFreePauseRecordTiming(self));
    case 3: DeleteGlobalPauseRecordTiming(); return 0;
    case 4: return DrawPauseRecordTiming(self);
    case 5: return PauseRecordTimingDrawCallback(self);
    case 6: return AddToDrawChain(element, priority);
    case 7: ReleasePauseRecordTiming(self); return 0;
    default: ascii->QueueSmallTextFormat(position,format,value); return 0;
    }
}
