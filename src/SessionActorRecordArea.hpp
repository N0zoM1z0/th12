#pragma once
#include "SessionActorRecordCleanup.hpp"
#include <stddef.h>

// Observed fields of the existing 9F8h records, without changing construction
// or asserting nominal member types for the intervening storage.
struct SessionActorRecordAreaFields
{
    unsigned int flags;
    int filterValue;
    unsigned char unknown008[0x4bc - 8];
    CameraVector position;
    unsigned char unknown4c8[0x14];
    float width, height;
    unsigned char unknown4e4[0x53c - 0x4e4];
    int value53c;
    unsigned char unknown540[0x9f6 - 0x540];
    short variant;
};
typedef char SessionRecordAreaLayout[(
    sizeof(SessionActorRecordAreaFields) == 0x9f8 &&
    offsetof(SessionActorRecordAreaFields, position) == 0x4bc &&
    offsetof(SessionActorRecordAreaFields, width) == 0x4dc &&
    offsetof(SessionActorRecordAreaFields, value53c) == 0x53c &&
    offsetof(SessionActorRecordAreaFields, variant) == 0x9f6) ? 1 : -1];

int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,
    float radius, int emitItems, int filter);
int __stdcall MarkSessionActorRecordsInRectangle(int emitItems);

// Canonical table extents/data ownership remain open. Native code indexes these
// three color tables by the record's signed short variant without a bound check.
extern unsigned int g_SessionRecordSmallSpriteColors[];
extern unsigned int g_SessionRecordMediumSpriteColors[];
extern unsigned int g_SessionRecordLargeSpriteColors[];
