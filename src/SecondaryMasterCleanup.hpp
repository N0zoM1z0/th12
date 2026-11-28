#pragma once

// Marks eligible master actors for the existing scheduler's later destruction.
// It does not unlink or delete them during this traversal.
void __cdecl RequestSecondaryMasterActorCleanup();

// Same deferred cleanup protocol, restricted to the actor's script base.
// The actual native tail forwards the master's advanced timer current value.
int __stdcall RequestSecondaryActorsByScriptCleanup(int scriptBase);
