#include "SecondaryMasterCleanup.hpp"
#include "SecondaryMasterScheduling.hpp"
#include "SecondaryActorEnding.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

int __stdcall RequestSecondaryActorsByScriptCleanup(int scriptBase)
{
    SecondaryMasterView *master = g_SecondaryMaster;
    for (SecondaryMasterActorNodeView *node = master->first; node;)
    {
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryActorConstructionState &state = actor->state;
        if ((!(state.flags & 0x6004a0) || (state.flags & 0x100)) &&
            state.scriptBase == scriptBase)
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
    return AdvanceStageTimer(&master->time);
}
