#pragma once
#include "SecondaryScriptValues.hpp"

void __cdecl TraceSecondaryScript(...);
int __stdcall EnterSecondaryScriptFrame(SecondaryVm *self, SecondaryVm *caller, int skip);
void __stdcall StartSecondaryThread(SecondaryManager *self, int id, int skip);
int __stdcall UpdateSecondaryScripts(SecondaryManager *self, float delta);
// Complete interpreter source is maintained in SecondaryScriptExecution.cpp.
int __stdcall RunSecondaryScript(SecondaryVm *self, float delta);
