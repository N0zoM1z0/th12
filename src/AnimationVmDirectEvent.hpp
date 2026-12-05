#pragma once

struct AnimationEventVmView;

// Notify the concrete VM callback, then publish the signed event field.
void __stdcall NotifyAnimationVmDirectEvent(AnimationEventVmView *vm, short event);
