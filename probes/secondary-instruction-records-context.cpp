#include "SecondaryInstructionRecords.hpp"
#include <new>

// Logical independent inputs preserve the genuine record, object and actor
// contracts. This diagnostic address-anchor image is never run as a game.
extern "C" void __stdcall SecondaryInstructionRecordsProbe(int operation,
    ActorInstructionRecord208 *record, SessionInstructionObjectView *object,
    const CameraVector *vector, SecondaryActorConstructionView *actor,
    int index, int limit, const char *script)
{
    switch (operation)
    {
    case 0: new (record) ActorInstructionRecord208; break;
    case 1: object->SetVector(vector); break;
    case 2: SetSecondaryActorThresholdScripts(actor, index, limit, script); break;
    }
}
