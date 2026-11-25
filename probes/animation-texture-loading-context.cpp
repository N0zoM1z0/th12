#include "AnimationTextureLoading.hpp"

// Compile-only dynamic calls to the three complete resource operations.
extern "C" int __stdcall AnimationTextureLoadingProbe(int kind,
    AnimationDocumentTextureView *texture, const char *filename,
    const unsigned char *data, unsigned int size, unsigned int format,
    int hasData, int top, D3DCOLOR colorKey)
{
    switch (kind)
    {
    case 0: return LoadAnimationTextureFile(texture, filename, format, colorKey);
    case 1: return UploadAnimationTexture(texture, data, size, format, hasData);
    case 2: return UploadAnimationTextureRegion(texture, data, size, format, hasData, top);
    }
    return 0;
}
