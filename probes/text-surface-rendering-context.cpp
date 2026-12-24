#include "TextSurfaceRendering.hpp"
#include "SceneAnimationVm.hpp"

// The renderers are reached only through their real sprite-text callers, and
// the real workspace and font creators stay linked. This diagnostic
// address-anchor image is never executed.
extern "C" int __stdcall TextSurfaceRenderingProbe(int kind, int font,
    const char *text, int x, SceneAnimationVmView *vm, D3DFORMAT format,
    COLORREF foreground, COLORREF shadow, int number,
    unsigned int spacing)
{
    switch (kind)
    {
    case 0: InitializeTextResources(); break;

    case 1: return CreateTextSurface(format);
    // Real callers mostly pass the large gothic font and fixed colours; the
    // retained interpreter passes a flag bit and a table colour.
    case 2: vm->FormatPositionedText(0, 0xffffff, 0, 0, 0, " "); break;
    case 3: vm->FormatPositionedText(0, foreground, 0, 0, 0, "%s", text); break;
    case 4: vm->FormatPositionedText(font, foreground, shadow, x, spacing, text); break;
    case 5: vm->FormatRightAlignedText(foreground, shadow, font, spacing, "%s%d", text, number); break;
    default: vm->FormatCenteredText(foreground, shadow, font, spacing, "%s%d", text, number); break;
    }
    return 0;
}
