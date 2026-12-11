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

    free(vms); free(registry); free(storage);
    return 0;
}
