#pragma once
#include "MenuJoystick.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationVmEvents.hpp"

// Partial views of the same native VM consumed by lookup, events and drawing.
struct MenuAnimationVmView
{
    unsigned int id;
    unsigned char unknown004[0x0c];
    AnimationBindingNodeView drawNode;
    unsigned char unknown018[0x3ea - 0x18];
    short scriptId;
    unsigned char unknown3ec[0x0c];
    AnimationDocumentView *file;
};
typedef char MenuAnimationVmOffsets[(offsetof(MenuAnimationVmView, drawNode) == 0x10 &&
    offsetof(MenuAnimationVmView, scriptId) == 0x3ea &&
    offsetof(MenuAnimationVmView, file) == 0x3f8) ? 1 : -1];

__forceinline MenuAnimationVmView *FindMenuAnimationChild(MenuJoystickView *self,
    RenderBatchView *renderer, int script)
{
    MenuAnimationVmView *parent = NULL;
    unsigned int id = self->rootVmId;
    if (id)
    {
        AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(renderer);
        for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
            if (node->vm->id == id) { parent = reinterpret_cast<MenuAnimationVmView *>(node->vm); break; }
        if (!parent)
            for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
                if (node->vm->id == id) { parent = reinterpret_cast<MenuAnimationVmView *>(node->vm); break; }
    }
    if (!parent) self->rootVmId = 0;
    for (AnimationBindingNodeView *node = &parent->drawNode; node; node = node->next)
    {
        MenuAnimationVmView *child = reinterpret_cast<MenuAnimationVmView *>(node->vm);
        if (child->scriptId == script || (script == -1 && child != parent))
            return child;
    }
    return NULL;
}
