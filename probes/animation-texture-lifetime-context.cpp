#include "AnimationTextureLifetime.hpp"
extern "C" void __stdcall AnimationTextureLifetimeProbe(AnimationDocumentTextureView *texture)
{
    ReleaseAnimationDocumentTexture(texture);
}
