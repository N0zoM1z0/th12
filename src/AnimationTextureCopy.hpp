#pragma once
#include "AnimationDocument.hpp"

void __stdcall CopyAnimationTextureRect(RenderBatchView *renderer, int destinationFile,
    int destinationTexture, int sourceFile, int sourceTexture,
    const RECT *destinationRect, const RECT *sourceRect);
