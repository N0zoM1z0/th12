#include "AnimationVmDirectEvent.hpp"
#include "AnimationVmEvents.hpp"

// The reviewed 409B75 caller passes an embedded animation VM at object+8h.
// Supply the same field relation and an independent event in this probe.
struct AnimationVmDirectEventProbeView
{
    unsigned char unknown000[8];
    AnimationEventVmView vm;
};

extern "C" void __stdcall AnimationVmDirectEventProbe(
    AnimationVmDirectEventProbeView *object, short event)
{
    NotifyAnimationVmDirectEvent(&object->vm, event);
}
