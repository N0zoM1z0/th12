#include "SceneAnimationVm.hpp"
#include "SpriteText.hpp"

extern "C" void __stdcall SceneVmHintTextProbe(int operation, SceneAnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int font, int x, unsigned int spacing,
    const char *format, const char *text, int number)
{
    if (operation == 0)
        vm->FormatPositionedText(font, foreground, shadow, x, spacing, format, text, number, 2.5);
    else
        vm->FormatCenteredText(foreground, shadow, font, spacing, format, text, number, 2.5);
}
