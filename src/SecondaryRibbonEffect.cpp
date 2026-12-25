#include "SecondaryRibbonEffect.hpp"
#include "AnimationDrawingViews.hpp"
#include "AngleMath.hpp"
#include "StageTween.hpp"
#include "StageTimerFrame.hpp"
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
    CameraVector *history = effect->history;
    history[0] = head;
    // Native forward-overlapping MOVSD propagates the first point to the tail.
    for (int index = 1; index < 12; ++index)
        history[index] = history[index - 1];
    if (g_SecondaryActorReferences)
    {
        effect->area = CreateSecondaryCircularDamage(g_SecondaryActorReferences,
            &effect->motion.position, 20.0f, -3.0f, 999, 10);
        effect->area->flags &= ~2u;
        effect->area->width = 128.0f;
        effect->area->height = 24.0f;
    }
    AnimationDrawVmView *drawing = reinterpret_cast<AnimationDrawVmView *>(vm);
    const AnimationQuadUv *corners = drawing->corners;
    SecondaryRibbonVertex *vertex = effect->vertices;
    float phase = 0.0f;
    *reinterpret_cast<int *>(vm->unknown3fc) = 12;
    for (int index = 0; index < 12; ++index)
    {
        vertex->rhw = 1.0f;
        vertex->color = 0xffffffff;
        reinterpret_cast<unsigned char *>(&vertex->color)[3] =
            static_cast<unsigned char>(255 - index * 255 / 12);
        vertex->u = drawing->offsetU + corners[0].u;
        vertex->v = phase;
        vertex->position = effect->history[index];
        ++vertex;
        vertex->rhw = 1.0f;
        vertex->color = 0xffffffff;
        reinterpret_cast<unsigned char *>(&vertex->color)[3] =
            static_cast<unsigned char>(192 - index * 192 / 12);
        vertex->u = drawing->offsetV + corners[1].u;
        vertex->v = phase;
        vertex->position = effect->history[index];
        ++vertex;
        phase = static_cast<float>(128.0 / effect->motion.speed + phase);
    }
    AssignStageTimerFrame(&effect->time, 0);
    return 0;
}
