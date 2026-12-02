#pragma once
#include "SessionLowerCleanup.hpp"

// Native registered services; their underlying update owner remains unsourced.
int __fastcall SessionOwner43c4UpdateCallback(void *context);
int __fastcall SessionOwner43c4DrawCallback(void *context);
int __stdcall InitializeSessionOwner43c4(SessionVmOwner43c4View *);
SessionVmOwner43c4View *__cdecl CreateSessionOwner43c4();
