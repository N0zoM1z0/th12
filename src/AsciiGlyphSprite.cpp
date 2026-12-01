#include "AsciiGlyphSprite.hpp"
#include "AnimationDrawingViews.hpp"

void __stdcall BindAsciiGlyphSprite(SceneAnimationVmView *vm, AnimationSpriteView *sprite)
{
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    self->sprite = sprite;
    self->corners[0].u = self->corners[2].u = sprite->u0;
    self->corners[1].u = self->corners[3].u = sprite->u1;
    self->corners[0].v = self->corners[1].v = sprite->v0;
    self->corners[2].v = self->corners[3].v = sprite->v1;
}
