#include "SecondaryActorConstruction.hpp"

// Real concrete adapter -> state dispatcher. Address-anchor diagnostic only;
// no script, constructor or game runtime is executed by this image.
extern "C" int __stdcall SecondaryActorInstructionProbe(SecondaryActorConstructionView *actor)
{
    return actor->SecondaryActorConstructionView::ExecuteInstruction();
}
