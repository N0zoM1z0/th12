#include "SecondaryMotionStep.hpp"

void __stdcall AdvanceAndComposeSecondaryMotion(SecondaryMotionView *self)
{
    AdvanceSecondaryMotion(self);
    ComposeSecondaryMotion(self);
}
