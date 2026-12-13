#include "LaserDataConstruction.hpp"
#include "SessionObjectTransition.hpp"
#include "SceneAnimationFactory.hpp"
#include "SecondaryItemFactory.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
void *g_SessionOwner44f4;

namespace
{
struct OwnerFixture
{
    unsigned char prefix[0x488];
    SceneAnimationFileView *file;
};
SceneAnimationFileView file;
OwnerFixture owner;
unsigned int vmStorage[sizeof(SceneAnimationVmView) / sizeof(unsigned int)];
CameraVector itemPositions[16], effectPositions[16];
int itemCount, effectCount, bindCount;

SceneAnimationVmView *Vm()
{
    return reinterpret_cast<SceneAnimationVmView *>(vmStorage);
}
void Reset(SessionObjectTransitionView &object, SessionTransitionNodeView *nodes)
{
    memset(&object, 0, sizeof(object));
    object.nodes = nodes;
    object.nodeCount = 7;
    object.nodeScript = 3;
    object.transitionState = 7;
    for (int i = 0; i < 7; ++i)
    {
        memset(&nodes[i], i + 1, sizeof(nodes[i]));
        nodes[i].position.x = static_cast<float>(16 * i);
        nodes[i].position.y = 100.0f;
        nodes[i].position.z = static_cast<float>(40 + i);
    }
    memset(&file, 0, sizeof(file));
    owner.file = &file;
    g_SessionOwner44f4 = &owner;
    itemCount = effectCount = bindCount = 0;
}
int Apply(SessionObjectTransitionView &object, const CameraVector *center,
    const CameraVector *size, unsigned int flags, int protection)
{
    // Direct qualified call to the real owned body on a passive physical view.
    return reinterpret_cast<LaserCurveInf *>(&object)->LaserCurveInf::Slot18(
        center, size, flags, protection);
}
void VerifyCounts(int items, int effects)
{
    assert(itemCount == items && effectCount == effects && bindCount == effects);
    assert(file.unknown130 == static_cast<unsigned int>(effects));
    assert(g_MainRuntime.criticalDepth[9] == 0);
}
void Examples()
{
    SessionObjectTransitionView object;
    SessionTransitionNodeView nodes[7], original[7];
    CameraVector center = {0, 100, 999}, size = {16, 0, 999};
    Reset(object, nodes); object.protection = 1;
    assert(Apply(object, NULL, NULL, 2, 1) == 0);
    assert(object.nodeCount == 7 && object.transitionState == 7);
    VerifyCounts(0, 0);
    center.x = 1000;
    assert(Apply(object, &center, &size, 2, 0) == 0);
    VerifyCounts(0, 0);

    // Width and height are full extents. Both boundaries are inclusive.
    Reset(object, nodes); memcpy(original, nodes, sizeof(nodes)); center.x = 8;
    assert(Apply(object, &center, &size, 2, 0) == 2);
    assert(object.nodeCount == 5 && object.transitionState == 7);
    assert(!memcmp(nodes, original + 2, 5 * sizeof(*nodes)));
    VerifyCounts(1, 1);
    assert(itemPositions[0].z == 40 && effectPositions[0].z == 40);
    assert(effectPositions[0].x == 224 && effectPositions[0].y == 116);

    Reset(object, nodes); memcpy(original, nodes, sizeof(nodes)); center.x = 40;
    assert(Apply(object, &center, &size, 2, 0) == 2);
    assert(object.nodeCount == 3 && !memcmp(nodes, original + 4, 3 * sizeof(*nodes)));
    VerifyCounts(2, 2);
    assert(itemPositions[0].x == 48 && itemPositions[1].x == 0);

    Reset(object, nodes); memcpy(original, nodes, sizeof(nodes)); center.x = 88;
    assert(Apply(object, &center, &size, 0, 0) == 2);
    assert(object.nodeCount == 5 && !memcmp(nodes, original, 5 * sizeof(*nodes)));
    VerifyCounts(0, 1);

    Reset(object, nodes); center.x = 48; size.x = 96;
    assert(Apply(object, &center, &size, 2, 0) == 7);
    assert(reinterpret_cast<unsigned char *>(&object)[0x7c] == 1);
    assert(object.nodeCount == 7 && object.transitionState == 7);
    VerifyCounts(3, 3);

    Reset(object, nodes); object.nodeCount = 1;
    nodes[0].position.x = center.x = 500; size.x = 0;
    assert(Apply(object, &center, &size, 2, 0) == 1);
    VerifyCounts(0, 1); // Offscreen suppresses the item, not the effect.

    Reset(object, nodes); center.x = 0; size.x = 0;
    unsigned int nan = 0x7fc12345;
    memcpy(&size.x, &nan, sizeof(nan));
    nodes[1].position.y = 101; // Unordered X does not bypass the Y test.
    assert(Apply(object, &center, &size, 0, 0) == 6);
    VerifyCounts(0, 3);

    Reset(object, nodes); center.x = 0; size.x = -16;
    assert(Apply(object, &center, &size, 2, 0) == 0);
    VerifyCounts(0, 0);
}
}

// Test-only observations of the real worker's item and animation call protocol.
SecondaryItemView *__stdcall CreateSecondaryItem(int type, const CameraVector *at,
    float angle, float speed)
{
    assert(type == 9 && angle == -1.5707963705062866f && speed == 0.6000000238418579f);
    assert(itemCount < 16);
    itemPositions[itemCount++] = *at;
    return NULL;
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    memset(vmStorage, 0, sizeof(vmStorage));
    assert(g_MainRuntime.criticalDepth[9] == ((g_MainRuntime.flags & 0x8000) ? 1 : 0));
    return Vm();
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{
    assert(this == &file && vm == Vm() && script == 10);
    assert(vm->layer == 23 && (vm->flags2 & 1));
    ++bindCount;
}
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *vm)
{
    assert(vm == Vm() && effectCount < 16 && bindCount == effectCount + 1);
    effectPositions[effectCount++] = vm->offset;
    return AnimationVmId(effectCount);
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        Examples();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    return 0;
}
