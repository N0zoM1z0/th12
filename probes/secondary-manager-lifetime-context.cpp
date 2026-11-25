#include "SecondaryManagerLifecycle.hpp"

// Real independent arguments retain lifetime and factory operations. This
// address-anchor diagnostic is not a runnable game or a factory runtime test.
extern "C" int __stdcall SecondaryManagerLifetimeProbe(int kind,
    SecondaryManager *manager, SecondaryProgramView *program, const char *name,
    int reference)
{
    switch (kind)
    {
    case 0: manager->SecondaryManager::~SecondaryManager(); break;
    case 1: delete manager; break;
    case 2: return reinterpret_cast<int>(CreateSecondaryManager(program, name));
    case 3: return manager->SecondaryManager::ExecuteInstruction();
    case 4: return manager->SecondaryManager::ReadGlobalInt(reference);
    case 5: return reinterpret_cast<int>(manager->SecondaryManager::GlobalIntPointer(reference));
    case 6: return static_cast<int>(manager->SecondaryManager::ReadGlobalFloat(reference));
    case 7: return reinterpret_cast<int>(manager->SecondaryManager::GlobalFloatPointer(reference));
    }
    return 0;
}
