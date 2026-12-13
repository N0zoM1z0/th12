#include "ReferenceEmitterMotion.hpp"
#include "SessionReferenceActive.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryRibbonMath.hpp"
#include "RecordPolarPairs.hpp"
#include "AngleMath.hpp"
#include <math.h>

namespace
{
struct EmitterPolarSetting
{
    float angle, radius;
};
struct ReferenceEmitterMotionFields
{
    unsigned char unknown000[0x1c];
    EmitterPolarSetting polar[7];
    ReferenceEmitterPair position, previous;
    unsigned char unknown064[0xa8 - 0x64];
    float angle;
    unsigned char unknown0ac[0xd0 - 0xac];
    int index;
    unsigned int refresh, wrapFlags;
};
struct ReferenceEmitterVelocityFields
{
    unsigned char unknown000[0x9a0];
    CameraVector velocity, previousVelocity;
};
typedef char ReferenceEmitterMotionLayout[(
    offsetof(ReferenceEmitterMotionFields, polar) == 0x1c &&
    offsetof(ReferenceEmitterMotionFields, position) == 0x54 &&
    offsetof(ReferenceEmitterMotionFields, angle) == 0xa8 &&
    offsetof(ReferenceEmitterMotionFields, index) == 0xd0 &&
    offsetof(ReferenceEmitterMotionFields, refresh) == 0xd4 &&
    offsetof(ReferenceEmitterMotionFields, wrapFlags) == 0xd8 &&
    offsetof(ReferenceEmitterVelocityFields, previousVelocity) == 0x9ac) ? 1 : -1];

__forceinline int SubtractQuantized(int base, int offset)
{
    return static_cast<int>(static_cast<unsigned int>(base) - static_cast<unsigned int>(offset));
}
}

__declspec(noinline) void __stdcall UpdateReferenceOrbitingEmitter(ReferenceActiveEmitter *emitter)
{
    ReferenceEmitterMotionFields &fields = *reinterpret_cast<ReferenceEmitterMotionFields *>(emitter);
    ReferenceEmitterOwnerTailView *tail = reinterpret_cast<ReferenceEmitterOwnerTailView *>(g_SecondaryActorReferences);
    float radius = !tail->offsetSet ? 64.0f : 24.0f;
    PolarPair004393D0 offset;
    offset.SetPolar(fields.angle, radius);
    int x = static_cast<int>(offset.x * -128.0);
    int y = static_cast<int>(offset.y * -128.0);
    SecondaryReferenceStateView *reference = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    fields.position.x = SubtractQuantized(reference->quantizedX, x);
    fields.position.y = SubtractQuantized(reference->quantizedY, y);
    fields.angle = NormalizeAngle(static_cast<float>(fields.angle + 0.10471975803375244));
    if (fields.position.x < -0x6600)
    {
        fields.wrapFlags |= 1;
        fields.refresh = 1;
        fields.position.x += 0xcc00;
        return;
    }
    if (fields.position.x > 0x6600)
    {
        fields.position.x -= 0xcc00;
        fields.wrapFlags |= 1;
        fields.refresh = 1;
        return;
    }
    if (fields.wrapFlags & 1)
        fields.refresh = 1;
    fields.wrapFlags &= ~1u;
}

__declspec(noinline) void __stdcall UpdateReferenceTrailingEmitter(ReferenceActiveEmitter *emitter)
{
    ReferenceEmitterMotionFields &fields = *reinterpret_cast<ReferenceEmitterMotionFields *>(emitter);
    SecondaryActorReferencesView *owner = g_SecondaryActorReferences;
    ReferenceEmitterOwnerTailView &tail = *reinterpret_cast<ReferenceEmitterOwnerTailView *>(owner);
    ReferenceEmitterVelocityFields &movement = *reinterpret_cast<ReferenceEmitterVelocityFields *>(owner);
    if (!fields.index && !tail.offsetSet &&
        (fabs(movement.velocity.x) > 0.0010000000474974513f ||
         fabs(movement.velocity.y) > 0.0010000000474974513f))
    {
        float target = static_cast<float>(atan2(static_cast<double>(movement.previousVelocity.y),
            static_cast<double>(movement.previousVelocity.x)));
        float difference = NormalizeAngle(SecondaryRibbonSegmentAngleDifference(target, tail.angle));
        if (fabs(difference) < 0.19634954631328583)
            tail.angle = target;
        else
        {
            difference = NormalizeAngle(SecondaryRibbonSegmentAngleDifference(target, tail.angle));
            // Capture each normalized step before adding the shared angle.
            float adjusted;
            if (fabs(difference) < 0.7853981852531433)
            {
                float step = static_cast<float>(difference / 3.0);
                adjusted = NormalizeAngle(step) + tail.angle;
            }
            else
            {
                float step = static_cast<float>(difference / 5.0);
                adjusted = NormalizeAngle(step) + tail.angle;
            }
            tail.angle = NormalizeAngle(adjusted);
        }
    }
    float angle = NormalizeAngle(fields.polar[tail.offsetSet].angle + tail.angle);
    fields.angle = angle;
    PolarPair004393D0 offset;
    offset.SetPolar(angle, fields.polar[tail.offsetSet].radius);
    int x = static_cast<int>(offset.x * -128.0);
    int y = static_cast<int>(offset.y * -128.0);
    SecondaryReferenceStateView *reference = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    fields.position.x = SubtractQuantized(reference->quantizedX, x);
    fields.position.y = SubtractQuantized(reference->quantizedY, y);
}
