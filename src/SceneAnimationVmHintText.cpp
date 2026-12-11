#include "SceneAnimationVm.hpp"
#include "SpriteText.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void __cdecl SceneAnimationVmView::FormatPositionedText(int font,
    COLORREF foreground, COLORREF shadow, int x, unsigned int spacing,
    const char *format, ...)
{
    unsigned int height = unknown498[4];
    char buffer[128];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    va_end(arguments);
    AnimationSpriteView *selected = sprite;
    int solid = (flags2 >> 3) & 1;
    RenderSpriteText(height, buffer, font, selected->texture->texture, selected,
        x, foreground, shadow, solid, spacing);
    flags.value |= 1;
}

void __cdecl SceneAnimationVmView::FormatCenteredText(COLORREF foreground,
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
    unsigned int quarterAdvance = ((height - 1) * length) >> 2;
    int x = static_cast<int>(static_cast<unsigned int>(static_cast<int>(selected->width) / 2) - quarterAdvance);
    RenderSpriteText(height, buffer, font, selected->texture->texture, selected,
        x, foreground, shadow, solid, spacing);
    flags.value |= 1;
}
