#include "JoystickInput.hpp"

InputBindingDefaultsView *InputBindingDefaultsView::InitializeInputBindingDefaults()
{
    bindings.fire = 0;
    bindings.bomb = 1;
    bindings.slow = 2;
    bindings.skip = 3;
    bindings.pause = 4;
    bindings.unknown008[0] = -1;
    bindings.unknown008[1] = -1;
    bindings.unknown008[2] = -1;
    bindings.unknown008[3] = -1;
    return this;
}
