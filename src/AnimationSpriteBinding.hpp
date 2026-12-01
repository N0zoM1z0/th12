#pragma once
#include "AnimationDocument.hpp"
#include "AnimationVmBindings.hpp"

struct AnimationSpriteUv { float u, v; };
struct AnimationSpriteBindingVmView
{
    unsigned char unknown000[0x58];
    float width, height;
    unsigned char unknown060[0x1c];
    AnimationSpriteUv corners[4];
    unsigned char unknown09c[0x2fc - 0x9c];
    D3DMATRIX transform, savedTransform, textureTransform;
    unsigned char unknown3bc[0x28];
    short spriteId;
    unsigned char unknown3e6[0x0e];
    AnimationSpriteView *sprite;
    AnimationDocumentView *file;
};
typedef char SpriteBindingVmOffsets[(offsetof(AnimationSpriteBindingVmView, corners) == 0x7c &&
    offsetof(AnimationSpriteBindingVmView, transform) == 0x2fc &&
    offsetof(AnimationSpriteBindingVmView, textureTransform) == 0x37c &&
    offsetof(AnimationSpriteBindingVmView, spriteId) == 0x3e4 &&
    offsetof(AnimationSpriteBindingVmView, sprite) == 0x3f4 &&
    offsetof(AnimationSpriteBindingVmView, file) == 0x3f8) ? 1 : -1];
__forceinline int __stdcall BindAnimationSprite(AnimationDocumentView *file, int sprite,
    AnimationVmView *vm)
{
    return file->BindSprite(vm, sprite);
}
