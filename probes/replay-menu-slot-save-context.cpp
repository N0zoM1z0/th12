#include "ReplayMenuSlotSave.hpp"
extern "C" int __stdcall ReplayMenuSlotSaveProbe(const char *filename,const char *name,int finish)
{return SaveReplayMenuSlot(filename,name,finish);}
