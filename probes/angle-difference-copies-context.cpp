// Independent selector and angles keep each owner out of line.
#include "AngleDifferenceCopies.hpp"
extern "C" float __stdcall AngleDifferenceCopiesProbe(int kind, float target, float current)
{
    if (kind == 0) return SecondaryDamageAngleDifference(target, current);
    if (kind == 1) return SessionActorRecordAngleDifference(target, current);
    return SecondaryShotAngleDifference(target, current);
}
