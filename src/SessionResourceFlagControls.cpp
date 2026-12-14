#include "SessionResourceFlagControls.hpp"

void SessionResourceFlagView::SetBit3(unsigned int value)
{
    bits.bit3 = value;
}

void SessionResourceFlagView::SetBit1(unsigned int value)
{
    bits.bit1 = value;
}

void __stdcall SetSessionResourceFlagBit0(SessionResourceFlagView *settings, unsigned int value)
{
    settings->flags ^= (settings->flags ^ value) & 1u;
}

unsigned int __stdcall GetSessionResourceFlagBit1(const SessionResourceFlagView *settings)
{
    return (settings->flags >> 1) & 1u;
}

void __stdcall ClearSessionResourceFlagBit2(SessionResourceFlagView *settings)
{
    settings->flags &= ~4u;
}
