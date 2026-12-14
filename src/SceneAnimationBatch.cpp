#include "SceneAnimationBatch.hpp"

void __stdcall NotifySceneAnimationBatch(SceneAnimationVmView *first,
    unsigned int count, short event)
{
    if (!count) return;
    AnimationDocumentSlotsView *slots =
        reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    do
    {
        AnimationSpriteView *sprite = first->sprite;
        if (sprite && sprite->fileIndex >= 0 &&
            slots->files[sprite->fileIndex] &&
            slots->files[sprite->fileIndex]->textures)
        {
            if (first->callback)
            {
                first->callback(reinterpret_cast<AnimationEventVmView *>(first), event);
                slots = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
            }
            first->event = event;
        }
        ++first;
    } while (--count);
}

void __stdcall ExecuteSceneAnimationBatch(SceneAnimationVmView *first,
    unsigned int count)
{
    if (!count) return;
    do
    {
        if (first->scriptId >= 0)
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(first));
        ++first;
    } while (--count);
}

void __stdcall BindSceneAnimationBatch(SceneAnimationVmView *first,
    int firstScript, SceneAnimationFileView *file, unsigned int count)
{
    if (!count) return;
    do
    {
        first->Reset();
        first->unknown498[5] = 16;
        first->unknown498[4] = 16;
        file->BindScript(first, firstScript);
        first->unknown3e8 = first->spriteId;
        ++firstScript;
        ++first;
    } while (--count);
}
