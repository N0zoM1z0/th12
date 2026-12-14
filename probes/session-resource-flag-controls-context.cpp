#include "SessionResourceFlagControls.hpp"

extern "C" unsigned int __stdcall SessionResourceFlagControlsProbe(
    int operation, unsigned int value, SessionResourceFlagView *settings)
{
    switch (operation)
    {
    case 0: settings->SetBit3(value); break;
    case 1: settings->SetBit1(value); break;
    case 2: SetSessionResourceFlagBit0(settings, value); break;
    case 3: return GetSessionResourceFlagBit1(settings);
    default: ClearSessionResourceFlagBit2(settings); break;
    }
    return 0;
}
