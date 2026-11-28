#include "SessionObjectListServices.hpp"

extern "C" int __stdcall SessionObjectListProbe(int operation, int emitItems, int respectProtection)
{
    if (operation) return TransitionSessionObjects(emitItems, respectProtection);
    return ResetAndTransitionSessionObjects();
}
