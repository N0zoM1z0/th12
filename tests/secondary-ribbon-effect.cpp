#include "SecondaryRibbonEffect.hpp"
#include "AnimationDrawingViews.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale = 0.5f;
SecondaryActorReferencesView *g_SecondaryActorReferences;

namespace
{
void Example(int alias, bool areaEnabled, bool unordered, bool longAngle = false)
{
    unsigned char storage[sizeof(SceneAnimationVmView) + 16], before[sizeof(storage)];
    memset(storage, 0xa5, sizeof(storage));
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(storage);
    AnimationDrawVmView *drawing = reinterpret_cast<AnimationDrawVmView *>(vm);
    drawing->offsetU = 0.25f; drawing->offsetV = -0.125f;
    drawing->corners[0].u = 0.5f; drawing->corners[0].v = 19;
    drawing->corners[1].u = 1.75f; drawing->corners[1].v = 23;
    SecondaryRibbonInput input = {13.25f, -8.5f, 0.25f, {3.5f, -9, 7}};
    if (longAngle) input.angle = 300;
    if (unordered)
    {
        const unsigned int x = 0x7fa12345, angle = 0x7fc23456, z = 0x80000000;
        memcpy(&input.x, &x, 4); memcpy(&input.angle, &angle, 4);
        memcpy(&input.reference.z, &z, 4);
    }
    unsigned int oldData = 0x12345678;
    vm->generatedVertices = &oldData;
    const SecondaryRibbonInput *argument = &input;
    if (alias == 1)
    {
        memcpy(&vm->offset, &input, sizeof(input));
        argument = reinterpret_cast<const SecondaryRibbonInput *>(&vm->offset);
    }
    if (alias == 2)
    {
        vm->generatedVertices = reinterpret_cast<void *>(0x4a000000);
        memcpy(&vm->flags2, &input.angle, 4);
        memcpy(&vm->unknown484, &input.reference, sizeof(input.reference));
        argument = reinterpret_cast<const SecondaryRibbonInput *>(&vm->generatedVertices);
    }
    // Supply one occupied slot, one available slot and retained arbitrary state
    // elsewhere. Link the actual area allocator, motion reset and timer owner.
    SecondaryDamageAreasView *areas = static_cast<SecondaryDamageAreasView *>(malloc(sizeof(*areas)));
    SecondaryDamageAreasView *expectedAreas = static_cast<SecondaryDamageAreasView *>(malloc(sizeof(*areas)));
    assert(areas && expectedAreas);
    memset(areas, 0xa5, sizeof(*areas));
    areas->records[1].flags &= ~1u;
    memcpy(expectedAreas, areas, sizeof(*areas));
    g_SecondaryActorReferences = areaEnabled ? &areas->references : NULL;
    memcpy(before, storage, sizeof(storage));
    assert(InitializeSecondaryRibbonEffect(vm, argument) == 0);
    assert(vm->generatedVertices && vm->generatedVertices != &oldData);
    SceneAnimationVmView *expectedVm = reinterpret_cast<SceneAnimationVmView *>(before);
    expectedVm->generatedVertices = vm->generatedVertices;
    SecondaryRibbonInput observed = input;
    if (alias == 1) memcpy(&observed, &expectedVm->offset, sizeof(observed));
    if (alias == 2) memcpy(&observed, &expectedVm->generatedVertices, sizeof(observed));
    CameraVector head;
    memcpy(&head, &observed, sizeof(head));
    head.y = 464; head.z = 0;
    SecondaryRibbonEffectView expected;
    memset(&expected, 0, sizeof(expected));
    expected.motion.position = head;
    expected.motion.speed = 32;
    // The offset alias's angle is reread after the VM offset Z has become zero.
    expected.motion.angle = alias == 1 ? 0 : observed.angle;
    if (longAngle)
    {
        // The first bounded normalization alone leaves this input above pi.
        const unsigned int normalized = 0xbfcbe378;
        memcpy(&expected.motion.angle, &normalized, 4);
    }
    expected.reference = observed.reference;
    expected.time.previous = -1; expected.time.current = 0;
    expected.time.scale = &g_AnimationTimeScale; expected.time.flags = 1;
    const unsigned char leftAlpha[12] = {255,234,213,192,170,149,128,107,85,64,43,22};
    const unsigned char rightAlpha[12] = {192,176,160,144,128,112,96,80,64,48,32,16};
    for (int index = 0; index < 12; ++index)
    {
        expected.history[index] = head;
        for (int edge = 0; edge < 2; ++edge)
        {
            SecondaryRibbonVertex &vertex = expected.vertices[index * 2 + edge];
            vertex.position = head; vertex.rhw = 1;
            vertex.color = 0xffffff | (static_cast<unsigned int>(edge ? rightAlpha[index] : leftAlpha[index]) << 24);
            vertex.u = edge ? 1.625f : 0.75f;
            vertex.v = static_cast<float>(index * 4);
        }
    }
    if (areaEnabled)
    {
        expected.area = &areas->records[1];
        SecondaryDamageAreaView &area = expectedAreas->records[1];
        memset(&area, 0, sizeof(area));
        area.radius = 20; area.scalar = -3; area.width = 128; area.height = 24;
        area.motion.position = head;
        area.time.previous = 998; area.time.current = 999; area.time.fraction = 999;
        area.time.scale = &g_AnimationTimeScale; area.time.flags = 1;
        area.damage = 10; area.limit = 999999; area.period = 4; area.flags = 1;
    }
    assert(!memcmp(vm->generatedVertices, &expected, sizeof(expected)));
    assert(!memcmp(areas, expectedAreas, sizeof(*areas)));
    expectedVm->offset = head;
    *reinterpret_cast<int *>(expectedVm->unknown3fc) = 12;
    assert(!memcmp(storage, before, sizeof(storage)));
    assert(oldData == 0x12345678);
    free(vm->generatedVertices); free(areas); free(expectedAreas);
    g_SecondaryActorReferences = NULL;
}
}

int main()
{
    Example(0, false, false); Example(0, true, false);
    Example(0, false, true); Example(0, true, true);
    Example(1, false, false); Example(1, true, false);
    Example(2, false, false); Example(2, true, false);
    Example(0, false, false, true); Example(0, true, false, true);
    return 0;
}
