#pragma once
#include "HintTextParsing.hpp"
#include <stddef.h>

struct HintDataView;
struct HintListLink
{
    HintDataView *data;
    HintListLink *next, *previous;
};

// Physical 88h hint record; names of the fields not consumed by the text
// reader remain deliberately open.
struct HintDataView
{
    float x, y, z;
    HintListLink link;
    int elapsed;
    char text[65];
    unsigned char unknown05d[3];
    int count, align, base, time, remain;
    unsigned int unknown074, unknown078;
    float scale, textWidth;
    union
    {
        unsigned int color;
        struct { unsigned char blue, green, red, alpha; } channels;
    };
    HintDataView();
};
struct HintOwnerView
{
    unsigned char unknown000[0x18];
    HintListLink primary[8], secondary[8];
    // This is only the observed list-bearing prefix of the owner.
};
typedef char HintDataLayout[(sizeof(HintDataView) == 0x88 &&
    offsetof(HintDataView, link) == 0xc && offsetof(HintDataView, elapsed) == 0x18 &&
    offsetof(HintDataView, text) == 0x1c && offsetof(HintDataView, count) == 0x60 &&
    offsetof(HintDataView, scale) == 0x7c && offsetof(HintDataView, color) == 0x84 &&
    offsetof(HintOwnerView, primary) == 0x18 && offsetof(HintOwnerView, secondary) == 0x78) ? 1 : -1];
extern HintKeyword g_HintAlignmentKeywords[3];
extern HintKeyword g_HintBaseKeywords[61];
void __stdcall ClearHintLists(HintOwnerView *owner);
int __stdcall LoadHintText(HintOwnerView *owner, const char *filename, int primaryOnly);
