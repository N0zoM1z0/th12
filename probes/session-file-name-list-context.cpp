#include "SessionFileNameList.hpp"

extern "C" int __stdcall SessionFileNameListProbe(SessionFileNameListView *owner)
{
    ClearSessionFileNameList(owner);
    return owner->count;
}
