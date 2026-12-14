#include "StageSceneIndependentLifetime.hpp"
#include "ResourceFile.hpp"

extern "C" void *__stdcall StageSceneIndependentLifetimeProbe(int operation,
    StageSceneStorageView *stage, const char *filename, unsigned int *size, int mode)
{
    if (operation == 0)
        return DeleteStageSceneStorage(stage);
    if (operation == 1)
        ReleaseStageSceneStorage(stage);
    else if (operation == 2)
        return reinterpret_cast<void *>(LoadStageSceneStorageChecked(stage, filename));
    else if (operation == 3)
        return LoadResourceFile(filename, size, mode);
    else
        return CreateStageSceneStorage(filename);
    return 0;
}
