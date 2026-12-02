#include "ReplayMenuSlotRead.hpp"
// Independent receiver and filename; diagnostic image is never executed.
extern "C" int __stdcall ReplayMenuSlotReadProbe(ReplaySessionView *self,const char *filename)
{return ReadReplayMenuSlot(self,filename);}
