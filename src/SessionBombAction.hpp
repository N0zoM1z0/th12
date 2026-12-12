#pragma once
#include "SessionLowerCleanup.hpp"

int __cdecl BeginSessionBombAction();

// Six independently reviewed startup boundaries. The individual
// implementations and the private LTCG register assignments remain open.
void __fastcall StartSessionBombMode0(SessionVmOwner43c4View *owner);
int __stdcall StartSessionBombMode1(SessionVmOwner43c4View *owner);
int __stdcall StartSessionBombMode2(SessionVmOwner43c4View *owner);
int __stdcall StartSessionBombMode3(SessionVmOwner43c4View *owner);
int __stdcall StartSessionBombMode4(SessionVmOwner43c4View *owner);
int __stdcall StartSessionBombMode5(SessionVmOwner43c4View *owner);
