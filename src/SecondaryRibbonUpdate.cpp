#include "SecondaryRibbonEffect.hpp"
#include "SecondaryRibbonMath.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(atan2, fabs)

static inline float RibbonDirection(const CameraVector &to, const CameraVector &from)
{
    float y = to.y - from.y;
    float x = to.x - from.x;
    return static_cast<float>(atan2(static_cast<double>(y), static_cast<double>(x)));
}

int __fastcall UpdateSecondaryRibbonEffect(SceneAnimationVmView *vm)
{
    SecondaryRibbonEffectView *effect =
        static_cast<SecondaryRibbonEffectView *>(vm->generatedVertices);
    if (effect->time.current < 30000)
    {
        for (int index = 11; index > 0; --index)
            effect->history[index] = effect->history[index - 1];
        SecondaryMotionView &motion = effect->motion;
        if (!(motion.flags & 1))
        {
            reinterpret_cast<SecondaryMotionPair *>(&motion.velocity)->SetPolar(
                motion.angle, motion.speed);
            motion.velocity.z = 0.0f;
        }
        else
        {
            motion.radius = motion.radialVelocity + motion.radius;
            motion.angle = NormalizeAngle(NormalizeAngle(motion.speed + motion.angle));
        }
        ComposeSecondaryMotion(&motion);
        effect->history[0] = motion.position;
        float displacement = motion.position.x - effect->reference.x;
        float absolute = static_cast<float>(fabs(static_cast<double>(displacement)));
        if (absolute >= 40.0f)
            motion.angle = NormalizeAngle(static_cast<float>(
                SecondaryRibbonReflectionAngleDifference(-1.57079637f, motion.angle) -
                static_cast<double>(1.57079637f)));
        if (effect->history[11].y <= 0.0f)
            return 1;
        int negativeFrame = static_cast<int>(0u - static_cast<unsigned int>(effect->time.current));
        float phase = static_cast<float>(static_cast<float>(negativeFrame) * motion.speed * 0.0078125);
        if (effect->area)
        {
            effect->area->motion.position = effect->history[2];
            effect->area->angle = RibbonDirection(effect->history[1], effect->history[0]);
            if (effect->area->motion.position.y < -64.0f)
            {
                effect->area->flags &= ~1u;
                effect->area = NULL;
            }
        }
        while (phase < 0.0f)
            phase = static_cast<float>(phase + 1.0);
        SecondaryRibbonVertex *left = effect->vertices;
        SecondaryRibbonVertex *right = effect->vertices + 1;
        for (int index = 0; index < 12; ++index)
        {
            float angle;
            if (index > 0)
                angle = NormalizeAngle(RibbonDirection(effect->history[index], effect->history[index - 1]));
            if (index < 11)
            {
                float next = NormalizeAngle(RibbonDirection(effect->history[index], effect->history[index + 1]));
                if (index == 0)
                    angle = NormalizeAngle(SecondaryMotionAngleDifference(next, 1.57079637f));
                else
                {
                    angle = NormalizeAngle(static_cast<float>(NormalizeAngle(next + angle) * 0.5));
                    if (NormalizeAngle(SecondaryRibbonSegmentAngleDifference(next, angle)) <= 0.0f)
                        angle = NormalizeAngle(static_cast<float>(angle + static_cast<double>(3.1415927f)));
                }
            }
            else
                angle = NormalizeAngle(static_cast<float>(angle + static_cast<double>(1.57079637f)));
            left->position.x = static_cast<float>(effect->history[index].x + 32.0 + 192.0);
            left->position.y = static_cast<float>(effect->history[index].y + 16.0);
            left->position.z = effect->history[index].z;
            right->position = left->position;
            SecondaryRibbonPair offset;
            offset.SetPolar(angle, 12.0f);
            left->position.x = offset.x + left->position.x;
            left->position.y = offset.y + left->position.y;
            left->v = phase;
            right->position.x = right->position.x - offset.x;
            right->position.y = right->position.y - offset.y;
            right->v = phase;
            left += 2; right += 2;
            phase = static_cast<float>(motion.speed * 0.0078125 + phase);
        }
        int current = effect->time.current;
        effect->time.previous = current;
        if (*effect->time.scale > static_cast<double>(0.99f) && *effect->time.scale < 1.01f)
        {
            effect->time.current = static_cast<int>(static_cast<unsigned int>(current) + 1);
            effect->time.fraction = static_cast<float>(effect->time.fraction + 1.0);
            return 0;
        }
        effect->time.fraction = *effect->time.scale + effect->time.fraction;
        effect->time.current = static_cast<int>(effect->time.fraction);
        return 0;
    }
    if (effect->area)
    {
        effect->area->flags &= ~1u;
        effect->area = NULL;
    }
    return 1;
}
