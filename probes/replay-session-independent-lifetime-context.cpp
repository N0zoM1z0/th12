#include "ReplaySessionIndependentLifetime.hpp"

extern "C" ReplaySessionView *__stdcall ReplaySessionIndependentLifetimeProbe(
    ReplaySessionView *session, int operation)
{
    if(operation)
        return DeleteReplaySessionStorage(session);
    return ConstructReplaySessionStorage(session);
}
