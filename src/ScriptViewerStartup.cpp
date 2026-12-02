#include "ScriptViewerStartup.hpp"
#include "SessionReferencesInitialization.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionOwner43c4Initialization.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "ActorPopupCreation.hpp"
#include "SessionHostLifetime.hpp"

int __cdecl InitializeScriptViewerManagers()
{
    ScriptViewerStartupView *self=g_ScriptViewer;
    CreateSessionReferences();
    CreateSessionActorFiles();
    CreateSessionOwner43c4();
    CreateSessionRetainedPool();
    CreateActorInstructionPopups();
    CreateSecondaryMaster(self->scriptNames[self->files.position.current]);
    CreateSessionHost();
    self->entries.position.count=g_SecondaryMaster->program->subroutineCount;
    MoveMenuSelection(&self->entries,1);
    MoveMenuSelection(&self->entries,-1);
    self->state=1;
    return 0;
}

int __cdecl LoadScriptViewerManagers()
{
    InitializeScriptViewerManagers();
    return 0;
}
