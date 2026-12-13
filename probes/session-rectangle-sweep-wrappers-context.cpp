#include "SessionRectangleSweepWrappers.hpp"
extern "C" int __stdcall SessionRectangleSweepWrappersProbe(SessionVmOwner43c4View *owner,int full)
{ return full?SweepSessionFullRectangle():SweepSessionExpandingRectangle(owner); }
