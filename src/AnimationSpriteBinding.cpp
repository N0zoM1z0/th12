#include "AnimationSpriteBinding.hpp"

namespace
{
__forceinline void Identity(D3DMATRIX &m)
{
    m._12 = m._13 = m._14 = m._21 = m._23 = m._24 =
    m._31 = m._32 = m._34 = m._41 = m._42 = m._43 = 0.0f;
    m._11 = m._22 = m._33 = m._44 = 1.0f;
}
}

int __stdcall BindAnimationSprite(AnimationDocumentView *file, int index, AnimationVmView *vm)
{
    if (!file->data || file->busy) return -1;
    AnimationSpriteBindingVmView *self = reinterpret_cast<AnimationSpriteBindingVmView *>(vm);
    self->spriteId = static_cast<short>(index);
    self->sprite = &file->sprites[index];
    AnimationSpriteView *sprite = self->sprite;
    self->corners[0].u = self->corners[2].u = self->sprite->u0;
    self->corners[1].u = self->corners[3].u = sprite->u1;
    self->corners[0].v = self->corners[1].v = self->sprite->v0;
    self->corners[2].v = self->corners[3].v = sprite->v1;
    self->width = self->sprite->width;
    self->height = sprite->height;
    Identity(self->transform);
    Identity(self->textureTransform);
    self->transform._11 = self->width * (1.0 / 256.0);
    self->transform._22 = self->height * (1.0 / 256.0);
    self->textureTransform._11 = self->width / self->sprite->textureWidth * self->sprite->scaleX;
    self->textureTransform._22 = self->height / self->sprite->textureHeight * self->sprite->scaleY;
    self->savedTransform = self->transform;
    // The TH12 owner retains the VM's existing file pointer, unlike TH11.
    return 0;
}
