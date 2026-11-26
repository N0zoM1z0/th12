#include "MenuAnimation.hpp"

namespace
{
__forceinline AnimationVmId ChildId(MenuJoystickView *self, RenderBatchView *renderer, short script)
{
    MenuAnimationVmView *parent = reinterpret_cast<MenuAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(self->rootVmId)));
    if (!parent) self->rootVmId = 0;
    for (AnimationBindingNodeView *node = &parent->drawNode; node; node = node->next)
    {
        MenuAnimationVmView *child = reinterpret_cast<MenuAnimationVmView *>(node->vm);
        if (child->scriptId == script) return AnimationVmId(child->id);
    }
    return AnimationVmId(0);
}
__forceinline void Digit(MenuJoystickView *self, RenderBatchView *renderer,
    int script, int binding, bool tens)
{
    AnimationVmId id = ChildId(self, renderer, static_cast<short>(script));
    MenuAnimationVmView *vm = reinterpret_cast<MenuAnimationVmView *>(FindAnimationVmById(renderer, id));
    if (vm)
    {
        int value = tens ? self->joystickBindings[binding] / 10 :
            self->joystickBindings[binding] % 10;
        BindAnimationSprite(vm->file, value + 0x2c, reinterpret_cast<AnimationVmView *>(vm));
    }
}
}

void __stdcall ApplyMenuJoystickBindings(MenuJoystickView *self)
{
    RenderBatchView *renderer = g_RenderBatch;
    Digit(self, renderer, 0x3b, 0, true);
    Digit(self, renderer, 0x3c, 0, false);
    Digit(self, renderer, 0x45, 0, true);
    Digit(self, renderer, 0x46, 0, false);
    Digit(self, renderer, 0x3d, 1, true);
    Digit(self, renderer, 0x3e, 1, false);
    Digit(self, renderer, 0x47, 1, true);
    Digit(self, renderer, 0x48, 1, false);
    Digit(self, renderer, 0x3f, 2, true);
    Digit(self, renderer, 0x40, 2, false);
    Digit(self, renderer, 0x49, 2, true);
    Digit(self, renderer, 0x4a, 2, false);
    Digit(self, renderer, 0x41, 3, true);
    Digit(self, renderer, 0x42, 3, false);
    Digit(self, renderer, 0x4b, 3, true);
    Digit(self, renderer, 0x4c, 3, false);
    Digit(self, renderer, 0x43, 4, true);
    Digit(self, renderer, 0x44, 4, false);
    Digit(self, renderer, 0x4d, 4, true);
    Digit(self, renderer, 0x4e, 4, false);
}
