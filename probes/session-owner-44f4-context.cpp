#include "SessionOwner44f4Initialization.hpp"
// Unimplemented callbacks remain diagnostic address anchors; never run this PE.
extern "C" SessionListOwner44f4View *__stdcall SessionOwner44f4Probe(SessionListOwner44f4View *self,int create)
{
    if(create)return CreateSessionOwner44f4();
    if(InitializeSessionOwner44f4(self))return 0;
    return self;
}
