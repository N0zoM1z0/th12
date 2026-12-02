#include "SessionOwner43d4Initialization.hpp"
extern "C" SessionFileOwner43d4View *__stdcall SessionOwner43d4Probe(SessionFileOwner43d4View *self,int create)
{
    if(create)return CreateSessionOwner43d4();
    if(InitializeSessionOwner43d4(self))return 0;
    return self;
}
