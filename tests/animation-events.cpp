#include "AnimationVmExecutionState.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime = {0};
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};
CameraVector g_AnimationExternalVector = {1.0f, 2.0f, 3.0f};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];

// Only unexercised SDK math entrypoints are fixtures. Unexpected drawing fails
// immediately; the interpreter and every owned provider use maintained source.
static __declspec(noreturn) void UnexpectedSdkMath() { abort(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *, const CameraVector *,
    const D3DVIEWPORT9 *, const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *, const CameraVector *, const D3DMATRIX *) { UnexpectedSdkMath(); }

struct EventVm : AnimationEventVmView
{
    unsigned char executionTail[0x4b4 - sizeof(AnimationEventVmView)];
    int OnExecute();
};
typedef char FullEventVmStorage[sizeof(EventVm) == sizeof(AnimationVmExecutionView) ? 1 : -1];
static EventVm parent, first, second, replacement, later, nested;
static AnimationEventNodeView n0, n1, n2, n3;
static int trace[32], traceSize, mode, expectedEvent;
enum { Normal, SuppressInCallback, ReplaceHead, ReplacePayloadAndNext, SuppressInExecute };

static short OriginalEvent(unsigned int id)
{
    return static_cast<short>(id + 10);
}

static void __fastcall EventFixture(AnimationEventVmView *vm, int event)
{
    assert(event == expectedEvent); // Negative SHORT is sign-extended.
    assert(vm->event == OriginalEvent(vm->id)); // Callback precedes the store.
    trace[traceSize++] = 100 + vm->id;
    if (vm == &parent && mode == SuppressInCallback) vm->marker018 = vm;
    if (vm == &parent && mode == ReplaceHead) vm->related = &n1;
    if (vm == &first && mode == ReplacePayloadAndNext)
    {
        n0.vm = &replacement;
        n0.next = &n2;
    }
}

// Actual VM reaches this real member hook after event consumption and frame work.
int EventVm::OnExecute()
{
    AnimationVmExecutionView *vm = reinterpret_cast<AnimationVmExecutionView *>(this);
    assert(!event && vm->integers[0] == 1);
    assert(vm->savedInstruction && vm->savedTime.flags == 1);
    trace[traceSize++] = 200 + id;
    if (this == &parent && mode == SuppressInExecute) marker018 = this;
    return 0;
}

static AnimationVmExecutionHook ExecutionHook()
{
    int (EventVm::*member)() = &EventVm::OnExecute;
    typedef char MemberSize[sizeof(member) == sizeof(AnimationVmExecutionHook) ? 1 : -1];
    AnimationVmExecutionHook hook;
    memcpy(&hook, &member, sizeof(hook));
    return hook;
}
struct EventCommand
{
    AnimationVmInstruction header;
    AnimationVmOperand args[2];
};
static EventCommand script[5];

static void Reset(int setting, short event)
{
    AnimationEventVmView *vms[] = { &parent, &first, &second, &replacement, &later, &nested };
    for (int i = 0; i < 6; ++i)
    {
        memset(vms[i], 0, sizeof(EventVm));
        AnimationVmExecutionView *full = reinterpret_cast<AnimationVmExecutionView *>(vms[i]);
        full->scriptStart = reinterpret_cast<unsigned char *>(script);
        full->instruction = &script[0].header;
        full->time.scale = &g_AnimationTimeScale;
        full->time.flags = 1;
        full->executionHook = ExecutionHook();
        vms[i]->id = i == 0 ? 77 : i;
        vms[i]->event = OriginalEvent(vms[i]->id);
        vms[i]->callback = EventFixture;
    }
    n0.vm = &first; n0.next = &n1;
    n1.vm = &second; n1.next = 0;
    n2.vm = &later; n2.next = 0;
    n3.vm = &nested; n3.next = 0;
    parent.related = &n0;
    first.related = &n3;
    traceSize = 0;
    mode = setting;
    expectedEvent = event;
}

static void Expect(const int *expected, int count)
{
    assert(traceSize == count);
    for (int i = 0; i < count; ++i) assert(trace[i] == expected[i]);
    assert(nested.event == OriginalEvent(nested.id)); // No recursive propagation.
}

int main()
{
    memset(script, 0, sizeof(script));
    for (int i = 0; i < 5; ++i) script[i].header.byteSize = sizeof(EventCommand);
    script[0].header.opcode = 63; // Saved instruction and restored waiting point.
    script[1].header.opcode = 64; script[1].args[0].integer = -1;
    script[2].header.opcode = 6; script[2].header.references = 1;
    script[2].args[0].integer = 10000; script[2].args[1].integer = 1;
    script[3].header.opcode = 63; // Executes frame work and the installed member hook.
    script[4].header.opcode = -1;
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists != 0);
    AnimationBindingNodeView root = { reinterpret_cast<AnimationBindingVmView *>(&parent), 0 };
    lists->first = &root;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    Reset(Normal, -1234);
    SignalSecondaryAnimationEvent(AnimationVmId(77), -1234);
    const int notified[] = { 177, 101, 102 };
    Expect(notified, 3);
    assert(parent.event == -1234 && first.event == -1234 && second.event == -1234);

    Reset(SuppressInCallback, 5);
    SignalSecondaryAnimationEvent(AnimationVmId(77), 5);
    const int parentOnly[] = { 177 };
    Expect(parentOnly, 1);
    assert(first.event == OriginalEvent(first.id));
    Reset(ReplaceHead, 5);
    SignalSecondaryAnimationEvent(AnimationVmId(77), 5);
    const int changedHead[] = { 177, 102 };
    Expect(changedHead, 2);
    assert(first.event == OriginalEvent(first.id) && second.event == 5);

    Reset(ReplacePayloadAndNext, -2);
    SignalSecondaryAnimationEvent(AnimationVmId(77), -2);
    const int changedNext[] = { 177, 101, 104 };
    Expect(changedNext, 3);
    assert(first.event == -2 && replacement.event == OriginalEvent(replacement.id));
    assert(second.event == OriginalEvent(second.id) && later.event == -2);

    Reset(Normal, -2);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), -2);
    const int executed[] = { 177, 277, 101, 201, 102, 202 };
    Expect(executed, 6);
    Reset(SuppressInExecute, 7);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), 7);
    const int executedParent[] = { 177, 277 };
    Expect(executedParent, 2);
    Reset(ReplacePayloadAndNext, -2);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), -2);
    const int reloadedPayload[] = { 177, 277, 101, 203, 104, 204 };
    Expect(reloadedPayload, 6);
    assert(first.event == -2 && !replacement.event);

    Reset(Normal, 1);
    parent.callback = first.callback = second.callback = 0;
    SignalAndExecuteAnimationEvent(AnimationVmId(77), 1);
    const int noCallbacks[] = { 277, 201, 202 };
    Expect(noCallbacks, 3);
    Reset(Normal, 1);
    SignalSecondaryAnimationEvent(AnimationVmId(99), 1);
    SignalAndExecuteAnimationEvent(AnimationVmId(0), 1);
    Expect(0, 0);
    free(lists);
    return 0;
}
