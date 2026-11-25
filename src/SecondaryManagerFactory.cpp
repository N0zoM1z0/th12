#include "SecondaryManagerLifecycle.hpp"
#include <new>

SecondaryManager *__stdcall CreateSecondaryManager(
    SecondaryProgramView *program, const char *subroutineName)
{
    SecondaryManager *manager = new SecondaryManager;
    manager->program = program;
    SecondaryInstruction *instruction = FindSecondarySubroutine(program, subroutineName);
    manager->current->instruction = instruction;
    manager->current->time = 0.0f;
    return manager;
}
