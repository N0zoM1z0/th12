#include "StageSceneIndependentLifetime.hpp"
#include "StageSceneLifecycle.hpp"

StageSceneStorageView *__stdcall DeleteStageSceneStorage(StageSceneStorageView *stage)
{
    stage->~StageSceneStorageView();
    ::operator delete(stage);
    return stage;
}

void __stdcall ReleaseStageSceneStorage(StageSceneStorageView *stage)
{
    delete stage;
}

int __stdcall LoadStageSceneStorageChecked(StageSceneStorageView *stage, const char *filename)
{
    return LoadStageSceneStorage(stage, filename) ? -1 : 0;
}
