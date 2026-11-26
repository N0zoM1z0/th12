#pragma once
#include "CameraVector.hpp"
#include <stddef.h>

struct SecondaryActorConstructionView;
struct SecondaryActorReferencesView;

// Partial physical projection of the same reference owner used by lifetime
// cleanup. Its complete allocation and original nominal identity remain open.
struct SecondaryReferenceStateView
{
    unsigned char unknown000[0x97c];
    CameraVector position;
    int quantizedX, quantizedY;
    unsigned char unknown990[0x8334 - 0x990];
    unsigned int refresh0;
    unsigned char unknown8338[0x8418 - 0x8338];
    unsigned int refresh1;
    unsigned char unknown841c[0x84fc - 0x841c];
    unsigned int refresh2;
    unsigned char unknown8500[0x85e0 - 0x8500];
    unsigned int refresh3;
    unsigned char unknown85e4[0x86c4 - 0x85e4];
    unsigned int refresh4;
    unsigned char unknown86c8[0x87a8 - 0x86c8];
    unsigned int refresh5;
    unsigned char unknown87ac[0x888c - 0x87ac];
    unsigned int refresh6;
    unsigned char unknown8890[0x8970 - 0x8890];
    unsigned int refresh7;
    unsigned char unknown8974[0x8980 - 0x8974];
    SecondaryActorConstructionView *tracked;
    unsigned char trackingLocked;
    unsigned char unknown8985[0xc404 - 0x8985];
    int status;
    unsigned char unknownc408[0xc414 - 0xc408];
    unsigned int flags;
};
typedef char ReferencePositionOffset[(offsetof(SecondaryReferenceStateView, position) == 0x97c) ? 1 : -1];
typedef char ReferenceQuantizedOffset[(offsetof(SecondaryReferenceStateView, quantizedX) == 0x988) ? 1 : -1];
typedef char ReferenceRefreshOffset[(offsetof(SecondaryReferenceStateView, refresh7) == 0x8970) ? 1 : -1];
typedef char ReferenceTrackingOffset[(offsetof(SecondaryReferenceStateView, tracked) == 0x8980) ? 1 : -1];
typedef char ReferenceLockOffset[(offsetof(SecondaryReferenceStateView, trackingLocked) == 0x8984) ? 1 : -1];
typedef char ReferenceStatusOffset[(offsetof(SecondaryReferenceStateView, status) == 0xc404) ? 1 : -1];
typedef char ReferenceFlagsOffset[(offsetof(SecondaryReferenceStateView, flags) == 0xc414) ? 1 : -1];
extern SecondaryActorReferencesView *g_SecondaryActorReferences;

void __stdcall QuantizeSecondaryReferencePosition(const CameraVector *position);
void __stdcall SetSecondaryReferenceRefreshFlags(SecondaryReferenceStateView *self);
void __fastcall TrackSecondaryActor(SecondaryActorConstructionView *self);
int __stdcall SecondaryActorReferenceStatus();
