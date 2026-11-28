#include "SecondaryMasterCleanup.hpp"
#include "SecondaryMasterScheduling.hpp"
#include "SecondaryActorEnding.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

void __cdecl RequestSecondaryMasterActorCleanup()
{
    SecondaryMasterView *master = g_SecondaryMaster;
    for (SecondaryMasterActorNodeView *node = master->first; node;)
    {
        // Animation binding executes a script before the actor is marked.
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryActorConstructionState &state = actor->state;
        if (!(state.flags & 0x6004a0) || (state.flags & 0x100))
        {
            SecondaryActorEndingSettings *ending =
                reinterpret_cast<SecondaryActorEndingSettings *>(state.unknown1678);
            if (ending->script >= 0)
            {
                SceneAnimationFileView **files =
                    reinterpret_cast<SceneAnimationFileView **>(&g_SecondaryMaster->actorFile);
                CreateSceneAnimationVmId(files[ending->fileIndex], ending->script,
                    4, &state.world.position, 1);
            }
            state.flags |= 0x1000000;
        }
        node = next;
    }
    AdvanceStageTimer(&master->time);
}
