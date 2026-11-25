#include "AnimationGeometryMode.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

namespace
{
// Physical VM fields consumed by the rotated draw path. The shared VM view
// intentionally does not give names to every animation/rendering field.
struct RotatedDrawVmView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x3c - 0x30];
    RotatedDrawVmView *parent;
    float scaleX, scaleY;
    unsigned char unknown048[0x58 - 0x48];
    float width, height;
    unsigned char unknown060[0x424 - 0x60];
    CameraVector position, offset, extraOffset;
    unsigned char unknown448[0x47c - 0x448];
    unsigned int flags;
};
typedef char RotatedDrawAngleOffset[(offsetof(RotatedDrawVmView, angle) == 0x2c) ? 1 : -1];
typedef char RotatedDrawPositionOffset[(offsetof(RotatedDrawVmView, position) == 0x424) ? 1 : -1];
typedef char RotatedDrawFlagsOffset[(offsetof(RotatedDrawVmView, flags) == 0x47c) ? 1 : -1];
}

// TH12 adds a parent angle, parent scale and parent XY translation to the
// four anchored local corners. Native FSINCOS lowering remains separate.
void __stdcall BuildRotatedAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth)
{
    const RotatedDrawVmView *self = reinterpret_cast<const RotatedDrawVmView *>(vm);
    float angle = self->angle;
    if (self->parent) angle += self->parent->angle;
    float cosine = static_cast<float>(cos(static_cast<double>(angle)));
    float sine = static_cast<float>(sin(static_cast<double>(angle)));
    float centerX = self->offset.x + self->position.x + self->extraOffset.x;
    float centerY = self->offset.y + self->position.y + self->extraOffset.y;
    float width = self->width * self->scaleX;
    float height = self->height * self->scaleY;
    if (self->parent)
    {
        centerX += self->parent->offset.x + self->parent->position.x + self->parent->extraOffset.x;
        centerY += self->parent->offset.y + self->parent->position.y + self->parent->extraOffset.y;
        width *= self->parent->scaleX;
        height *= self->parent->scaleY;
    }
    float firstY, secondY, thirdY, fourthY;
    float firstX, secondX, thirdX, fourthX;

    switch ((self->flags >> 19) & 3)
    {
    case 0:
        firstX = static_cast<float>(-width * 0.5);
        secondX = static_cast<float>(width * 0.5);
        thirdX = firstX;
        fourthX = static_cast<float>(width * 0.5);
        break;
    case 1:
        thirdX = 0.0f;
        firstX = thirdX;
        secondX = width;
        fourthX = width;
        break;
    case 2:
        firstX = -width;
        fourthX = 0.0f;
        secondX = fourthX;
        thirdX = firstX;
        break;
    }
    switch ((self->flags >> 21) & 3)
    {
    case 0:
        firstY = static_cast<float>(-height * 0.5);
        thirdY = static_cast<float>(height * 0.5);
        secondY = firstY;
        fourthY = thirdY;
        break;
    case 1:
        secondY = 0.0f;
        firstY = 0.0f;
        thirdY = height;
        fourthY = height;
        break;
    case 2:
        firstY = -height;
        fourthY = 0.0f;
        thirdY = 0.0f;
        secondY = firstY;
        break;
    }

    first->x = centerX + (cosine * firstX - sine * firstY);
    first->y = centerY + (cosine * firstY + sine * firstX);
    second->x = centerX + (secondX * cosine - secondY * sine);
    second->y = centerY + (secondY * cosine + secondX * sine);
    third->x = centerX + (thirdX * cosine - thirdY * sine);
    third->y = centerY + (thirdY * cosine + thirdX * sine);
    fourth->x = centerX + (fourthX * cosine - fourthY * sine);
    fourth->y = centerY + (fourthY * cosine + fourthX * sine);
    float z = self->offset.z + self->position.z + self->extraOffset.z;
    fourth->z = third->z = second->z = first->z = z;
}
