#include "MainRuntimeMode.hpp"
#include "RuntimeSessionLifetime.hpp"

void __stdcall SetNextRuntimeMode(MainRuntimeView *runtime,int mode)
{
    SessionMainRuntimePrefixView *state=reinterpret_cast<SessionMainRuntimePrefixView *>(runtime);
    if(!(runtime->flags & 0x2000u)) state->mode=mode;
    else state->mode=2;
}
