#pragma once
#include "AnimationDocument.hpp"

// Independent texture-row cleanup; the row itself is retained by its owner.
void __stdcall ReleaseAnimationDocumentTexture(AnimationDocumentTextureView *texture);
