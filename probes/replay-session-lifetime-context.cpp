#include "ReplaySessionLifetime.hpp"
#include <new>

// Independent lifetime and channel inputs; diagnostic anchor PEs are not run.
extern "C" void __stdcall ReplaySessionLifetimeProbe(ReplaySessionView *session,
    ReplayFrameCursorView *cursor, int index, int operation)
{
    if (operation == 0) session->~ReplaySessionView();
    else if (operation == 1) session->ClearInputChannel(index);
    else if (operation == 2) new (cursor) ReplayFrameCursorView;
    else cursor->~ReplayFrameCursorView();
}
