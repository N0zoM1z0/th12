#include "AngleDifferenceCopies.hpp"

#define WRAPPED_ANGLE_DIFFERENCE(target, current)                                         \
    if (target - current > static_cast<double>(3.1415927f))                               \
        return static_cast<float>(target - (current + static_cast<double>(6.2831855f)));  \
    if (current - target > static_cast<double>(3.1415927f))                               \
        return static_cast<float>(target - (current - static_cast<double>(6.2831855f)));  \
    return target - current;

// Caller: the damage area update at 00407B80.
float __stdcall SecondaryDamageAngleDifference(float target, float current)
{
    WRAPPED_ANGLE_DIFFERENCE(target, current)
}

// Caller: the record homing control at 0040C170.
float __stdcall SessionActorRecordAngleDifference(float target, float current)
{
    WRAPPED_ANGLE_DIFFERENCE(target, current)
}

// Caller: the shot steering update at 0043A480.
float __stdcall SecondaryShotAngleDifference(float target, float current)
{
    WRAPPED_ANGLE_DIFFERENCE(target, current)
}
