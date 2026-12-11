#include "RuntimeModeTransition.hpp"
#include "ReplaySettingsSnapshot.hpp"
extern "C" int __stdcall RuntimeSecondarySessionCreationProbe(int operation, int mode, ReplaySettingsSnapshotView *snapshot)
{
    if (operation == 0) return reinterpret_cast<int>(CreateSecondarySession(mode));
    snapshot->Initialize();
    return 0;
}
