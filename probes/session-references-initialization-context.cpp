#include "SessionReferencesInitialization.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// The actual factory is the initializer's only native caller. Retain independent
// lifetime operations and Stage member address escapes without adding another
// initializer edge. This address-anchor executable is never a runtime game.
extern "C" void *__stdcall SessionReferencesInitializationProbe(int operation,
    SessionReferencesLifetimePrefixView *self,StageSceneStorageView *stage)
{
    if (operation==0) return CreateSessionReferences();
    if (operation==2) new (stage) StageSceneStorageView;
    else if (operation==3) self->~SessionReferencesLifetimePrefixView();
    else ReleaseSessionReferences();
    return self;
}
