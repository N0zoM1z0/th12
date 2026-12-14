#include "SessionSelectionIndex.hpp"
extern "C" int __stdcall SessionSelectionIndexProbe(const SessionSelectionIndexView *settings)
{
    return GetSessionSelectionIndex(settings);
}
