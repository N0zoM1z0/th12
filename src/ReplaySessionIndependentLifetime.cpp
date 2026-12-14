#include "ReplaySessionIndependentLifetime.hpp"
#include <new>

ReplaySessionView *__stdcall ConstructReplaySessionStorage(ReplaySessionView *storage)
{
    return new(storage) ReplaySessionView;
}

ReplaySessionView *__stdcall DeleteReplaySessionStorage(ReplaySessionView *session)
{
    session->~ReplaySessionView();
    ::operator delete(session);
    return session;
}
