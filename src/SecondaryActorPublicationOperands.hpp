#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SecondaryScriptValues.hpp"

__forceinline void ReadPublicationOperands(SecondaryActorConstructionState *self, int &script, int &file)
{
    SecondaryVm *current = self->owner->current;
    script = ReadSecondaryIntArgument(current, 1);
    // A global script operand can change the active owner or VM.
    current = self->owner->current;
    file = ReadSecondaryIntArgument(current, 0);
}
