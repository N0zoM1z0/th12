#include "SessionObjectTransition.hpp"
#include "LaserDataConstruction.hpp"

// Address/ABI diagnostic only; no synthetic replacement for an owned provider.
extern "C" int __stdcall SessionObjectTransitionProbe(int family,
    SessionObjectTransitionView *object, int emitItems, int respectProtection)
{
    switch (family)
    {
    case 0: return reinterpret_cast<LaserLineInf *>(object)->LaserLineInf::Transition(
        emitItems, respectProtection);
    case 1: return object->TransitionClippedLine(emitItems, respectProtection);
    case 2: return object->TransitionNodes(emitItems, respectProtection);
    }
    return 0;
}
