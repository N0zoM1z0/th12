#include "SecondaryInstructionRecords.hpp"
#include <string.h>

ActorInstructionRecord208::ActorInstructionRecord208()
{
    memset(this, 0, sizeof(*this));
    value02c = 8.0f;
}

void SessionInstructionObjectView::SetVector(const CameraVector *value)
{
    vector460 = *value;
}

void __stdcall SetSecondaryActorThresholdScripts(SecondaryActorConstructionView *actor,
    int index, int frameLimit, const char *script)
{
    SecondaryConstructionSlot &slot = actor->state.slots[index];
    slot.frameLimit = frameLimit;
    slot.lifeScript = script;
    slot.frameScript = script;
}
