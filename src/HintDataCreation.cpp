#include "HintDataCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <new>
#include <string.h>

namespace
{
struct HintCreationSettingsView
{
    unsigned char unknown000[0x78];
    int markerStyle;
};
typedef char HintCreationSettingsOffset[offsetof(HintCreationSettingsView, markerStyle) == 0x78 ? 1 : -1];
}

HintDataView *__stdcall CreateRecordedHint(HintOwnerView *owner, const CameraVector *position, const char *text)
{
    HintDataView *hint = new HintDataView;
    HintListLink *tail = &owner->secondary[g_StageVariant];
    HintListLink *link = &hint->link;
    while (tail->next)
        tail = tail->next;
    if (tail->next)
    {
        link->next = tail->next;
        tail->next->previous = link;
    }
    tail->next = link;
    link->previous = tail;

    hint->remain = 30;
    // Copy all three coordinate words, including signed zero and NaN payloads.
    memcpy(&hint->x, position, sizeof(*position));
    strncpy(hint->text, text, 64);
    hint->align = 0;
    const volatile int &style = reinterpret_cast<const HintCreationSettingsView *>(&g_SessionSettings)->markerStyle;
    hint->base = style;
    hint->count = style ? g_SessionTransitionValue1 : g_SessionTransitionValue0;
    return hint;
}
