#include "SessionActorRecordDrawing.hpp"
#include "SessionActorEmissionFields.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageSceneDrawing.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;

namespace
{
SessionActorFilesStorageView *owner;
SessionActorFileRecordView *records[4];
SceneAnimationVmView *seen[8];
RenderBatchView *renderers[8];
unsigned char dialogue[0x64];
unsigned char rendererTokens[2];
int draws;
bool changeNext;

SessionActorFileRecordView *&Link(SessionActorFileRecordView *record)
{
    return *reinterpret_cast<SessionActorFileRecordView **>(
        reinterpret_cast<unsigned char *>(record) + 0x538);
}
SessionActorFileRecordView *&Head(int layer)
{
    return reinterpret_cast<SessionActorFileRecordView **>(
        reinterpret_cast<unsigned char *>(owner) + 0x14)[layer];
}
void Reset()
{
    memset(owner, 0, sizeof(*owner));
    memset(dialogue, 0, sizeof(dialogue));
    g_SecondaryDialogueSession = 0;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(rendererTokens);
    draws = 0;
    changeNext = false;
    for (int i = 0; i < 4; ++i)
    {
        SessionActorRecordEmissionFields &f = EmissionFields(records[i]);
        f.position.x = i * 3.5f - 10;
        f.position.y = i * 2.25f + 7;
        f.position.z = 10.0f + i;
        f.angle = i == 1 ? 3.0f : -1.0f;
        f.vm.position.x = f.vm.position.y = f.vm.position.z = -99;
        f.vm.rotation.z = 0.25f;
        f.vm.flags.value = i & 1 ? 0x20000000u : 0x20u;
    }
    Head(0) = records[0];
    Link(records[0]) = records[1];
    Head(2) = records[2];
    Head(5) = records[3];
}
void CheckOrder(int count, int a, int b = -1, int c = -1, int d = -1)
{
    int indices[] = {a,b,c,d};
    assert(draws == count);
    for (int i = 0; i < count; ++i) assert(seen[i] == &records[indices[i]]->vm);
}
}

// Observe the maintained drawing entry's arguments and the live successor
// after it returns. The linked comparison graph uses the actual renderer.
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer, SceneAnimationVmView *vm)
{
    assert(draws < 8 && renderer == g_RenderBatch);
    int i;
    for (i = 0; i < 4; ++i) if (vm == &records[i]->vm) break;
    assert(i < 4);
    SessionActorRecordEmissionFields &f = EmissionFields(records[i]);
    assert(vm->position.x == f.position.x + 224 && vm->position.y == f.position.y + 16);
    assert(vm->position.z == f.position.z);
    if (i & 1)
    {
        assert(vm->flags.value == 0x20000004u);
        assert(vm->rotation.z == AddAngles(f.angle, 1.5707963705062866f));
    }
    else assert(vm->flags.value == 0x20u && vm->rotation.z == 0.25f);
    seen[draws] = vm;
    renderers[draws++] = renderer;
    if (changeNext && i == 0)
    {
        Link(records[0]) = 0;
        g_RenderBatch = reinterpret_cast<RenderBatchView *>(rendererTokens + 1);
    }
    return -1; // The record owner ignores the renderer's return value.
}

int main()
{
    owner = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*owner)));
    assert(owner);
    for (int i = 0; i < 4; ++i) records[i] = &owner->records[i];
    Reset(); assert(DrawSessionActorRecordLayer(1, owner) == 1); assert(!draws);
    assert(DrawSessionActorRecordLayer(0, owner) == 1); CheckOrder(2,0,1);
    Reset(); assert(DrawSessionActorRecordPool(owner) == 1); CheckOrder(4,0,1,2,3);
    Reset(); assert(SessionActorFilesDrawCallback(owner) == 1); CheckOrder(4,0,1,2,3);
    Reset();
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(dialogue);
    *reinterpret_cast<unsigned int *>(dialogue + 0x60) = 4;
    assert(SessionActorFilesDrawCallback(owner) == 1 && !draws);
    *reinterpret_cast<unsigned int *>(dialogue + 0x60) = 1;
    assert(SessionActorFilesDrawCallback(owner) == 1); CheckOrder(4,0,1,2,3);
    Reset(); changeNext = true;
    assert(DrawSessionActorRecordPool(owner) == 1); CheckOrder(3,0,2,3);
    assert(renderers[0] != renderers[1] && renderers[1] == renderers[2]);
    assert(records[1]->vm.position.x == -99);
    free(owner);
    return 0;
}
