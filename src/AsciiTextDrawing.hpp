#pragma once
#include "AsciiSceneCallbacks.hpp"
#include "AsciiTextQueue.hpp"

// Actual two-stack-input/RET8 request renderer at 004018F0. Its result is not
// consumed by the pass owner; its implementation remains a separate owner.
void __stdcall DrawAsciiTextRequest(AsciiSceneView *self, AsciiQueuedText *request);
