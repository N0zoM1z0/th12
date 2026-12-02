#include "ReplayStartup.hpp"

// Real independent inputs plus the actual factory; never execute anchor images.
extern "C" ReplaySessionView *__stdcall ReplayStartupProbe(ReplaySessionView *self,
    int mode,const char *filename,int create)
{
    if(create)return CreateReplaySession(mode);
    if(StartReplaySession(self,mode,filename))return 0;
    return self;
}
