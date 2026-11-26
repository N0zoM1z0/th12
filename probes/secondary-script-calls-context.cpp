#include "SecondaryScriptInterpreter.hpp"

// Actual root path: scheduling calls execution; execution calls frame/start.
extern "C" int __stdcall SecondaryScriptCallsProbe(SecondaryManager *manager, float delta)
{
    return UpdateSecondaryScripts(manager, delta);
}
