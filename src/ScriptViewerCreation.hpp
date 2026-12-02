#pragma once
#include "ScriptViewerLifetime.hpp"
#include "SessionHostState.hpp"

extern const char *g_SessionHostAssetTables[8][16];
int __fastcall ScriptViewerUpdateCallback(void *);
int __fastcall ScriptViewerDrawCallback(void *);
ScriptViewerLifetimeView *__cdecl CreateScriptViewer();
