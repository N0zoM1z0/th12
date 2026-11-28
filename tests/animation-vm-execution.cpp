#include "AnimationVmExecutionState.hpp"
#include "MainRuntime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "Random.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include "SecondaryActorAnimation.hpp"
#include "SecondaryInstructionUi.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionRetention.hpp"
#include "SecondaryMasterCleanup.hpp"
#include "SecondaryActorEnding.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};
CameraVector g_AnimationExternalVector = {1.0f, 2.0f, 3.0f};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];
void *g_SessionOwner43e4, *g_SessionOwner4524;
unsigned int g_StageResourceFlags;
ActorInstructionPositionCache g_ActorInstructionPositionCache;
SecondaryMasterView *g_SecondaryMaster;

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

namespace
{
typedef AnimationVmExecutionView Vm;
struct Command
{
    AnimationVmInstruction header;
    AnimationVmOperand args[10];
};
struct Program
{
    Command commands[24];
    int count;
    Program() : count(0) { memset(commands, 0, sizeof(commands)); }
    Command &Add(int opcode, int time = 0, unsigned short references = 0)
    {
        assert(count < 24);
        Command &c = commands[count++];
        c.header.opcode = static_cast<short>(opcode);
        c.header.byteSize = sizeof(Command);
        c.header.time = static_cast<short>(time);
        c.header.references = references;
        return c;
    }
    int Offset(int index) const { return index * sizeof(Command); }
};
void Start(Vm &vm, Program &program)
{
    memset(&vm, 0, sizeof(vm));
    vm.scriptStart = reinterpret_cast<unsigned char *>(program.commands);
    vm.instruction = &program.commands[0].header;
    vm.time.scale = &g_AnimationTimeScale;
    vm.time.flags = 1;
    vm.scale.x = vm.scale.y = 1.0f;
    vm.color.value = 0xffffffff;
}
int Execute(Vm &vm) { return ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&vm)); }
struct HookVm : Vm
{
    int FinishEarly()
    {
        assert(g_AnimationTimeScale == 1.0f);
        integers[0] = 91;
        return 1;
    }
};
AnimationVmExecutionHook EarlyHook()
{
    int (HookVm::*member)() = &HookVm::FinishEarly;
    typedef char SingleInheritanceMemberSize[sizeof(member) == sizeof(AnimationVmExecutionHook) ? 1 : -1];
    AnimationVmExecutionHook callback;
    // Install a real VC9 member callback in the observed one-word physical slot.
    memcpy(&callback, &member, sizeof(callback));
    return callback;
}
void EntryAndClock()
{
    Program program;
    program.Add(0, 100);
    Vm vm;
    Start(vm, program);
    vm.instruction = NULL;
    vm.flags = 0x80040000;
    g_AnimationTimeScale = 0.25f;
    assert(Execute(vm) == 1 && g_AnimationTimeScale == 0.25f);
    vm.instruction = &program.commands[0].header;
    assert(Execute(vm) == 0 && g_AnimationTimeScale == 0.25f && vm.time.current == 0);
    vm.flags = 0x80000000;
    vm.angularVelocity.z = 0.5f;
    vm.scaleVelocity.x = 2.0f;
    assert(Execute(vm) == 0 && g_AnimationTimeScale == 0.25f);
    assert(vm.time.current == 1 && vm.time.previous == 0 && vm.rotation.z == 0.5f && vm.scale.x == 3.0f);
    vm.executionHook = EarlyHook();
    int previous = vm.time.current;
    assert(Execute(vm) == 1 && g_AnimationTimeScale == 1.0f && vm.time.current == previous);
    assert(vm.integers[0] == 91);
    Start(vm, program);
    g_AnimationTimeScale = 0.25f;
    assert(Execute(vm) == 0 && vm.time.current == 0 && vm.time.fraction == 0.25f);
    g_AnimationTimeScale = 1.0f;
}
void ArithmeticAndReferences()
{
    Program program;
    Command &sum = program.Add(18, 0, 1);
    sum.args[0].integer = 10000; sum.args[1].integer = INT_MAX; sum.args[2].integer = 1;
    Command &copy = program.Add(7, 0, 3);
    copy.args[0].real = 10004.0f; copy.args[1].real = 10000.0f;
    Command &mod = program.Add(17, 0, 1);
    mod.args[0].real = 10001.0f; mod.args[1].real = 4.0f;
    Command &random = program.Add(40, 0, 1);
    random.args[0].integer = 10002; random.args[1].integer = 0;
    Command &packed = program.Add(65, 0, 0xffff);
    packed.args[0].halves.low = 2; packed.args[0].halves.high = 1;
    program.Add(0); program.Add(64); program.Add(200); program.Add(2);
    Vm vm;
    Start(vm, program);
    vm.integers[1] = 15;
    unsigned int primary = g_PrimaryRandomState.calls, secondary = g_TextRandomState.calls;
    assert(Execute(vm) == 1 && !vm.instruction);
    assert(vm.integers[0] == INT_MIN && vm.reals[0] == static_cast<float>(INT_MIN));
    // 10001 is a readable integer selector, but a float destination falls back
    // to the writable operand itself. Compound fmod must resolve its left value.
    assert(mod.args[0].real == 3.0f && vm.integers[1] == 15);
    assert(vm.integers[2] == 0 && g_PrimaryRandomState.calls == primary && g_TextRandomState.calls == secondary);
    assert(((vm.flags >> 19) & 3) == 2 && ((vm.flags >> 21) & 3) == 1);

    Program bezier;
    Command &curve = bezier.Add(100, 0, 0x300);
    curve.args[0].integer = 20;
    for (int i = 1; i < 10; ++i) curve.args[i].real = static_cast<float>(i);
    curve.args[8].real = 10004.0f; curve.args[9].real = 10005.0f;
    bezier.Add(2);
    Start(vm, bezier); vm.reals[0] = 30.0f; vm.reals[1] = 40.0f;
    assert(Execute(vm) == 1 && vm.positionTween.duration == 20 && vm.positionTween.mode == 8);
    assert(vm.positionTween.control1.x == 1.0f && vm.positionTween.control2.x == 7.0f);
    assert(vm.positionTween.control2.y == 30.0f && vm.positionTween.control2.z == 40.0f);
    assert(vm.positionTween.target.x == 4.0f && vm.positionTween.target.y == 5.0f && vm.positionTween.target.z == 6.0f);
}
void OrderedComparisons()
{
    union { unsigned int bits; float real; } nan;
    nan.bits = 0x7fc00001;
    for (int opcode = 29; opcode <= 39; opcode += 2)
    {
        Program program;
        Command &branch = program.Add(opcode);
        branch.args[0].real = nan.real; branch.args[1].real = 1.0f;
        branch.args[2].integer = program.Offset(3); branch.args[3].integer = 0;
        Command &no = program.Add(6, 0, 1);
        no.args[0].integer = 10000; no.args[1].integer = 1;
        program.Add(2);
        Command &yes = program.Add(6, 0, 1);
        yes.args[0].integer = 10000; yes.args[1].integer = 2;
        program.Add(2);
        Vm vm; Start(vm, program);
        assert(Execute(vm) == 1 && vm.integers[0] == (opcode == 31 ? 2 : 1));
    }
}
void EventWaitAndRestore()
{
    Program program;
    program.Add(63);
    Command &marker = program.Add(64, 10); marker.args[0].integer = 7;
    Command &handler = program.Add(6, 10, 1);
    handler.args[0].integer = 10000; handler.args[1].integer = 55;
    program.Add(81, 10);
    program.Add(-1);
    Vm vm; Start(vm, program);
    vm.event = 7; vm.flags = 0x2000;
    vm.time.current = 7; vm.time.previous = 6; vm.time.fraction = 7.0f; vm.time.flags = 5;
    vm.scaleVelocity.y = 2.0f;
    assert(Execute(vm) == 0 && vm.integers[0] == 55 && !vm.event);
    assert(vm.savedInstruction == &program.commands[0].header && vm.savedTime.current == 7);
    assert(vm.savedTime.previous == 6 && vm.savedTime.fraction == 7.0f && vm.savedTime.flags == 5);
    assert(vm.instruction == &program.commands[0].header && vm.time.current == 7 && vm.time.fraction == 7.0f);
    assert(vm.scale.y == 3.0f && (vm.flags & 0x2000));

    Program fallback;
    fallback.Add(63);
    Command &first = fallback.Add(64); first.args[0].integer = -1;
    Command &old = fallback.Add(6, 0, 1); old.args[0].integer = 10000; old.args[1].integer = 1;
    fallback.Add(2);
    Command &last = fallback.Add(64); last.args[0].integer = -1;
    Command &selected = fallback.Add(6, 0, 1); selected.args[0].integer = 10000; selected.args[1].integer = 2;
    fallback.Add(2); fallback.Add(-1);
    Start(vm, fallback); vm.event = 123;
    assert(Execute(vm) == 1 && vm.integers[0] == 2 && !vm.event);

    Program missing;
    missing.Add(63); missing.Add(-1);
    Start(vm, missing); vm.event = 99; vm.uvVelocity.x = 2.25f;
    assert(Execute(vm) == 0 && !vm.event && vm.time.current == 0 && vm.uvOffset.x == 1.25f);
}
SceneAnimationFileView firstFile, secondFile;
AnimationChunkHeaderView data;
AnimationSpriteView sprites[265];
int selectorCalls;
int __fastcall SelectSprite(Vm *vm, int input)
{
    assert((vm->flags & 1) && input == 4);
    ++selectorCalls;
    vm->file = &secondFile;
    vm->instruction = NULL; // Ordinary advance must still use the captured instruction.
    return 8;
}
void SpriteBindingAndRandom()
{
    memset(sprites, 0, sizeof(sprites));
    firstFile.data = secondFile.data = &data;
    firstFile.sprites = secondFile.sprites = sprites;
    sprites[8].width = 37.0f; sprites[8].height = 29.0f;
    sprites[8].textureWidth = sprites[8].textureHeight = 128.0f;
    sprites[264] = sprites[8]; sprites[264].width = 91.0f;
    Program program;
    Command &bind = program.Add(3); bind.args[0].integer = 4;
    program.Add(2);
    Vm vm; Start(vm, program); vm.spriteSelector = SelectSprite; vm.file = &firstFile;
    vm.time.current = 9;
    assert(Execute(vm) == 1 && selectorCalls == 1 && vm.file == &secondFile);
    assert(vm.spriteId == 8 && vm.width == 37.0f && vm.spriteChangeTime == 9);
    Start(vm, program); vm.file = &firstFile;
    bind.args[0].integer = -5;
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(g_AsciiScene); g_AsciiScene->transitionFile = &secondFile;
    assert(Execute(vm) == 1 && vm.spriteId == 264 && vm.width == 91.0f);
    free(g_AsciiScene); g_AsciiScene = NULL;

    Program random;
    Command &choose = random.Add(102); choose.args[0].integer = 8; choose.args[1].integer = 1;
    random.Add(2);
    Start(vm, random); vm.file = &firstFile; vm.flags2 = 1;
    unsigned int primary = g_PrimaryRandomState.calls, secondary = g_TextRandomState.calls;
    assert(Execute(vm) == 1 && vm.spriteId == 8);
    assert(g_PrimaryRandomState.calls == primary && g_TextRandomState.calls == secondary + 2);
}
void RelatedFactoryRecursion()
{
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(g_RenderBatch);
    Program child;
    Command &write = child.Add(6, 0, 1); write.args[0].integer = 10000; write.args[1].integer = 77;
    child.Add(2);
    unsigned char *scripts[1] = {reinterpret_cast<unsigned char *>(child.commands)};
    firstFile.scripts = scripts;
    Program program;
    Command &create = program.Add(96); create.args[0].integer = 0;
    create.args[1].real = 12.0f; create.args[2].real = 14.0f;
    program.Add(2);
    Vm parent; Start(parent, program); parent.file = &firstFile; parent.layer = 9;
    assert(Execute(parent) == 1);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    assert(registry->first && registry->executedScripts == 1);
    Vm *created = reinterpret_cast<Vm *>(registry->first->vm);
    assert(created->parent == &parent && created->layer == 9 && created->integers[0] == 77);
    assert(created->extraOffset.x == 12.0f && created->extraOffset.y == 14.0f);
    assert(!created->instruction);
    // Native factory ORs this bit before BindScript calls the full VM reset.
    assert(created->flags2 == 0);
    assert(reinterpret_cast<SceneAnimationVmView *>(&parent)->drawNode.next ==
        &reinterpret_cast<SceneAnimationVmView *>(created)->drawNode);
    free(g_RenderBatch); g_RenderBatch = NULL;
}
void GeometryAndTweenPhase()
{
    Program program; program.Add(0, 100);
    Vm vm; Start(vm, program);
    vm.flags = 13u << 23;
    vm.scale.x = 2.0f; vm.scale.y = 4.0f;
    vm.rotation.x = 1.0f; vm.rotation.z = 0.5f;
    vm.position.x = 2.0f; vm.position.z = 3.0f;
    vm.integers[0] = 3; vm.integers[1] = 2;
    RenderVertex vertices[8]; memset(vertices, 0, sizeof(vertices)); vm.generated = vertices;
    assert(Execute(vm) == 0);
    assert(vertices[0].x == 7.0f && vertices[0].y == 0.0f && vertices[0].z == 3.0f);
    assert(vertices[1].x == 5.0f && vertices[1].y == 0.0f && vertices[4].v == 2.0f);
    Start(vm, program); vm.flags = 9u << 23; vm.generated = vertices;
    vm.scale.x = 2.0f; vm.scale.y = 4.0f; vm.integers[0] = 4; vm.integers[1] = 2;
    assert(Execute(vm) == 0);
    assert(vertices[6].x == vertices[0].x && vertices[7].x == vertices[1].x);
    assert(vertices[6].v == 2.0f && vertices[7].v == 2.0f);
    Start(vm, program);
    vm.uvVelocity.x = 0.25f;
    vm.uVelocityTween.duration = 2; vm.uVelocityTween.initial = 0.25f; vm.uVelocityTween.target = 0.75f;
    vm.uVelocityTween.time.flags = 1; vm.uVelocityTween.time.scale = &g_AnimationTimeScale;
    assert(Execute(vm) == 0 && vm.uvOffset.x == 0.25f && vm.uvVelocity.x == 0.5f);
    assert(Execute(vm) == 0 && vm.uvOffset.x == 0.75f && vm.uvVelocity.x == 0.75f);
}
void ActorFactoryPublication()
{
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(g_RenderBatch);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmPoolView *pool = reinterpret_cast<SceneVmPoolView *>(g_RenderBatch);
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000; write.args[1].integer = 73;
    program.Add(2);
    unsigned char *scripts[2] = {NULL, reinterpret_cast<unsigned char *>(program.commands)};
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file)); file.scripts = scripts;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    registry->nextId = 0xffffffffu; file.unknown130 = 0xffffffffu;
    SceneAnimationVmView *oldHead = NULL;
    for (int locked = 0; locked != 2; ++locked)
    {
        for (int explicitLayer = 0; explicitLayer != 2; ++explicitLayer)
        {
            SceneAnimationVmView *slot = &pool->vms[pool->cursor];
            slot->layer = -13;
            memset(&slot->offset, 0xa5, sizeof(slot->offset));
            g_MainRuntime.flags = locked ? 0x8000 : 0;
            AnimationVmId id = CreateActorAnimationVmId(&file, 1, explicitLayer ? 29 : -1);
            assert(id.value && id.value == slot->id && registry->first == &slot->updateNode);
            if (!oldHead) assert(id.value == 1 && file.unknown130 == 0);
            else assert(slot->updateNode.next == &oldHead->updateNode &&
                oldHead->updateNode.previous == &slot->updateNode);
            assert(!slot->updateNode.previous && registry->firstTail == &pool->vms[0].updateNode);
            assert(!registry->second && !registry->secondTail);
            assert(slot->layer == (explicitLayer ? 29 : -13));
            assert(slot->offset.x == 0 && slot->offset.y == 0 && slot->offset.z == 0);
            Vm *full = reinterpret_cast<Vm *>(slot);
            assert(full->integers[0] == 73 && !full->instruction && !full->flags2);
            assert(registry->executedScripts == static_cast<unsigned int>(locked * 2 + explicitLayer + 1));
            assert(!g_MainRuntime.criticalDepth[9]);
            oldHead = slot;
        }
    }
    // Missing and busy scripts still count allocation and publish the cleared VM.
    for (int busy = 0; busy != 2; ++busy)
    {
        file.busy = busy;
        SceneAnimationVmView *slot = &pool->vms[pool->cursor];
        unsigned int before = file.unknown130;
        AnimationVmId id = CreateActorAnimationVmId(&file, busy ? 1 : 0, 29);
        assert(file.unknown130 == before + 1 && id.value == slot->id);
        assert(registry->first == &slot->updateNode && slot->updateNode.next == &oldHead->updateNode);
        assert(!slot->file && !slot->layer && !slot->flags2 && !slot->offset.x);
        assert(registry->executedScripts == 4 && !g_MainRuntime.criticalDepth[9]);
        oldHead = slot;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    g_MainRuntime.flags = 0;
    free(g_RenderBatch); g_RenderBatch = NULL;
}

void InstructionUiStorage()
{
    CameraVector input = {-224.0f, -16.0f, -0.0f};
    g_ActorInstructionPositionCache.flags = 0x80000000;
    CameraVector *result = CacheActorInstructionPosition(&input);
    assert(result == &g_ActorInstructionPositionCache.position);
    assert(result->x == 0 && result->y == 0 && (_copysign(1.0, result->z) < 0));
    assert(g_ActorInstructionPositionCache.flags == 0x80000001);
    CacheActorInstructionPosition(result);
    assert(result->x == 224 && result->y == 16 && (_copysign(1.0, result->z) < 0));
    assert(g_ActorInstructionPositionCache.flags == 0x80000001);

    ActorInstructionPopupOwner *owner = static_cast<ActorInstructionPopupOwner *>(
        calloc(1, sizeof(ActorInstructionPopupOwner)));
    assert(owner); g_SessionOwner4524 = owner;
    owner->nextPopup = 9;
    ActorInstructionPopup &last = owner->popups[9];
    memset(&last, 0xa4, sizeof(last));
    CameraVector position = {1.5f, -2.5f, -0.0f};
    PublishActorInstructionPopup(INT_MAX, &position, 0x11223344);
    const unsigned char expected[] = {7, 4, 6, 3, 8, 4, 7, 4, 1, 2};
    assert(owner->nextPopup == 10 && last.active == 1 && last.digitCount == 10);
    assert(!memcmp(last.digits, expected, sizeof(expected)) && last.digits[10] == 0xa4);
    assert(last.value018 == 0x11223344 && !memcmp(&last.position, &position, sizeof(position)));
    assert(last.time.previous == -1 && last.time.current == 0 && last.time.fraction == 0);
    assert(last.time.scale == &g_AnimationTimeScale && last.time.flags == 0xa4a4a4a5);
    assert(last.unknown030[0] == 0xa4 && last.unknown03a[0] == 0xa4);
    float alternateScale = 0.5f;
    ActorInstructionPopup &first = owner->popups[0];
    first.time.flags = 0x81; first.time.scale = &alternateScale;
    PublishActorInstructionPopup(0, &position, 0xffffffffu);
    assert(owner->nextPopup == 1 && first.digits[0] == 0 && first.digitCount == 1);
    assert(first.time.flags == 0x81 && first.time.scale == &alternateScale);
    PublishActorInstructionPopup(INT_MIN, &position, 7);
    assert(owner->popups[1].digits[0] == 10 && owner->popups[1].digitCount == 1);
    owner->nextPopup = 14;
    PublishActorInstructionPopup(-1, &position, 9);
    assert(owner->nextPopup == 1 && first.digits[0] == 10 && first.value018 == 9);
    free(owner); g_SessionOwner4524 = NULL;
}

void InstructionHostAnimationPublication()
{
    SessionMainRuntimePrefixView &runtime =
        *reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
    runtime.mode = 8; g_SessionOwner43e4 = NULL;
    PublishActorInstructionHostAnimation();
    runtime.mode = 0; g_StageResourceFlags = 0x20;
    PublishActorInstructionHostAnimation();
    g_StageResourceFlags = 0;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    SessionRetainedHostPrefixView *host = static_cast<SessionRetainedHostPrefixView *>(
        calloc(1, sizeof(SessionRetainedHostPrefixView)));
    assert(g_RenderBatch && host); g_SessionOwner43e4 = host;
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000; write.args[1].integer = 93;
    program.Add(2);
    unsigned char *scripts[1] = {reinterpret_cast<unsigned char *>(program.commands)};
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file)); file.scripts = scripts;
    host->retainedFile = reinterpret_cast<AnimationFileView *>(&file);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        PublishActorInstructionHostAnimation();
        SceneAnimationVmView *vm = registry->firstTail->vm;
        assert(reinterpret_cast<Vm *>(vm)->integers[0] == 93 && vm->scriptId == 0);
        assert(vm->layer == 23 && vm->offset.x == 0 && vm->offset.y == 0 && vm->offset.z == 0);
        assert(file.unknown130 == static_cast<unsigned int>(locked + 1));
        assert(registry->executedScripts == static_cast<unsigned int>(locked + 1));
        assert(!registry->second && !g_MainRuntime.criticalDepth[9]);
    }
    assert(registry->first != registry->firstTail &&
        registry->first->next == registry->firstTail && registry->firstTail->previous == registry->first);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    g_MainRuntime.flags = 0; free(host); free(g_RenderBatch);
    g_SessionOwner43e4 = NULL; g_RenderBatch = NULL;
}

void MasterCleanupPublication()
{
    const unsigned int flags[6] = {0, 0xa0, 0x600500, 0, 0x600400, 0x100};
    const bool eligible[6] = {true, false, true, true, false, true};
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*master)));
    SecondaryActorConstructionView *actors = static_cast<SecondaryActorConstructionView *>(
        calloc(6, sizeof(SecondaryActorConstructionView)));
    assert(master && actors); g_SecondaryMaster = master;
    SecondaryMasterActorNodeView nodes[6];
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000; write.args[1].integer = 96;
    program.Add(2);
    unsigned char *scripts[2] = {NULL, reinterpret_cast<unsigned char *>(program.commands)};
    SceneAnimationFileView file;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
        assert(g_RenderBatch);
        memset(master, 0, sizeof(*master)); memset(&file, 0, sizeof(file)); file.scripts = scripts;
        master->actorFile = reinterpret_cast<AnimationFileView *>(&file);
        master->first = nodes; master->last = nodes + 5; master->count = 6;
        master->time.scale = &g_AnimationTimeScale; master->time.flags = 1;
        for (int i = 0; i < 6; ++i)
        {
            nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(&actors[i]);
            nodes[i].next = i == 5 ? NULL : nodes + i + 1;
            actors[i].state.flags = flags[i];
            actors[i].state.world.position.x = static_cast<float>(i);
            SecondaryActorEndingSettings &ending =
                *reinterpret_cast<SecondaryActorEndingSettings *>(actors[i].state.unknown1678);
            ending.script = i == 3 ? -1 : 1; ending.fileIndex = 0;
        }
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        RequestSecondaryMasterActorCleanup();
        for (int i = 0; i < 6; ++i)
            assert(actors[i].state.flags == (flags[i] | (eligible[i] ? 0x1000000 : 0)));
        assert(master->first == nodes && master->last == nodes + 5 && master->count == 6);
        assert(master->time.current == 1 && master->time.previous == 0);
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        assert(file.unknown130 == 3 && registry->executedScripts == 3 && !registry->second);
        SceneVmNodeView *node = registry->first;
        for (int i = 0; i < 3; ++i)
        {
            assert(node && node->vm->layer == 4 && reinterpret_cast<Vm *>(node->vm)->integers[0] == 96);
            assert(node->vm->offset.x == (i == 0 ? 224.0f : i == 1 ? 226.0f : 229.0f));
            assert(node->vm->offset.y == 16.0f);
            node = node->next;
        }
        assert(!node && !g_MainRuntime.criticalDepth[9]);
        master->first = NULL;
        RequestSecondaryMasterActorCleanup();
        assert(master->time.current == 2 && file.unknown130 == 3);
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    g_MainRuntime.flags = 0; free(actors); free(master); g_SecondaryMaster = NULL;
}
}
int main()
{
    EntryAndClock(); ArithmeticAndReferences(); OrderedComparisons();
    EventWaitAndRestore(); SpriteBindingAndRandom(); RelatedFactoryRecursion(); GeometryAndTweenPhase();
    ActorFactoryPublication();
    InstructionUiStorage(); InstructionHostAnimationPublication();
    MasterCleanupPublication();
    return 0;
}
