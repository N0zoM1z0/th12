#include "StageSceneControl.hpp"
#include "ResourceFile.hpp"
#include "Chain.hpp"

// Independent actual acquisition/lifetime callers. This address-anchor image
// is only a comparison input and must never be executed as a game.
extern "C" void *__stdcall StageResourcesProbe(int operation,StageSceneStorageView *stage,
    const char *filename,unsigned int *size,int diskMode,int index)
{
    switch(operation)
    {
    case 0:return CreateStageSceneStorage(filename);
    case 1:LoadStageSceneStorage(stage,filename);return stage;
    case 2:InitializeStageSceneStorage(stage,filename);return stage;
    case 3:delete stage;break;
    case 4:UpdateAnimationDocumentSlots();break;
    case 5:return LoadResourceFile(filename,size,diskMode);
    case 6:return AcquireAnimationDocument(index,filename);
    case 7:ActivateStageSceneStorage();break;
    case 8:g_ChainManager->ExecuteUpdateChain();break;
    default:ExecuteDrawChain();break;
    }
    return 0;
}
