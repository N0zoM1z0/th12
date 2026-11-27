#include "GeneratedAnimation.hpp"
#include "SceneAnimationVmDrawing.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
RandomStateView g_TextRandomState = {0x1234, 0, 100};
RenderBatchView *g_RenderBatch = reinterpret_cast<RenderBatchView *>(0x12340000);
static GeneratedAnimationVmView *expectedVm;
static unsigned int drawCalls;

// Fixture for the draw service only; this test checks callback forwarding.
int __stdcall DrawSceneAnimationVertexFan(RenderBatchView *renderer,
    SceneAnimationVmView *vm, const RenderVertex *vertices, unsigned int count)
{
    assert(renderer == g_RenderBatch && vm == reinterpret_cast<SceneAnimationVmView *>(expectedVm));
    assert(vertices == reinterpret_cast<RenderVertex *>(expectedVm->generated->vertices));
    assert(count == 33);
    ++drawCalls;
    return -23;
}

int main()
{
    AnimationVmPolarPair point;
    GeneratedAnimationPolarPair generatedPoint;
    point.SetPolar(0.0f, 2.0f);
    generatedPoint.SetPolar(0.0f, 3.0f);
    assert(point.x == 2.0f && point.y == 0.0f);
    assert(generatedPoint.x == 3.0f && generatedPoint.y == 0.0f);

    GeneratedAnimationVmView vm;
    memset(&vm, 0, sizeof(vm));
    vm.position.x = 1.0f; vm.position.y = 2.0f; vm.position.z = 3.0f;
    vm.offset.x = 4.0f; vm.offset.y = 5.0f; vm.offset.z = 6.0f;
    vm.color = 0x89abcdef;
    assert(CreateGeneratedAnimation(&vm) == 0);
    assert(g_TextRandomState.calls == 230); // 65 real 32-bit draws, two steps each.
    assert(vm.updateCallback == &GeneratedAnimationVmView::UpdateGeneratedVertices);
    assert(vm.drawCallback == &GeneratedAnimationVmView::DrawGeneratedVertices);
    GeneratedAnimationStorage *storage = vm.generated;
    assert(storage && storage->vertices[0].position.x == 5.0f);
    assert(storage->vertices[0].position.y == 7.0f && storage->vertices[0].z == 9.0f);
    assert(fabs(storage->textureDrift) <= 1.0f / 120.0f);
    assert(fabs(storage->secondaryTextureDrift) <= 1.0f / 120.0f);
    for (int i = 0; i < 31; ++i)
    {
        assert(storage->radii[i] >= 72.0f && storage->radii[i] <= 88.0f);
        assert(fabs(storage->radiusChanges[i]) <= 1.0f / 15.0f);
        assert(storage->vertices[i + 1].rhw == 1.0f && storage->vertices[i + 1].z == 9.0f);
        storage->radii[i] = 10.0f;
        storage->radiusChanges[i] = 0.5f;
    }
    // Native creation leaves the closing vertex unwritten until update.
    // Initialize this synthetic input before testing whole-buffer UV wrapping.
    storage->vertices[32] = storage->vertices[1];
    storage->textureDrift = -0.25f;
    storage->secondaryTextureDrift = 100.0f;
    for (int i = 0; i < 33; ++i)
        storage->vertices[i].u = storage->vertices[i].v = 0.125f;
    assert((vm.*vm.updateCallback)() == 0);
    assert(storage->vertices[0].u == 0.875f && storage->vertices[0].v == 0.875f);
    assert(storage->vertices[0].color == vm.color && storage->vertices[0].z == 9.0f);
    for (int i = 0; i < 31; ++i)
    {
        assert(storage->radii[i] == 10.5f);
        assert(storage->vertices[i + 1].color == (vm.color & 0x00ffffff));
        assert(storage->vertices[i + 1].u == 0.875f && storage->vertices[i + 1].v == 0.875f);
        assert(storage->vertices[i + 1].z == 18.0f);
    }
    assert(memcmp(&storage->vertices[32], &storage->vertices[1], sizeof(GeneratedAnimationVertex)) == 0);

    // A late negative vertex shifts even already processed vertices and center.
    // Values above one are retained; the source must not apply a generic modulo.
    storage->textureDrift = 0.0f;
    for (int i = 0; i < 33; ++i) storage->vertices[i].u = 0.5f;
    storage->vertices[2].u = -0.5f;
    assert(vm.UpdateGeneratedVertices() == 0);
    assert(storage->vertices[0].u == 1.5f && storage->vertices[1].u == 1.5f);
    assert(storage->vertices[2].u == 0.5f && storage->vertices[1].z == 27.0f);
    assert(memcmp(&storage->vertices[32], &storage->vertices[1], sizeof(GeneratedAnimationVertex)) == 0);
    expectedVm = &vm;
    assert((vm.*vm.drawCallback)() == 0 && drawCalls == 1);

    // Exercise replacement using the real free/malloc providers and RNG.
    assert(CreateGeneratedAnimation(&vm) == 0 && g_TextRandomState.calls == 360);
    assert(vm.generated && vm.updateCallback == &GeneratedAnimationVmView::UpdateGeneratedVertices);
    free(vm.generated);
    vm.generated = NULL;
    return 0;
}
