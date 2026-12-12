#include "SessionReferencesDrawing.hpp"
#include "SessionReferenceShotSchedule.hpp"
#include "SecondaryShotFactory.hpp"
#include "StageTween.hpp"
#include "SecondaryShotUpdate.hpp"

extern "C" int __stdcall SessionReferenceUpdateProbe(int operation,
    SessionReferencesLifetimePrefixView *self, const CameraVector *position,
    SecondaryShotDescriptor *descriptor, int frame, StageTimerView *timer)
{
    switch (operation)
    {
    case 0: return UpdateSessionReferences(self);
    case 1: return UpdateSecondaryShotSchedule(self);
    case 2: return EmitScheduledSecondaryShots(self, frame);
    case 3: return static_cast<int>(SessionReferenceAngleTo(self, position));
    case 4: return CreateSecondaryShot(reinterpret_cast<SecondaryActorReferencesView *>(self),
        position, descriptor, frame);
    case 5: return AdvanceStageTimer(timer);
    default: return UpdateSecondaryShots(reinterpret_cast<SecondaryActorReferencesView *>(self));
    }
}
