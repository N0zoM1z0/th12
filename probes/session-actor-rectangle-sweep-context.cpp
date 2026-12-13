#include "SessionActorRectangleSweep.hpp"
// The real owner calls both complete sweep bodies; retain a variable caller.
extern "C" int __stdcall SessionActorRectangleSweepProbe(SessionVmOwner43c4View *owner)
{
    return SweepSessionOwner43c4Rectangle(owner);
}
