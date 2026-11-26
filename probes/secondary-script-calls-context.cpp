#include "SecondaryScriptCalls.hpp"

extern "C" int __stdcall SecondaryScriptCallsProbe(int kind, SecondaryManager *manager,
    SecondaryVm *destination, SecondaryVm *caller, int id, int skip, float delta)
{
    switch (kind)
    {
    case 0: return EnterSecondaryScriptFrame(destination, caller, skip);
    case 1: StartSecondaryThread(manager, id, skip); break;
    case 2: return UpdateSecondaryScripts(manager, delta);
    case 3: TraceSecondaryScript(id, delta); break;
    }
    return 0;
}
