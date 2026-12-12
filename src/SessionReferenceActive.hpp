#pragma once
#include "SessionReferencesLifetime.hpp"
#include "ReferenceEmitterRefresh.hpp"

// The native callback receiver begins eight bytes after the lifetime
// emitter-storage projection. The final callback occupies owner+8978h.
struct ReferenceActiveEmitter;
typedef void (__fastcall *ReferenceActiveEmitterCallback)(ReferenceActiveEmitter *);
struct ReferenceActiveEmitter
{
    int active;
    unsigned char unknown004[0x54-4];
    ReferenceEmitterPair position, previous;
    ReferenceEmitterPair offsets[7];
    unsigned char unknown09c[0xB0-0x9C];
    unsigned int animationId, auxiliaryAnimationId;
    unsigned char unknown0b8[0xd4-0xb8];
    unsigned int refresh, unknown0d8;
    ReferenceActiveEmitterCallback update;
    unsigned int unknown0e0;
};
typedef char ReferenceActiveEmitterLayout[(
    sizeof(ReferenceActiveEmitter) == 0xe4 &&
    offsetof(ReferenceActiveEmitter, position) == 0x54 &&
    offsetof(ReferenceActiveEmitter, previous) == 0x5c &&
    offsetof(ReferenceActiveEmitter, offsets) == 0x64 &&
    offsetof(ReferenceActiveEmitter, animationId) == 0xb0 &&
    offsetof(ReferenceActiveEmitter, refresh) == 0xd4 &&
    offsetof(ReferenceActiveEmitter, update) == 0xdc &&
    offsetof(SessionReferencesLifetimePrefixView, emitters) + 8 +
        7 * sizeof(ReferenceActiveEmitter) + offsetof(ReferenceActiveEmitter, update) == 0x8978
    ) ? 1 : -1];

extern const int g_ReferenceMoveDirections[18];
int __stdcall UpdateReferenceActiveState(SessionReferencesLifetimePrefixView *self);
void __stdcall BeginReferenceDefeatState(SessionReferencesLifetimePrefixView *self);
