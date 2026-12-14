#include "AnimationTextureLifetime.hpp"
#include <stdlib.h>

void __stdcall ReleaseAnimationDocumentTexture(AnimationDocumentTextureView *texture)
{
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
