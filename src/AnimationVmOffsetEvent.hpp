#pragma once

struct AnimationEventVmView;

// The event selector is increased by seven, then narrowed to the VM's
// signed 16-bit event representation before notification.
void __stdcall NotifyAnimationVmOffsetEvent(AnimationEventVmView *vm, int selector);
