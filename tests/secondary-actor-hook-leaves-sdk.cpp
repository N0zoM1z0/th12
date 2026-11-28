#include "SecondaryActorInstructionHooks.hpp"
#include <assert.h>

extern "C" ActorInstructionPair *WINAPI D3DXVec2Normalize(
    ActorInstructionPair *out,const ActorInstructionPair *value)
{
    typedef ActorInstructionPair *(WINAPI *Function)(ActorInstructionPair *,const ActorInstructionPair *);
    static HMODULE module=LoadLibraryA("d3dx9_40.dll");
    assert(module);
    static Function function=reinterpret_cast<Function>(GetProcAddress(module,"D3DXVec2Normalize"));
    assert(function);
    return function(out,value);
}
