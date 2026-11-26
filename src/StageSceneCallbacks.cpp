#include "StageSceneLifecycle.hpp"

int __fastcall StageSceneUpdateCallback(void *context)
{
    return UpdateStageSceneStorage(static_cast<StageSceneStorageView *>(context));
}
int __fastcall StageSceneDrawCallback(void *context)
{
    return DrawStageSceneStorage(static_cast<StageSceneStorageView *>(context));
}
int __fastcall StageSceneOverlayCallback(void *context)
{
    return DrawStageSceneOverlay(static_cast<StageSceneStorageView *>(context));
}
