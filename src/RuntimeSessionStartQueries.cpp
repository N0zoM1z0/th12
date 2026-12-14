#include "RuntimeSessionStartQueries.hpp"
#include "MainRuntime.hpp"

int __stdcall GetRuntimeSessionStartMode(const RuntimeSessionStartView *session)
{
    return session->mode;
}

unsigned int __cdecl GetRuntimeNewSessionValue()
{
    return reinterpret_cast<const RuntimeSessionStartMainView *>(&g_MainRuntime)->newSession;
}

int __cdecl IsRuntimeNewSessionValueClear()
{
    return reinterpret_cast<const RuntimeSessionStartMainView *>(&g_MainRuntime)->newSession == 0;
}
