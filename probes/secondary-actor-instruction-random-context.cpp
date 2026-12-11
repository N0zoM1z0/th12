#include "SecondaryActorConstruction.hpp"
#include "Random.hpp"

// Independent RNG inputs exercise the maintained actual random services,
// while operation zero retains the full real actor adapter.
extern "C" int __stdcall SecondaryActorInstructionRandomProbe(SecondaryActorConstructionView *actor,
    RandomStateView *first, RandomStateView *second, int operation)
{
    if (operation == 1)
    {
        unsigned int value = RandomNext16(first);
        return value ^ RandomNext16(second);
    }
    if (operation == 2)
    {
        unsigned int value = RandomNext32(first);
        return value ^ RandomNext32(second);
    }
    return actor->ExecuteInstruction();
}
