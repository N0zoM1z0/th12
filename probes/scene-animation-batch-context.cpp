#include "SceneAnimationBatch.hpp"

extern "C" void __stdcall SceneAnimationBatchProbe(SceneAnimationVmView *first,
    unsigned int count, short event, int script, SceneAnimationFileView *file,
    int operation)
{
    if (operation == 0) NotifySceneAnimationBatch(first, count, event);
    else if (operation == 1) ExecuteSceneAnimationBatch(first, count);
    else BindSceneAnimationBatch(first, script, file, count);
}
