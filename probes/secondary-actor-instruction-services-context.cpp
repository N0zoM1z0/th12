#include "SecondaryActorConstruction.hpp"
#include "Random.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SessionScore.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SecondaryEffectFactory.hpp"

// Retain the actual lower services with independent inputs, as required by
// their callers outside the dispatcher. Operation zero uses the real adapter.
extern "C" int __stdcall SecondaryActorInstructionServicesProbe(
    SecondaryActorConstructionView *actor, RandomStateView *first,
    RandomStateView *second, int operation, ActorInstructionSettingsView *settings,
    SessionScoreView *score, int value, const CameraVector *position, unsigned int color, float radius, int protection)
{
    if (operation == 1)
    {
        unsigned int result = RandomNext16(first);
        return result ^ RandomNext16(second);
    }
    if (operation == 2)
    {
        unsigned int result = RandomNext32(first);
        return result ^ RandomNext32(second);
    }
    if (operation == 3)
    {
        SetActorInstructionSetting(settings, value);
        score->AddRawScore(value);
        PublishActorInstructionPopup(value, position, color);
        return 0;
    }
    if (operation == 4) return CleanupSessionActorRecordsInCircle(position, radius, value, protection);
    if (operation == 5) return ApplyAreaToSessionObjects(position, radius, color, protection);
    // The retained effect's 16x16 mesh is another real caller of the
    // constructor used by opcode 526 for a 17x17 mesh.
    if (operation == 6) return static_cast<int>(CreateSecondaryRetainedEffect(value, position).value);
    return actor->ExecuteInstruction();
}
