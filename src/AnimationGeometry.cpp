#include "AnimationDrawingViews.hpp"
#include <math.h>

namespace
{
__forceinline CameraVector AddVector(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
__forceinline void AddToVector(CameraVector *destination, const CameraVector &value)
{
    destination->x += value.x;
    destination->y += value.y;
    destination->z += value.z;
}
}

float __stdcall FloorAnimationCoordinate(float value)
{
    return static_cast<float>(floor(static_cast<double>(value)));
}

void __stdcall BuildAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth)
{
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    float width = self->width * self->scaleX;
    float height = self->height * self->scaleY;
    if (self->parent)
    {
        width *= self->parent->scaleX;
        height *= self->parent->scaleY;
    }
    float halfHeight = static_cast<float>(height * 0.5);
    switch ((self->flags >> 19) & 3)
    {
    case 0:
        first->x = third->x = FloorAnimationCoordinate(static_cast<float>(
            self->offset.x + self->position.x + self->extraOffset.x -
            static_cast<float>(width * 0.5)));
        second->x = fourth->x = first->x + width;
        break;
    case 1:
        first->x = third->x = self->offset.x + self->position.x + self->extraOffset.x;
        second->x = fourth->x = self->offset.x + self->position.x + self->extraOffset.x + width;
        break;
    case 2:
        first->x = third->x = self->offset.x + self->position.x + self->extraOffset.x - width;
        second->x = fourth->x = self->offset.x + self->position.x + self->extraOffset.x;
        break;
    }
    switch ((self->flags >> 21) & 3)
    {
    case 0:
        first->y = second->y = FloorAnimationCoordinate(static_cast<float>(
            self->offset.y + self->position.y + self->extraOffset.y - halfHeight));
        third->y = fourth->y = first->y + height;
        break;
    case 1:
        first->y = second->y = self->offset.y + self->position.y + self->extraOffset.y;
        third->y = fourth->y = self->offset.y + self->position.y + self->extraOffset.y + height;
        break;
    case 2:
        first->y = second->y = self->offset.y + self->position.y + self->extraOffset.y - height;
        third->y = fourth->y = self->offset.y + self->position.y + self->extraOffset.y;
        break;
    }
    if (self->parent)
    {
        AddToVector(first, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(second, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(third, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(fourth, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
    }
    first->z = second->z = third->z = fourth->z =
        self->offset.z + self->position.z + self->extraOffset.z;
}

void __stdcall BuildUnroundedAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth)
{
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    float width = self->width * self->scaleX;
    float height = self->height * self->scaleY;
    if (self->parent)
    {
        width *= self->parent->scaleX;
        height *= self->parent->scaleY;
    }
    float halfHeight = static_cast<float>(height * 0.5);
    switch ((self->flags >> 19) & 3)
    {
    case 0:
        first->x = third->x = static_cast<float>(self->offset.x + self->position.x + self->extraOffset.x - static_cast<float>(width * 0.5));
        second->x = fourth->x = first->x + width;
        break;
    case 1:
        first->x = third->x = self->offset.x + self->position.x + self->extraOffset.x;
        second->x = fourth->x = self->offset.x + self->position.x + self->extraOffset.x + width;
        break;
    case 2:
        first->x = third->x = self->offset.x + self->position.x + self->extraOffset.x - width;
        second->x = fourth->x = self->offset.x + self->position.x + self->extraOffset.x;
        break;
    }
    switch ((self->flags >> 21) & 3)
    {
    case 0:
        first->y = second->y = static_cast<float>(self->offset.y + self->position.y + self->extraOffset.y - halfHeight);
        third->y = fourth->y = first->y + height;
        break;
    case 1:
        first->y = second->y = self->offset.y + self->position.y + self->extraOffset.y;
        third->y = fourth->y = self->offset.y + self->position.y + self->extraOffset.y + height;
        break;
    case 2:
        first->y = second->y = self->offset.y + self->position.y + self->extraOffset.y - height;
        third->y = fourth->y = self->offset.y + self->position.y + self->extraOffset.y;
        break;
    }
    if (self->parent)
    {
        AddToVector(first, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(second, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(third, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
        AddToVector(fourth, AddVector(AddVector(self->parent->position, self->parent->offset), self->parent->extraOffset));
    }
    first->z = second->z = third->z = fourth->z =
        self->offset.z + self->position.z + self->extraOffset.z;
}
