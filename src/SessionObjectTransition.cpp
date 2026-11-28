#include "SessionObjectTransition.hpp"
#include "LaserDataConstruction.hpp"
#include "SessionObjectPolar.hpp"
#include "SecondaryItemFactory.hpp"
#include "SceneAnimationFactory.hpp"
#include "MainRuntime.hpp"

namespace
{
struct SessionTransitionOwner
{
    unsigned char unknown000[0x488];
    SceneAnimationFileView *file;
};

__forceinline bool OutsideTransitionRectangle(const CameraVector &at, double radius)
{
    return at.x + radius <= -192.0 || at.x - radius >= 192.0 ||
        at.y + radius <= 0.0 || at.y - radius >= 448.0;
}

// All three native owners contain these lower calls directly. Keep that
// observed expansion boundary while sharing the physical factory operations.
__forceinline void EmitTransitionEffect(const CameraVector &at, int script)
{
    SceneAnimationFileView *file =
        static_cast<SessionTransitionOwner *>(g_SessionOwner44f4)->file;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    vm->offset.x = at.x + 32.0 + 192.0;
    vm->offset.y = at.y + 16.0;
    vm->offset.z = at.z;
    file->BindScript(vm, script);
    PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}

__forceinline void EmitTransitionItem(const CameraVector &at)
{
    CreateSecondaryItem(9, &at, -1.5707963705062866f, 0.6000000238418579f);
}
}

int SessionObjectTransitionView::TransitionLine(int emitItems, int respectProtection)
{
    // Physical-input adapter for existing probes/examples. The native owner is
    // the complete nominal virtual body below, not this forwarding method.
    return reinterpret_cast<LaserLineInf *>(this)->LaserLineInf::Transition(
        emitItems, respectProtection);
}

int LaserLineInf::Transition(int emitItems, int respectProtection)
{
    SessionObjectTransitionView &object = *reinterpret_cast<SessionObjectTransitionView *>(this);
    if (respectProtection && object.protection) return 0;
    SessionObjectPolarPair pair;
    pair.SetPolar(object.angle, 8.0f);
    CameraVector step = {pair.x, pair.y, 0.0f};
    CameraVector at = {object.position.x + step.x, object.position.y + step.y, object.position.z + step.z};
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    int count = 0;
    float distance = 8.0f;
    if (object.length > 16.0)
    {
        do
        {
            ++count;
            EmitTransitionEffect(at, object.lineScript * 2 + 4);
            if (emitItems && !OutsideTransitionRectangle(at, 32.0)) EmitTransitionItem(at);
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (object.length > distance + 8.0);
    }
    object.transitionState = 1;
    return count;
}

int SessionObjectTransitionView::TransitionClippedLine(int emitItems, int respectProtection)
{
    if (respectProtection && protection) return 0;
    SessionObjectPolarPair pair;
    pair.SetPolar(angle, 8.0f);
    CameraVector step = {pair.x, pair.y, 0.0f};
    CameraVector at = {position.x + step.x, position.y + step.y, position.z + step.z};
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    int count = 0;
    for (float distance = 8.0f; length > distance + 8.0; distance += 16.0)
    {
        ++count;
        if (!OutsideTransitionRectangle(at, 16.0))
        {
            EmitTransitionEffect(at, clippedLineScript * 2 + 4);
            if (emitItems && !OutsideTransitionRectangle(at, 32.0)) EmitTransitionItem(at);
        }
        at.x += step.x;
        at.y += step.y;
        at.z += step.z;
    }
    transitionState = 1;
    return count;
}

int SessionObjectTransitionView::TransitionNodes(int emitItems, int respectProtection)
{
    if (respectProtection && protection) return 0;
    SessionTransitionNodeView *node = nodes;
    for (int index = 0; index < nodeCount; ++index, ++node)
    {
        CameraVector at = node->position;
        if (index % 3) continue;
        if (emitItems && !OutsideTransitionRectangle(at, 32.0)) EmitTransitionItem(at);
        EmitTransitionEffect(at, nodeScript * 2 + 4);
    }
    transitionState = 1;
    return 0;
}
