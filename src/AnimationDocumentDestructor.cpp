#include "AnimationDocument.hpp"
#include <stdlib.h>
#include <stddef.h>

typedef char DocumentDestroyCountOffset[
    (offsetof(AnimationDocumentView, textureCount) == 0x10c) ? 1 : -1];
typedef char DocumentDestroySpriteOffset[
    (offsetof(AnimationDocumentView, sprites) == 0x118) ? 1 : -1];
typedef char DocumentDestroyScriptOffset[
    (offsetof(AnimationDocumentView, scripts) == 0x11c) ? 1 : -1];
typedef char DocumentDestroyTextureOffset[
    (offsetof(AnimationDocumentView, textures) == 0x120) ? 1 : -1];
typedef char DocumentDestroyTailOffset[
    (offsetof(AnimationDocumentView, extraStorage) == 0x134) ? 1 : -1];

// Complete TH12 document cleanup; native EDI receiver is selected by LTCG.
void __stdcall DestroyAnimationDocument(AnimationDocumentView *file)
{
    if (!file->data)
        return;

    MarkMenuFileAnimations(g_RenderBatch,
        reinterpret_cast<AnimationFileView *>(file));

    for (int i = 0; i < file->textureCount; ++i)
    {
        AnimationDocumentTextureView *texture = &file->textures[i];
        if (texture->texture)
        {
            texture->texture->Release();
            texture->texture = 0;
        }
        if (texture->source)
        {
            free(texture->source);
            texture->source = 0;
        }
    }

    if (file->textures)
    {
        free(file->textures);
        file->textures = 0;
    }
    if (file->sprites)
    {
        free(file->sprites);
        file->sprites = 0;
    }
    if (file->scripts)
    {
        free(file->scripts);
        file->scripts = 0;
    }

    if (file->extraStorage)
    {
        free(file->extraStorage);
        file->extraStorage = 0;
    }
    if (file->data)
    {
        free(file->data);
        file->data = 0;
    }
}
