#include "StageSceneStorage.hpp"
#include <string.h>

StageSceneStorageView::StageSceneStorageView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
}
StageSceneStorageView *__stdcall CreateStageSceneStorage(const char *filename)
{
    StageSceneStorageView *self = new StageSceneStorageView;
    if (InitializeStageSceneStorage(self, filename))
    {
        delete self;
        return NULL;
    }
    return self;
}
