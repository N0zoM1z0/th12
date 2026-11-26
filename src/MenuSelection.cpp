#include "MenuSelection.hpp"

void __stdcall PushMenuSelection(MenuSelectionView *self)
{
    self->savedCurrent[self->depth] = self->position.current;
    self->savedCount[self->depth] = self->position.count;
    ++self->depth;
    self->excludedCount = 0;
    if (self->depth >= 16) self->depth = 15;
}

void __stdcall PopMenuSelection(MenuSelectionView *self)
{
    --self->depth;
    if (self->depth < 0) self->depth = 0;
    self->position.current = self->savedCurrent[self->depth];
    self->position.count = self->savedCount[self->depth];
    self->excludedCount = 0;
}

int __stdcall MoveMenuSelection(MenuSelectionView *self, int amount)
{
    int count = self->position.count;
    if (count > 0)
    {
        int excludedCount = self->excludedCount;
    Advance:
        self->position.current = static_cast<int>(
            static_cast<unsigned int>(self->position.current) + amount);
        while (self->position.current >= count)
        {
            if (self->wrapEnabled) self->position.current -= count;
            else self->position.current = count - 1;
        }
        while (self->position.current < 0)
        {
            if (self->wrapEnabled) self->position.current += count;
            else self->position.current = 0;
        }
        for (int i = 0; i < excludedCount; ++i)
            if (self->excluded[i] == self->position.current) goto Advance;
    }
    return self->position.current;
}
