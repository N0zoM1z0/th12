#pragma once
#include "SessionHostLifetime.hpp"

struct SessionRetainedAnimationStorageView;

int __stdcall UpdateSessionHost(SessionHostStorageView *host);
// 0041FCC0: a nonzero result tells the host to retire its current child.
int __stdcall ExecuteSessionRetainedAnimation(SessionRetainedAnimationStorageView *animation);
