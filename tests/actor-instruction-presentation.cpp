#include "SecondaryInstructionPresentation.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct PresentationRuntimeStorage
{
    MainRuntimeView runtime;
    unsigned char tail[sizeof(StageRuntimeView) - sizeof(MainRuntimeView)];
};
PresentationRuntimeStorage g_PresentationRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_PresentationRuntime@@3UPresentationRuntimeStorage@@A")
RenderBatchView *g_RenderBatch;
RandomStateView g_TextRandomState;

namespace
{
int transforms, viewports;
bool replaceCamera;
const D3DVIEWPORT9 *viewportSeen;
void *methods[119];
struct Device { void **methods; } device;

HRESULT WINAPI Transform(IDirect3DDevice9 *, D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix)
{
    assert((transforms == 0 && state == D3DTS_VIEW) ||
        (transforms == 1 && state == D3DTS_PROJECTION));
    if (state == D3DTS_PROJECTION)
    {
        assert(fabs(matrix->_33 - 1800.0f / 1770.0f) < 0.00001f);
        assert(fabs(matrix->_43 + 30.0f * 1800.0f / 1770.0f) < 0.00001f);
        if (replaceCamera)
            StageRuntime(&g_MainRuntime).activeCamera = &StageRuntime(&g_MainRuntime).cameras[1].view;
    }
    ++transforms;
    return S_OK;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *, const D3DVIEWPORT9 *viewport)
{
    assert(transforms == 2);
    viewportSeen = viewport;
    ++viewports;
    return S_OK;
}
unsigned int Bits(float value)
{
    unsigned int bits;
    memcpy(&bits, &value, 4);
    return bits;
}
}

int main()
{
    methods[44] = reinterpret_cast<void *>(Transform);
    methods[47] = reinterpret_cast<void *>(Viewport);
    device.methods = methods;
    g_MainRuntime.d3dDevice = &device;
    StageRuntimeView &runtime = StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView &camera = runtime.cameras[0];
    StageCameraVectorsView &vectors = *reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    vectors.targetOffset.z = 1; vectors.up.y = 1; vectors.fieldOfView = 0.8f;
    camera.view.viewport.Width = 384; camera.view.viewport.Height = 448;
    camera.view.offsetX = 7; camera.view.offsetY = -3;
    SelectActorInstructionCamera(&g_MainRuntime, 0);
    assert(viewports == 1 && runtime.activeCameraIndex == 0 && runtime.activeCamera == &camera.view);
    assert(viewportSeen == &camera.view.viewport);
    // Run actual flush with no queued quads, then test the post-provider reload.
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    transforms = viewports = 0; replaceCamera = true;
    SelectActorInstructionCamera(&g_MainRuntime, 0);
    assert(viewports == 1 && viewportSeen == &runtime.cameras[1].view.viewport);
    assert(runtime.activeCameraIndex == 0 && g_RenderBatch->cameraOffsetX == 7 && g_RenderBatch->cameraOffsetY == -3);

    StagePerspectiveCameraView &otherCamera = runtime.cameras[2];
    otherCamera = camera;
    otherCamera.view.offsetX = -5;
    otherCamera.view.offsetY = 8;
    transforms = viewports = 0; replaceCamera = false;
    SelectActorInstructionCamera(&g_MainRuntime, 2);
    assert(viewports == 1 && runtime.activeCameraIndex == 2 && runtime.activeCamera == &otherCamera.view);
    assert(viewportSeen == &otherCamera.view.viewport);
    assert(g_RenderBatch->cameraOffsetX == -5 && g_RenderBatch->cameraOffsetY == 8);

    ActorInstructionAngle zero(-0.0f), wrapped(7.0f);
    assert(Bits(zero.value) == 0x80000000 && fabs(wrapped.value - 0.7168145f) < 0.00001f);
    SecondaryMotionView motion;
    memset(&motion, 0xa5, sizeof(motion));
    SetActorInstructionMotionAngle(&motion, 1000.0f);
    assert(motion.angle > 3.2f && motion.angle < NormalizeAngle(1000.0f));
    assert(Bits(motion.speed) == 0xa5a5a5a5 && motion.flags == 0xa5a5a5a5);
    const unsigned short seeds[] = { 0, 0x1234, 0x5678, 0xffff, 0x8000 };
    const unsigned short finalSeeds[] = { 0xbfc7, 0x1e86, 0x624a, 0x89b4, 0xbfcf };
    const unsigned int angles[] = { 0xbff89a95, 0xc018d947, 0xbf68bbb4, 0xc042045f, 0x3f998521 };
    for (int i = 0; i < 5; ++i)
    {
        g_TextRandomState.seed = seeds[i]; g_TextRandomState.calls = 10;
        assert(Bits(ActorInstructionRandomAngle()) == angles[i]);
        assert(g_TextRandomState.seed == finalSeeds[i] && g_TextRandomState.calls == 12);
    }

    AnimationBindingVmView vm = { 0 }, child = { 0 };
    AnimationBindingNodeView node = { &vm, 0 }, related = { &child, 0 };
    vm.id = 7; vm.flags = 0x20; vm.related = &related; child.flags = 0x40;
    lists->first = &node;
    VmBindingBlockView *mesh = new VmBindingBlockView;
    memset(mesh, 0, sizeof(*mesh));
    mesh->count = 2;
    mesh->ids = static_cast<unsigned int *>(calloc(2, 4));
    mesh->storage00c = malloc(8); mesh->storage010 = malloc(12); mesh->storage014 = malloc(16);
    assert(mesh->ids && mesh->storage00c && mesh->storage010 && mesh->storage014);
    mesh->ids[0] = 7;
    DeleteActorInstructionMesh(mesh);
    assert(vm.flags == 0x10000020 && child.flags == 0x10000040);
    free(lists);
    return 0;
}
