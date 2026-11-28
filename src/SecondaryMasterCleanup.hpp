#pragma once

// Marks eligible master actors for the existing scheduler's later destruction.
// It does not unlink or delete them during this traversal.
void __cdecl RequestSecondaryMasterActorCleanup();
