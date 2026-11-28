#include "SceneAnimationVm.hpp"

// Actual VM and mixed variadic inputs remain independent. Address anchors in
// this diagnostic image are never executed.
extern "C" void __stdcall SceneVmTextProbe(SceneAnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int font, unsigned int spacing,
    const char *format, const char *text, int number)
{
    vm->FormatRightAlignedText(foreground, shadow, font, spacing, format,
        text, number, 2.5);
}
