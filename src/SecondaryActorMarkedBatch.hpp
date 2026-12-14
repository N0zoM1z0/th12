#pragma once

// Independent master-list operations on actors with state flag 0x400.
int __cdecl SubtractMarkedSecondaryActorCounters();
int __cdecl RequestMarkedSecondaryActorState();
int __cdecl TransitionMarkedSecondaryActors();
