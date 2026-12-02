#include "SessionReferencesLifetime.hpp"
#include "StageSceneStorage.hpp"
#include <new>

extern "C" void __stdcall SessionReferencesLifetimeProbe(int,
    SessionReferencesLifetimePrefixView *);

// Real reference construction/destruction and Stage member-array address
// escapes. Independent receivers; this anchor image is never a runtime game.
extern "C" SessionReferencesLifetimePrefixView *__stdcall
SessionReferencesConstructionProbe(int operation,
    SessionReferencesLifetimePrefixView *self, StageSceneStorageView *stage)
{
    if (operation == 0) new (self) SessionReferencesLifetimePrefixView;
    else if (operation == 1) new (stage) StageSceneStorageView;
    else SessionReferencesLifetimeProbe(operation - 2, self);
    return self;
}
