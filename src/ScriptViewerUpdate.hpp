#pragma once
#include "ScriptViewerLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeWorkerStart.hpp"
#include "MainRuntimeMode.hpp"

int __fastcall ScriptViewerUpdateCallback(void *context);
void __stdcall SuspendScriptViewerOwner(SessionTaskChainsPrefixView *owner);
void __cdecl SuspendScriptViewerReferences();
// Fixed no-argument native services at436100 and41D560. Their complete bodies
// remain independent source obligations; no substitute implementation is used.
void __cdecl ResetScriptViewerReferences();
void __cdecl SuspendScriptViewerHost();
void __cdecl ReleaseSessionOwner43c4();
void __cdecl ReleaseSessionOwner4524();
