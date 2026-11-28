#include "SecondaryRibbonEffect.hpp"
#include "SecondaryRibbonMath.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale = 1;
SecondaryActorReferencesView *g_SecondaryActorReferences;

namespace
{
bool Near(float a, float b, double tolerance = 0.0001)
{
    return fabs(static_cast<double>(a) - b) < tolerance;
}
struct Fixture
{
    unsigned char vmStorage[sizeof(SceneAnimationVmView) + 16];
    SecondaryRibbonEffectView effect;
    SecondaryDamageAreaView area;
    SceneAnimationVmView *Vm() { return reinterpret_cast<SceneAnimationVmView *>(vmStorage); }
    void Prepare()
    {
        memset(this, 0, sizeof(*this));
        memset(vmStorage, 0xa5, sizeof(vmStorage));
        Vm()->generatedVertices = &effect;
        effect.motion.position.y = 1200;
        effect.time.current = 7; effect.time.previous = 2;
        effect.time.fraction = 3.25f; effect.time.scale = &g_AnimationTimeScale;
        effect.time.flags = 0xa5;
        for (int index = 0; index < 12; ++index)
        {
            effect.history[index].y = static_cast<float>(1100 - index * 100);
            effect.history[index].z = static_cast<float>(index + 1);
            for (int edge = 0; edge < 2; ++edge)
            {
                SecondaryRibbonVertex &v = effect.vertices[index * 2 + edge];
                v.position.x = -88; v.position.y = -99; v.position.z = -77;
                v.rhw = 2; v.color = 0x12345678u + index * 2 + edge;
                v.u = static_cast<float>(index * 2 + edge); v.v = -44;
            }
        }
    }
};
void StraightAndTimer(float scale, int current, float fraction)
{
    Fixture f; f.Prepare(); g_AnimationTimeScale = scale;
    unsigned char vmBefore[sizeof(f.vmStorage)]; memcpy(vmBefore, f.vmStorage, sizeof(vmBefore));
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    assert(!memcmp(vmBefore, f.vmStorage, sizeof(vmBefore)));
    assert(f.effect.time.previous == 7 && f.effect.time.current == current);
    assert(f.effect.time.fraction == fraction && f.effect.time.flags == 0xa5);
    assert(f.effect.time.scale == &g_AnimationTimeScale);
    for (int index = 0; index < 12; ++index)
    {
        assert(f.effect.history[index].x == 0);
        assert(f.effect.history[index].y == 1200 - index * 100);
        assert(f.effect.history[index].z == index);
        for (int edge = 0; edge < 2; ++edge)
        {
            const SecondaryRibbonVertex &v = f.effect.vertices[index * 2 + edge];
            assert(Near(v.position.x, edge ? 212 : 236));
            assert(Near(v.position.y, static_cast<float>(1216 - index * 100)));
            assert(v.position.z == index && v.rhw == 2);
            assert(v.color == 0x12345678u + index * 2 + edge);
            assert(v.u == index * 2 + edge && v.v == 0);
        }
    }
}
void EqualityTurn()
{
    Fixture f; f.Prepare(); g_AnimationTimeScale = 1;
    f.effect.history[3].y = 500;
    f.effect.history[4].y = 600;
    f.effect.history[5].y = 500;
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    // At point5 both normalized directions equal +pi/2; their difference is
    // exactly zero. The native <= comparison flips the edge direction.
    assert(Near(f.effect.vertices[10].position.y, 604));
    assert(Near(f.effect.vertices[11].position.y, 628));
}
void Reflection(float x, bool reflected, bool unordered = false)
{
    Fixture f; f.Prepare(); g_AnimationTimeScale = 1;
    f.effect.motion.position.x = x;
    if (unordered)
    {
        unsigned int nan = 0x7fc00001;
        memcpy(&f.effect.reference.x, &nan, 4);
    }
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    assert(f.effect.motion.angle == (reflected ? -3.1415927f : 0));
    assert(f.effect.motion.position.x == x); // No position clamp.
}
void AreaThreshold(float y, bool retired)
{
    Fixture f; f.Prepare(); g_AnimationTimeScale = 1;
    memset(&f.area, 0xa5, sizeof(f.area)); f.effect.area = &f.area;
    f.effect.history[1].y = y;
    SecondaryDamageAreaView expected = f.area;
    expected.motion.position = f.effect.history[1];
    expected.angle = -1.57079637f;
    if (retired) expected.flags &= ~1u;
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    assert(f.effect.area == (retired ? NULL : &f.area));
    assert(!memcmp(&f.area, &expected, sizeof(expected)));
}
void Terminations()
{
    Fixture f; f.Prepare();
    f.effect.time.current = 30000; f.effect.time.scale = NULL;
    f.effect.area = &f.area; f.area.flags = 0xa5;
    Fixture expected = f;
    expected.effect.area = NULL; expected.area.flags &= ~1u;
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 1);
    assert(!memcmp(&f, &expected, sizeof(f)));
    f.Prepare(); f.effect.time.current = 29999; f.effect.time.scale = NULL;
    f.effect.history[10].y = 0;
    f.effect.area = &f.area; memset(&f.area, 0xa5, sizeof(f.area));
    SecondaryDamageAreaView areaBefore = f.area;
    StageTimerView timeBefore = f.effect.time;
    SecondaryRibbonVertex verticesBefore[24]; memcpy(verticesBefore, f.effect.vertices, sizeof(verticesBefore));
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 1);
    assert(f.effect.area == &f.area && !memcmp(&f.area, &areaBefore, sizeof(f.area)));
    assert(!memcmp(&f.effect.time, &timeBefore, sizeof(timeBefore)));
    assert(!memcmp(f.effect.vertices, verticesBefore, sizeof(verticesBefore)));
    assert(f.effect.history[11].y == 0 && f.effect.history[0].y == 1200);
}
void PolarAndNegativeFrame()
{
    Fixture f; f.Prepare(); g_AnimationTimeScale = 1;
    f.effect.motion.flags = 1;
    f.effect.motion.radius = 3; f.effect.motion.radialVelocity = 0.5f;
    f.effect.motion.angle = 0.25f; f.effect.motion.speed = 0.5f;
    f.effect.motion.velocity.x = 1; f.effect.motion.velocity.y = 2; f.effect.motion.velocity.z = 3;
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    assert(f.effect.motion.radius == 3.5f && f.effect.motion.angle == 0.75f);
    assert(f.effect.history[0].x == 3.56f && f.effect.history[0].y == 4.38f);
    assert(f.effect.history[0].z == 3 && f.effect.motion.velocity.z == 3);
    f.Prepare(); g_AnimationTimeScale = 0;
    f.effect.time.current = -3; f.effect.time.fraction = 0;
    f.effect.motion.speed = 32;
    assert(UpdateSecondaryRibbonEffect(f.Vm()) == 0);
    assert(f.effect.vertices[0].v == 0.75f && f.effect.vertices[23].v == 3.5f);
    assert(f.effect.time.previous == -3 && f.effect.time.current == 0);
}
void Lifetime(float scale, bool withArea)
{
    g_AnimationTimeScale = scale;
    SecondaryDamageAreasView *areas = static_cast<SecondaryDamageAreasView *>(calloc(1, sizeof(*areas)));
    assert(areas); g_SecondaryActorReferences = withArea ? &areas->references : NULL;
    unsigned char vmStorage[sizeof(SceneAnimationVmView) + 16]; memset(vmStorage, 0xa5, sizeof(vmStorage));
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(vmStorage);
    SecondaryRibbonInput input = {0, 999, -1.57079637f, {0, 88, 7}};
    assert(InitializeSecondaryRibbonEffect(vm, &input) == 0);
    SecondaryRibbonEffectView *effect = static_cast<SecondaryRibbonEffectView *>(vm->generatedVertices);
    unsigned char vmBefore[sizeof(vmStorage)]; memcpy(vmBefore, vmStorage, sizeof(vmBefore));
    SecondaryRibbonVertex original[24]; memcpy(original, effect->vertices, sizeof(original));
    assert((effect->area != NULL) == withArea);
    for (int call = 1; call <= 26; ++call)
    {
        int result = UpdateSecondaryRibbonEffect(vm);
        assert(result == (call == 26 ? 1 : 0));
        for (int index = 0; index < 12; ++index)
            assert(effect->history[index].y == 464 - 32 * (call > index ? call - index : 0));
        if (withArea)
        {
            assert((effect->area != NULL) == (call < 19));
            assert((areas->records[0].flags & 1) == (call < 19 ? 1u : 0u));
            if (call < 19)
            {
                assert(!memcmp(&areas->records[0].motion.position, &effect->history[2], sizeof(CameraVector)));
                assert(Near(areas->records[0].angle, 1.57079637f, 0.001));
            }
        }
        if (call < 26)
        {
            assert(effect->time.fraction == (scale == 1 ? static_cast<float>(call) : scale * call));
            assert(effect->time.current == static_cast<int>(effect->time.fraction));
            float firstPhase = static_cast<float>(-effect->time.previous * 0.25f);
            while (firstPhase < 0) firstPhase += 1;
            assert(effect->vertices[0].v == firstPhase);
            assert(effect->vertices[23].v == firstPhase + 2.75f);
        }
        for (int vertex = 0; vertex < 24; ++vertex)
        {
            assert(effect->vertices[vertex].color == original[vertex].color);
            assert(effect->vertices[vertex].rhw == original[vertex].rhw);
            unsigned int bitsA, bitsB;
            memcpy(&bitsA, &effect->vertices[vertex].u, 4); memcpy(&bitsB, &original[vertex].u, 4);
            assert(bitsA == bitsB);
        }
        assert(!memcmp(vmStorage, vmBefore, sizeof(vmStorage)));
    }
    assert(effect->time.current == static_cast<int>(scale * 25));
    free(effect); free(areas); g_SecondaryActorReferences = NULL;
}
}
int main()
{
    StraightAndTimer(1, 8, 4.25f); StraightAndTimer(0.5f, 3, 3.75f);
    StraightAndTimer(0, 3, 3.25f); StraightAndTimer(2, 5, 5.25f);
    EqualityTurn(); Reflection(39, false); Reflection(40, true); Reflection(-40, true);
    Reflection(40, false, true); AreaThreshold(-64, false); AreaThreshold(-64.125f, true);
    Terminations(); PolarAndNegativeFrame();
    Lifetime(1, false); Lifetime(1, true); Lifetime(0.5f, true); Lifetime(0, true); Lifetime(2, true);
    return 0;
}
