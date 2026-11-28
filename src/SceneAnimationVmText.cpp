#include "SceneAnimationVm.hpp"
#include "SpriteText.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef char SceneVmTextLayout[(
    offsetof(SceneAnimationVmView, sprite) == 0x3f4 &&
    offsetof(SceneAnimationVmView, flags) == 0x47c &&
    offsetof(SceneAnimationVmView, flags2) == 0x480 &&
    offsetof(SceneAnimationVmView, unknown498) + 4 == 0x49c) ? 1 : -1];

void __cdecl SceneAnimationVmView::FormatRightAlignedText(COLORREF foreground,
    COLORREF shadow, int font, unsigned int spacing, const char *format, ...)
{
    unsigned int height = 17;
    if (unknown498[4] > 0) height = unknown498[4];
    char buffer[128];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    va_end(arguments);
    unsigned int length = static_cast<unsigned int>(strlen(buffer));
    AnimationSpriteView *selected = sprite;
    int solid = (flags2 >> 3) & 1;
    unsigned int halfAdvance = ((height - 1) * length) >> 1;
    int x = static_cast<int>(selected->width - halfAdvance);
    RenderSpriteText(height, buffer, font, selected->texture->texture, selected,
        x, foreground, shadow, solid, spacing);
    flags.value |= 1;
}
