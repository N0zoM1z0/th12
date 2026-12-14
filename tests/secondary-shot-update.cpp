#include "SecondaryShotUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SceneAnimationVm.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale = 1.0f;

namespace
{
SecondaryShotOwnerView *storage;
SecondaryActorReferencesView *owner;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[32];
SecondaryShotDescriptor descriptors[4];
int used, callbackCount;
float halfTime = 0.5f;

void Near(float actual, float expected)
{
    assert(fabs(actual - expected) < 0.0002f);
}

int __fastcall UpdateShot(SecondaryActorReferencesView *input, SecondaryShotView *shot)
{
    assert(input == owner && shot->hit == 0);
    ++callbackCount;
    shot->motion.speed = 2;
    shot->hit = 7;
    return 0;
}

int visits[256], visitCount;
int __fastcall VisitShot(SecondaryActorReferencesView *input, SecondaryShotView *shot)
{
    assert(input == owner && shot->hit == 0);
    int index = static_cast<int>(shot - storage->records);
    assert(index >= 0 && index < 256 && visitCount < 256);
    visits[visitCount++] = index;
    if (index == 0)
    {
        storage->records[1].state = 1;
        storage->records[2].state = 0;
    }
    shot->hit = index + 1;
    return 0;
}

SceneAnimationVmView *MakeVm(float x, float y, bool secondList = false)
{
    assert(used < 32);
    SceneAnimationVmView *vm = &vms[used];
    vm->id = 100 + used;
    vm->offset.x = x;
    vm->offset.y = y;
    vm->width = vm->height = 8;
    vm->scaleX = vm->scaleY = 1;
    vm->drawNode.vm = vm;
    SceneVmNodeView *node = &nodes[used++];
    node->vm = vm;
    SceneVmNodeView *&head = secondList ? registry->second : registry->first;
    node->next = head;
    head = node;
    return vm;
}

SecondaryShotView &Shot(int index, int type, SceneAnimationVmView *vm, int frame)
{
    SecondaryShotView &shot = storage->records[index];
    shot.state = 1;
    shot.descriptor = &descriptors[type];
    shot.animationId = vm ? vm->id : 9999;
    shot.time.current = frame;
    shot.time.previous = frame - 1;
    shot.time.fraction = static_cast<float>(frame);
    shot.time.flags = 1;
    shot.time.scale = &g_AnimationTimeScale;
    shot.hit = 99;
    shot.motion.position.x = 10;
    shot.motion.position.y = 20;
    shot.motion.position.z = 3;
    return shot;
}

void Reset()
{
    memset(storage, 0, sizeof(*storage));
    memset(vms, 0, 32 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(descriptors, 0, sizeof(descriptors));
    registry->first = registry->second = 0;
    for (int type = 0; type < 4; ++type)
        descriptors[type].type = static_cast<unsigned char>(type);
    used = callbackCount = 0;
}
void Step() { assert(UpdateSecondaryShots(owner) == 0); }
}

int main()
{
    storage = static_cast<SecondaryShotOwnerView *>(calloc(1, sizeof(*storage)));
    owner = reinterpret_cast<SecondaryActorReferencesView *>(storage);
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    vms = static_cast<SceneAnimationVmView *>(calloc(32, sizeof(*vms)));
    assert(storage && registry && vms);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);

    // Inactive records are not touched, including the final slot.
    Reset();
    storage->records[255].hit = 123;
    Step();
    assert(storage->records[255].hit == 123 && !callbackCount);

    Reset();
    descriptors[0].update = UpdateShot;
    SceneAnimationVmView *vm = MakeVm(224, 100);
    SceneAnimationVmView *aux = MakeVm(200, 120, true);
    SecondaryShotView &shot = Shot(255, 0, vm, 10);
    shot.auxiliaryAnimationId = aux->id;
    vm->flags.value = 0x20000000u;
    Step();
    assert(callbackCount == 1 && shot.hit == 7 && shot.state == 1);
    Near(shot.motion.position.x, 12); Near(shot.motion.position.y, 20);
    Near(vm->offset.x, 236); Near(vm->offset.y, 36); Near(vm->offset.z, 3);
    Near(aux->offset.x, 236); Near(aux->offset.y, 36);
    assert(vm->flags.value == 0x20000004u && vm->rotation.z == 0.0f);
    assert(shot.time.previous == 10 && shot.time.current == 11 && shot.time.fraction == 11);

    // Four corners individually, not merely the quad bounding box or center.
    Reset();
    vm = MakeVm(30, 18);
    SecondaryShotView &inside = Shot(0, 0, vm, 10);
    Step();
    assert(inside.state == 1 && inside.time.current == 11);

    Reset();
    vm = MakeVm(28, 100);
    aux = MakeVm(224, 100);
    SecondaryShotView &outside = Shot(0, 0, vm, 10);
    outside.auxiliaryAnimationId = aux->id;
    Step();
    assert(!outside.state && !outside.animationId && outside.auxiliaryAnimationId == aux->id);
    assert(vm->flags.value == 0x10000000u && !aux->flags.value);
    assert(outside.time.current == 10);

    // Unrounded zero-size quads isolate each strict edge, then use the
    // actual geometry provider to exercise unordered component comparisons.
    unsigned int nanWord = 0x7fc12345u;
    float nan;
    memcpy(&nan, &nanWord, sizeof(nan));
    struct CullCase { float x, y; bool retained; };
    const CullCase edges[] = {
        {32.0f, 100.0f, false}, {32.125f, 100.0f, true},
        {416.0f, 100.0f, false}, {415.875f, 100.0f, true},
        {224.0f, 16.0f, false}, {224.0f, 16.125f, true},
        {224.0f, 464.0f, false}, {224.0f, 463.875f, true},
        {nan, 100.0f, true}, {nan, 16.0f, false},
        {224.0f, nan, true}, {416.0f, nan, false}, {nan, nan, true}
    };
    for (unsigned int i = 0; i < sizeof(edges) / sizeof(edges[0]); ++i)
    {
        Reset();
        vm = MakeVm(edges[i].x, edges[i].y);
        vm->width = vm->height = 0.0f;
        vm->flags.value = 2u << 23;
        SecondaryShotView &tested = Shot(0, 0, vm, 10);
        unsigned int id = vm->id;
        Step();
        assert(tested.state == (edges[i].retained ? 1 : 0));
        assert(tested.animationId == (edges[i].retained ? id : 0));
        assert(tested.time.current == (edges[i].retained ? 11 : 10));
        assert((vm->flags.value & 0x10000000u) == (edges[i].retained ? 0u : 0x10000000u));
    }

    // Grace period and type 2 are separate native retention paths.
    Reset();
    vm = MakeVm(0, 0);
    SecondaryShotView &grace = Shot(0, 0, vm, 9);
    SceneAnimationVmView *beamVm = MakeVm(0, 0, true);
    SecondaryShotView &beam = Shot(1, 2, beamVm, 50);
    beam.auxiliaryAnimationId = 9999;
    Step();
    assert(grace.state && grace.time.current == 10);
    assert(beam.state && !beam.auxiliaryAnimationId && beam.time.current == 51);

    // Type 3 extends the visible world-region retention criterion.
    Reset();
    vm = MakeVm(0, 0);
    SecondaryShotView &special = Shot(0, 3, vm, 10);
    special.motion.position.x = 0;
    special.motion.position.y = -64;
    SceneAnimationVmView *edgeVm = MakeVm(0, 0);
    SecondaryShotView &edge = Shot(1, 3, edgeVm, 10);
    edge.motion.position.x = 224;
    Step();
    assert(special.state && special.time.current == 11);
    assert(!edge.state && !edge.animationId && edge.time.current == 10);

    // Missing primary: auxiliary and eligible related animations are marked.
    Reset();
    aux = MakeVm(0, 0, true);
    SceneAnimationVmView *child = MakeVm(0, 0);
    aux->drawNode.next = &child->drawNode;
    SecondaryShotView &missing = Shot(0, 0, 0, 10);
    missing.auxiliaryAnimationId = aux->id;
    Step();
    assert(!missing.state && !missing.animationId && !missing.auxiliaryAnimationId);
    assert(aux->flags.value == 0x10000000u && child->flags.value == 0x10000000u);
    assert(missing.time.current == 10);

    Reset();
    aux = MakeVm(0, 0);
    child = MakeVm(0, 0);
    aux->drawNode.next = &child->drawNode;
    aux->drawNode.previous = &aux->drawNode;
    SecondaryShotView &marked = Shot(0, 0, 0, 10);
    marked.auxiliaryAnimationId = aux->id;
    Step();
    assert(aux->flags.value == 0x10000000u && !child->flags.value);

    // Actual polar composition and non-unit timer scale.
    Reset();
    vm = MakeVm(0, 0);
    SecondaryShotView &radial = Shot(0, 2, vm, 10);
    radial.motion.flags = 1;
    radial.motion.radius = 8;
    radial.motion.radialVelocity = 2;
    radial.motion.angle = 0;
    radial.motion.velocity.x = 1;
    radial.motion.velocity.y = 2;
    radial.motion.velocity.z = 3;
    radial.time.scale = &halfTime;
    Step();
    Near(radial.motion.radius, 10); Near(radial.motion.position.x, 11);
    Near(radial.motion.position.y, 2); Near(radial.motion.position.z, 3);
    Near(vm->offset.x, 235); Near(vm->offset.y, 18);
    assert(radial.time.current == 10 && radial.time.fraction == 10.5f);

    // Each continue reaches the common countdown tail. A callback can make
    // later records live or inactive before their individual state tests.
    Reset(); visitCount = 0;
    descriptors[0].update = VisitShot;
    descriptors[2].update = VisitShot;
    SecondaryShotView &first = Shot(0, 0, 0, 10);
    SecondaryShotView &activated = Shot(1, 2, MakeVm(0, 0), 20);
    SecondaryShotView &deactivated = Shot(2, 2, MakeVm(0, 0), 30);
    SecondaryShotView &culled = Shot(3, 0, MakeVm(0, 0), 10);
    SecondaryShotView &last = Shot(255, 2, MakeVm(0, 0), 40);
    activated.state = 0;
    storage->records[254].hit = 456;
    Step();
    assert(visitCount == 4 && visits[0] == 0 && visits[1] == 1 && visits[2] == 3 && visits[3] == 255);
    assert(!first.state && !first.animationId && first.hit == 1 && first.time.current == 10);
    assert(activated.state == 1 && activated.hit == 2 && activated.time.current == 21);
    assert(!deactivated.state && deactivated.hit == 99 && deactivated.time.current == 30);
    assert(!culled.state && !culled.animationId && culled.hit == 4 && culled.time.current == 10);
    assert(last.state == 1 && last.hit == 256 && last.time.current == 41);
    assert(storage->records[254].hit == 456);

    // All 256 live entries also reach the tail exactly once.
    Reset(); visitCount = 0;
    descriptors[2].update = VisitShot;
    vm = MakeVm(0, 0);
    for (int index = 0; index < 256; ++index) Shot(index, 2, vm, index);
    // VisitShot intentionally deactivates slot 2 when visiting slot 0.
    Step();
    assert(visitCount == 255);
    for (int index = 0; index < 256; ++index)
    {
        const SecondaryShotView &record = storage->records[index];
        assert(record.time.current == (index == 2 ? index : index + 1));
        if (index != 2) assert(visits[index < 2 ? index : index - 1] == index);
    }

    free(vms); free(registry); free(storage);
    return 0;
}
