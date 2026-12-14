#pragma once
#include "Chain.hpp"

// Independent allocation-and-registration wrappers. Each returns the
// allocated element, not the registration callback's status.
ChainElement *__stdcall RegisterEnabledRuntimeUpdate(ChainCallback callback, int priority, void *context);
ChainElement *__stdcall RegisterEnabledRuntimeDraw(ChainCallback callback, int priority, void *context);
ChainElement *__stdcall RegisterDisabledRuntimeUpdate(ChainCallback callback, int priority, void *context);
ChainElement *__stdcall RegisterDisabledRuntimeDraw(ChainCallback callback, int priority, void *context);
