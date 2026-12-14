#pragma once
#include "RuntimeSessionStart.hpp"

// The independently accessed +A0h word of the session settings allocation.
// Its nominal original type is unknown; the global instance aliases the
// existing g_StageResourceFlags word, rather than owning a second global.
struct SessionResourceFlagView
{
    unsigned char unknown000[0xa0];
    union
    {
        unsigned int flags;
        struct
        {
            unsigned int bit0 : 1;
            unsigned int bit1 : 1;
            unsigned int bit2 : 1;
            unsigned int bit3 : 1;
            unsigned int remaining : 28;
        } bits;
    };

    void SetBit3(unsigned int value);
    void SetBit1(unsigned int value);
};
typedef char SessionResourceFlagLayout[
    (offsetof(SessionResourceFlagView, flags) == 0xa0 &&
     sizeof(SessionResourceFlagView) <= sizeof(RuntimeSessionStartSettingsView)) ? 1 : -1];

void __stdcall SetSessionResourceFlagBit0(SessionResourceFlagView *settings, unsigned int value);
unsigned int __stdcall GetSessionResourceFlagBit1(const SessionResourceFlagView *settings);
void __stdcall ClearSessionResourceFlagBit2(SessionResourceFlagView *settings);
