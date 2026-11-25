#include "AnimationTexture.hpp"

// Compile-only dynamic caller for the complete transparent-pixel owner.
extern "C" void __stdcall AnimationTransparentPixelsProbe(AnimationDocumentTextureView *texture)
{
    FixAnimationTextureTransparentPixels(texture);
}
