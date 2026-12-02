#include "SessionReferencesDrawing.hpp"

// Retain the real registered interfaces and an independent ordinary draw call.
extern "C" int __stdcall SessionReferencesDrawingProbe(
    SessionReferencesLifetimePrefixView *self,
    SessionReferencesLifetimePrefixView *other,ChainCallback *callbacks)
{
    callbacks[0]=SessionReferencesUpdateCallback;
    callbacks[1]=SessionReferencesDrawCallback;
    return DrawSessionReferences(self)+SessionReferencesDrawCallback(other);
}
