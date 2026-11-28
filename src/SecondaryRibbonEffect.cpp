#include "SecondaryRibbonEffect.hpp"
#include "AnimationDrawingViews.hpp"
#include "AngleMath.hpp"
#include "StageTween.hpp"
#include <stdlib.h>
#include <string.h>

int __fastcall InitializeSecondaryRibbonEffect(SceneAnimationVmView *vm,
    const SecondaryRibbonInput *input)
{
    SecondaryRibbonEffectView *effect =
        static_cast<SecondaryRibbonEffectView *>(malloc(sizeof(*effect)));
    vm->generatedVertices = effect;
    CameraVector head;
    memcpy(&head, input, sizeof(head));
    head.z = 0.0f;
    memset(effect, 0, sizeof(*effect));
    head.y = 464.0f;
    effect->reference = input->reference;
    vm->offset = head;
    effect->motion.position = head;
    effect->motion.angle = NormalizeAngle(NormalizeAngle(input->angle));
    effect->motion.speed = 32.0f;
    effect->history[0] = head;
    // Native forward-overlapping MOVSD propagates the first point to the tail.
    for (int index = 1; index < 12; ++index)
        effect->history[index] = effect->history[index - 1];
    if (g_SecondaryActorReferences)
    {
        effect->area = CreateSecondaryCircularDamage(g_SecondaryActorReferences,
            &effect->motion.position, 20.0f, -3.0f, 999, 10);
        effect->area->flags &= ~2u;
        effect->area->width = 128.0f;
        effect->area->height = 24.0f;
    }
    float phase = 0.0f;
    *reinterpret_cast<int *>(vm->unknown3fc) = 12;
    AnimationDrawVmView *drawing = reinterpret_cast<AnimationDrawVmView *>(vm);
    for (int index = 0; index < 12; ++index)
    {
        SecondaryRibbonVertex &left = effect->vertices[index * 2];
        left.color = 0xffffffff;
        left.rhw = 1.0f;
        reinterpret_cast<unsigned char *>(&left.color)[3] =
            static_cast<unsigned char>(255 - index * 255 / 12);
        left.u = drawing->offsetU + drawing->corners[0].u;
        left.v = phase;
        left.position = effect->history[index];
        SecondaryRibbonVertex &right = effect->vertices[index * 2 + 1];
        right.rhw = 1.0f;
        right.color = 0xffffffff;
        reinterpret_cast<unsigned char *>(&right.color)[3] =
            static_cast<unsigned char>(192 - index * 192 / 12);
        right.u = drawing->offsetV + drawing->corners[1].u;
        right.v = phase;
        right.position = effect->history[index];
        phase = static_cast<float>(128.0 / effect->motion.speed + phase);
    }
    SetStageTimer(&effect->time, 0);
    return 0;
}
