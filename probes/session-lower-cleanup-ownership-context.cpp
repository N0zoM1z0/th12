#include "StageSceneStorage.hpp"
#include <new>

extern "C" int __stdcall SessionLowerCleanupProbe(int, void *, int);

// Native Stage member-array construction passes the real VM constructor and
// destructor addresses to the CRT. Retain that source edge alongside cleanup.
extern "C" int __stdcall SessionLowerCleanupOwnershipProbe(int operation,
    void *owner, int amount, StageSceneStorageView *stage)
{
    if (operation == 6)
    {
        new (stage) StageSceneStorageView;
        return 0;
    }
    return SessionLowerCleanupProbe(operation, owner, amount);
}
