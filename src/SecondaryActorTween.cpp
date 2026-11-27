#include "SecondaryActorTween.hpp"

// Reuse the natural pair implementation after complete native-copy review.
// Keep separate emitted owners: actor's factor call binds 41C3B0, not 459360.
namespace
{
__forceinline void SetTweenTimer(StageTimerView *self, int frame)
{
    if (!(self->flags & 1))
    {
        self->fraction = 0.0f;
        self->current = 0;
        self->previous = -999999;
        self->scale = &g_AnimationTimeScale;
        self->flags |= 1;
    }
    self->current = frame;
    self->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    self->fraction = static_cast<float>(frame);
}
__forceinline AnimationFloatPair Add(const AnimationFloatPair &left, const AnimationFloatPair &right)
{ return AnimationFloatPair(left.x + right.x, left.y + right.y); }
__forceinline float AddFloat(float left, float right) { return left + right; }
__forceinline AnimationFloatPair Subtract(const AnimationFloatPair &left, const AnimationFloatPair &right)
{ return AnimationFloatPair(left.x - right.x, left.y - right.y); }
__forceinline AnimationFloatPair Scale(const AnimationFloatPair &value, float scale)
{ return AnimationFloatPair(value.x * scale, value.y * scale); }
__forceinline AnimationFloatPair operator+(const AnimationFloatPair &left, const AnimationFloatPair &right)
{ return AnimationFloatPair(left.x + right.x, left.y + right.y); }
__forceinline AnimationFloatPair operator*(const AnimationFloatPair &value, float scale)
{ return AnimationFloatPair(value.x * scale, value.y * scale); }
__forceinline AnimationFloatPair operator*(float scale, const AnimationFloatPair &value)
{ return AnimationFloatPair(scale * value.x, scale * value.y); }
}

AnimationFloatPair __stdcall StepSecondaryActorPairTween(AnimationFloatPairTween *self)
{
    if (self->duration > 0)
    {
        AdvanceStageTimer(&self->time);
        if (self->time.current >= self->duration)
        {
            SetTweenTimer(&self->time, self->duration);
            self->duration = 0;
            if (self->mode != 7) return self->target;
            return self->initial;
        }
    }
    if (self->mode == 7)
    {
        AnimationFloatPair previous = self->initial;
        self->initial = Add(previous, self->target);
        return self->initial;
    }
    if (self->mode == 17)
    {
        AnimationFloatPair previous = self->initial;
        self->initial = Add(previous, self->control2);
        float updatedControl2X = AddFloat(self->target.x, self->control2.x);
        float updatedControl2Y = AddFloat(self->control2.y, self->target.y);
        AnimationFloatPair updatedControl2(updatedControl2X, updatedControl2Y);
        self->control2 = updatedControl2;
        return self->initial;
    }
    if (self->mode == 8)
    {
        float progress = self->time.fraction / self->duration;
        float a = static_cast<float>((2.0 * progress + 1.0) * ((progress - 1.0) * (progress - 1.0)));
        float b = static_cast<float>((3.0 - 2.0 * progress) * (progress * progress));
        float c = static_cast<float>((1.0 - progress) * (1.0 - progress) * progress);
        float d = static_cast<float>((progress - 1.0) * progress * progress);
        AnimationFloatPair result = self->initial * a + self->target * b + self->control1 * c + d * self->control2;
        return result;
    }
    float factor = SecondaryActorPairTweenFactor(self);
    AnimationFloatPair result = Add(Scale(Subtract(self->target, self->initial), factor), self->initial);
    return result;
}

float __stdcall SecondaryActorPairTweenFactor(AnimationFloatPairTween *self)
{
    float progress = self->time.fraction / self->duration;
    unsigned int curve = static_cast<unsigned int>(self->mode) - 1;
    return curve <= 15 ? EvaluateStageEasing(curve, progress) : progress;
}
