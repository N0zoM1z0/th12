#pragma once
#include "RuntimeSessionStart.hpp"

int __stdcall GetRuntimeSessionStartMode(const RuntimeSessionStartView *session);
unsigned int __cdecl GetRuntimeNewSessionValue();
int __cdecl IsRuntimeNewSessionValueClear();
