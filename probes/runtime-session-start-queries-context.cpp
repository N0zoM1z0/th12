#include "RuntimeSessionStartQueries.hpp"

extern "C" unsigned int __stdcall RuntimeSessionStartQueriesProbe(
    int operation, const RuntimeSessionStartView *session)
{
    if (operation == 0)
        return GetRuntimeSessionStartMode(session);
    if (operation == 1)
        return GetRuntimeNewSessionValue();
    return IsRuntimeNewSessionValueClear();
}
