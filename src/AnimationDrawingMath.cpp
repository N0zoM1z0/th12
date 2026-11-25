#include "AnimationDrawing.hpp"

void __stdcall SetAnimationUv(AnimationFloatPair *output, const CameraVector *point)
{
    output->x = static_cast<float>(point->x / 640.0);
    output->y = static_cast<float>(point->y / 480.0);
    if (output->x < 0.0f) output->x = 0.0f;
    if (output->y < 0.0f) output->y = 0.0f;
}

unsigned int __stdcall ScaleAnimationColorChannel(unsigned char value, unsigned char scale)
{
    unsigned int result = (static_cast<unsigned int>(value) * scale) >> 7;
    if (result >= 256) result = 255;
    return result;
}
