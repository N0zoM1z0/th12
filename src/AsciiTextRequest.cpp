#include "AsciiTextDrawing.hpp"
#include "AsciiGlyphSprite.hpp"
#include "AnimationDrawingViews.hpp"
#include <string.h>

namespace
{
__forceinline void ScaleGlyph(SceneAnimationVmView *vm, float x, float y)
{
    vm->scaleX = x; vm->scaleY = y;
    vm->flags.value |= 8;
}
__forceinline void SizeGlyph(SceneAnimationVmView *vm, float width, float height)
{
    vm->width = width; vm->height = height;
    vm->flags.value |= 8;
}
__forceinline AnimationSpriteView *Sprite(AsciiSceneView *owner, int index)
{
    return static_cast<AnimationDocumentView *>(owner->transitionFile)->sprites + index;
}
__forceinline CameraVector *Corner(int index)
{
    return reinterpret_cast<CameraVector *>(&g_AnimationQuad[index].x);
}
__forceinline void DrawGlyph(SceneAnimationVmView *vm)
{
    AnimationVmView *plain = reinterpret_cast<AnimationVmView *>(vm);
    BuildAnimationVmQuad(plain, Corner(0), Corner(1), Corner(2), Corner(3));
    reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch)->DrawAnimationVm(plain, 1);
}
}

void __stdcall DrawAsciiTextRequest(AsciiSceneView *self, AsciiQueuedText *request)
{
    int length = static_cast<int>(strlen(request->text));
    self->primaryVm.flags.value = (self->primaryVm.flags.value & 0xffafffffu) | 0x00280001u;
    self->primaryVm.position = request->position;
    SceneAnimationVmView *vm = &self->primaryVm;
    ScaleGlyph(vm, request->scaleX, request->scaleY);
    float advance, lineHeight;
    switch (request->font)
    {
    case 1:
        self->primaryVm.flags2 &= ~2u; advance = static_cast<float>(request->scaleX * 7.0); lineHeight = 9.0f;
        break;
    case 2:
        self->primaryVm.flags2 &= ~2u; advance = static_cast<float>(request->scaleX * 7.0); lineHeight = 10.0f;
        break;
    case 3:
        self->primaryVm.flags2 &= ~2u; advance = static_cast<float>(request->scaleX * 12.0); lineHeight = 16.0f;
        break;
    case 4:
        self->primaryVm.flags2 |= 2; advance = static_cast<float>(request->scaleX * 12.0); lineHeight = 16.0f;
        break;
    case 5:
        self->primaryVm.flags2 |= 2; advance = static_cast<float>(request->scaleX * 7.0); lineHeight = 10.0f;
        break;
    default:
        if (request->scaleX != 1.0f) self->primaryVm.flags2 |= 2;
        else self->primaryVm.flags2 &= ~2u;
        advance = self->digits * request->scaleX;
        lineHeight = 14.0f;
        break;
    }

    switch (request->mode)
    {
    case 2:
        switch (request->font)
        {
        case 2: case 5:
            for (const char *text = request->text; *text; ++text)
                if (*text == '.') self->primaryVm.position.x -= request->scaleX * 4.0;
                else self->primaryVm.position.x -= advance;
            break;
        case 3: case 4:
            for (const char *text = request->text; *text; ++text)
                if (*text == ',') self->primaryVm.position.x -= request->scaleX * 4.0;
                else self->primaryVm.position.x -= advance;
            break;
        default:
            self->primaryVm.position.x -= length * advance;
            break;
        }
        break;
    case 0:
        if (request->font == 2)
        {
            for (const char *text = request->text; *text; ++text)
                if (*text == '.') self->primaryVm.position.x -= request->scaleX * 4.0 * 0.5;
                else self->primaryVm.position.x -= advance * 0.5;
        }
        else if (request->font == 3 || request->font == 4)
        {
            for (const char *text = request->text; *text; ++text)
                if (*text == ',') self->primaryVm.position.x -= request->scaleX * 4.0 * 0.5;
                else self->primaryVm.position.x -= advance * 0.5;
        }
        else self->primaryVm.position.x -= length * advance * 0.5;
        break;
    }
    if (request->alignment == 0) self->primaryVm.position.y -= lineHeight * 0.5;
    else if (request->alignment == 2) self->primaryVm.position.y -= lineHeight;

    for (const char *text = request->text; *text; ++text)
    {
        unsigned char character = static_cast<unsigned char>(*text);
        if (character == '\n')
        {
            self->primaryVm.position.y += request->scaleY * lineHeight;
            self->primaryVm.position.x = request->position.x;
            continue;
        }
        if (character == ' ')
        {
            self->primaryVm.position.x += advance;
            continue;
        }
        switch (request->font)
        {
        case 0:
            BindAsciiGlyphSprite(vm, Sprite(self, character - 0x20));
            break;
        case 1:
            BindAsciiGlyphSprite(vm, Sprite(self, character + 0x42));
            break;
        case 2: case 5:
            advance = static_cast<float>(7.0 * request->scaleX);
            if (character == '/') BindAsciiGlyphSprite(vm, Sprite(self, 237));
            else if (character == ':') BindAsciiGlyphSprite(vm, Sprite(self, 238));
            else if (character == '-') BindAsciiGlyphSprite(vm, Sprite(self, 239));
            else if (character == '*') BindAsciiGlyphSprite(vm, Sprite(self, 240));
            else if (character == '%') BindAsciiGlyphSprite(vm, Sprite(self, 241));
            else if (character == '$') BindAsciiGlyphSprite(vm, Sprite(self, 262));
            else if (character == '.')
            {
                BindAsciiGlyphSprite(vm, Sprite(self, 242));
                advance = static_cast<float>(request->scaleX * 4.0);
            }
            else BindAsciiGlyphSprite(vm, Sprite(self, character + 0xb3));
            break;
        case 3: case 4:
            advance = static_cast<float>(12.0 * request->scaleX);
            self->primaryVm.position.y = request->position.y;
            character = static_cast<unsigned char>(*text);
            if (character == '/') BindAsciiGlyphSprite(vm, Sprite(self, 253));
            else if (character == '.') BindAsciiGlyphSprite(vm, Sprite(self, 254));
            else if (character == 's') BindAsciiGlyphSprite(vm, Sprite(self, 255));
            else if (character == '*') BindAsciiGlyphSprite(vm, Sprite(self, 256));
            else if (character == ',')
            {
                BindAsciiGlyphSprite(vm, Sprite(self, 257));
                advance = static_cast<float>(request->scaleX * 4.0);
                self->primaryVm.position.y = static_cast<float>(request->position.y + 3.0);
            }
            else BindAsciiGlyphSprite(vm, Sprite(self, character + 0xc3));
            break;
        }
        SizeGlyph(vm, self->primaryVm.sprite->width, self->primaryVm.sprite->height);
        if (request->value124)
        {
            self->primaryVm.color = request->color & 0xff000000u;
            reinterpret_cast<AnimationQuadColor *>(&self->primaryVm.color)->bytes.alpha =
                static_cast<unsigned char>((request->color >> 24) / 2);
            self->primaryVm.position.x += 2.0;
            self->primaryVm.position.y += 2.0;
            DrawGlyph(vm);
            self->primaryVm.position.x -= 2.0;
            self->primaryVm.position.y -= 2.0;
        }
        self->primaryVm.color = request->color;
        DrawGlyph(vm);
        self->primaryVm.position.x += advance;
    }
}
