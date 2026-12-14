#pragma once
#include "ReplaySessionLifetime.hpp"

// Standalone construction/deleting owners. Their original callers are open.
ReplaySessionView *__stdcall ConstructReplaySessionStorage(ReplaySessionView *storage);
ReplaySessionView *__stdcall DeleteReplaySessionStorage(ReplaySessionView *session);
