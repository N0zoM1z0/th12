#include "SessionSelectionIndex.hpp"

int __stdcall GetSessionSelectionIndex(const SessionSelectionIndexView *settings)
{
    return static_cast<int>(static_cast<unsigned int>(settings->primarySelection) * 2u + static_cast<unsigned int>(settings->secondarySelection));
}
