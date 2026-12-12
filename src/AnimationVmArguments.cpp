#include "AnimationVmArguments.hpp"
#include "AnimationRandom.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline RandomStateView *RandomState(AnimationVmArgumentView *self)
{
    return (self->flags2 & 1) ? &g_PrimaryRandomState : &g_TextRandomState;
}
__forceinline AnimationVmGlobalArgumentView &Globals()
{
    return *reinterpret_cast<AnimationVmGlobalArgumentView *>(&g_MainRuntime);
}
}

double __stdcall ReadAnimationFloatArgument(AnimationVmArgumentView *self, float value)
{
    float randomResult;
    switch (static_cast<int>(value))
    {
    case 10000: return self->integers[0];
    case 10001: return self->integers[1];
    case 10002: return self->integers[2];
    case 10003: return self->integers[3];
    case 10004: return self->reals[0];
    case 10005: return self->reals[1];
    case 10006: return self->reals[2];
    case 10007: return self->reals[3];
    case 10008: return self->extraIntegers[0];
    case 10009: return self->extraIntegers[1];
    case 10011:
        randomResult = AnimationRandomUnit(RandomState(self));
        break;
    case 10012:
        randomResult = AnimationRandomSignedUnit(RandomState(self));
        break;
    case 10010:
        if (self->flags2 & 1)
            randomResult = AnimationRandomSignedRange(&g_PrimaryRandomState, 3.1415927410125732f);
        else
            randomResult = AnimationRandomSignedRange(&g_TextRandomState, 3.1415927410125732f);
        break;
    case 10013: return self->position.x;
    case 10014: return self->position.y;
    case 10015: return self->position.z;
    case 10023: return self->rotation.x;
    case 10024: return self->rotation.y;
    case 10025: return self->rotation.z;
    case 10016: return Globals().vector434.x;
    case 10017: return Globals().vector434.y;
    case 10018: return Globals().vector434.z;
    case 10019: return Globals().vector458.x;
    case 10020: return Globals().vector458.y;
    case 10021: return Globals().vector458.z;
    // VC9's x87 unsigned-to-float conversion retains the full word in ST0.
    case 10022: return static_cast<float>(RandomNext32(RandomState(self)));
    default: return value;
    }
    return randomResult;
}

int __stdcall ReadAnimationIntArgument(AnimationVmArgumentView *self, int value)
{
    switch (value)
    {
    case 10000: return self->integers[0];
    case 10001: return self->integers[1];
    case 10002: return self->integers[2];
    case 10003: return self->integers[3];
    case 10004: return static_cast<int>(self->reals[0]);
    case 10005: return static_cast<int>(self->reals[1]);
    case 10006: return static_cast<int>(self->reals[2]);
    case 10007: return static_cast<int>(self->reals[3]);
    case 10008: return self->extraIntegers[0];
    case 10009: return self->extraIntegers[1];
    case 10022: return static_cast<int>(RandomNext32(RandomState(self)));
    default: return value;
    }
}

float *__stdcall AnimationFloatDestination(AnimationVmArgumentView *self, float *argument)
{
    switch (static_cast<int>(*argument))
    {
    case 10004: return &self->reals[0];
    case 10005: return &self->reals[1];
    case 10006: return &self->reals[2];
    case 10007: return &self->reals[3];
    case 10013: return &self->position.x;
    case 10014: return &self->position.y;
    case 10015: return &self->position.z;
    case 10023: return &self->rotation.x;
    case 10024: return &self->rotation.y;
    case 10025: return &self->rotation.z;
    default: return argument;
    }
}

int *__stdcall AnimationIntDestination(AnimationVmArgumentView *self, int *argument)
{
    switch (*argument)
    {
    case 10000: return &self->integers[0];
    case 10001: return &self->integers[1];
    case 10002: return &self->integers[2];
    case 10003: return &self->integers[3];
    case 10008: return &self->extraIntegers[0];
    case 10009: return &self->extraIntegers[1];
    default: return argument;
    }
}
