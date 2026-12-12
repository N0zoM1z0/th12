#pragma once
#include "SessionReferencesLifetime.hpp"

int DrawSessionReferences(SessionReferencesLifetimePrefixView *self);
// The actual update service436BA0 consumes one stack receiver and returns RET4.
// Its full state machine is maintained in SessionReferencesUpdate.cpp.
int __stdcall UpdateSessionReferences(SessionReferencesLifetimePrefixView *self);
int __fastcall SessionReferencesUpdateCallback(void *context);
int __fastcall SessionReferencesDrawCallback(void *context);
