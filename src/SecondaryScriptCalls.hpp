#pragma once
#include "SecondaryScriptValues.hpp"

void __cdecl TraceSecondaryScript(...);
int __stdcall EnterSecondaryScriptFrame(SecondaryVm *self, SecondaryVm *caller, int skip);
void __stdcall StartSecondaryThread(SecondaryManager *self, int id, int skip);
int __stdcall UpdateSecondaryScripts(SecondaryManager *self, float delta);
// Reviewed native boundary; the full interpreter is not implemented here.
int __stdcall RunSecondaryScript(SecondaryVm *self, float delta);
