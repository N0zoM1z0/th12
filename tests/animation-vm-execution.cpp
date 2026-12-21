#include "AnimationVmExecutionState.hpp"
#include "AnimationRandom.hpp"
#include "GeneratedAnimation.hpp"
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
#include "SessionDistortion.hpp"
#include "SessionScore.hpp"
#include "SessionHostEvents.hpp"
#include "SessionHostState.hpp"
#include "SecondaryActorEnding.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SessionActorRecordArea.hpp"
#include "SecondaryActorArea.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "StageSceneObjects.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectListServices.hpp"
#include "SessionObjectGeometry.hpp"
#include "SecondaryItemFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "LaserAnimationDescriptors.hpp"
#include "LaserLineInitialization.hpp"
#include <assert.h>
#include <float.h>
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
ActorInstructionPair g_ActorInstructionExternalPair = {7.0f, 8.0f};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];
void *g_SessionOwner43e4, *g_SessionOwner4524;
void *g_SessionOwner44f4;
SessionSettingsPrefixView g_SessionSettings;
unsigned int g_StageResourceFlags;
ActorInstructionPositionCache g_ActorInstructionPositionCache;
SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
StageDistortionGateView *g_StageDistortionGate;
StageResourceView *g_StagePrimary;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
// Synthetic input rows; the canonical table's data owner remains open.
LaserAnimationDescriptorView g_LaserAnimationDescriptors[2];
// Synthetic color inputs; the canonical three table owners remain open.
unsigned int g_SessionRecordSmallSpriteColors[4];
unsigned int g_SessionRecordMediumSpriteColors[4];
unsigned int g_SessionRecordLargeSpriteColors[4];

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
void FrameMotionPrecision()
{
    Program program;
    program.Add(0, 30000);
    Vm vm;
    Start(vm, program);
    // 4097 * 4097 = 16785409. Rounding the product before adding 1
    // would produce 16785408 instead of the native final 16785410.
    g_AnimationTimeScale = 4097.0f;
    vm.scale.x = 1.0f;
    vm.scale.y = -1.0f;
    vm.scaleVelocity.x = 4097.0f;
    vm.scaleVelocity.y = -4097.0f;
    assert(Execute(vm) == 0);
    assert(vm.scale.x == 16785410.0f && vm.scale.y == -16785410.0f);
    assert((vm.flags & 0xc) == 0xc && vm.time.current == 4097);
    assert(g_AnimationTimeScale == 4097.0f);

    Start(vm, program);
    g_AnimationTimeScale = 0.5f;
    vm.rotation.x = 0.25f; vm.rotation.y = -0.5f; vm.rotation.z = 1.0f;
    vm.angularVelocity.x = 0.5f; vm.angularVelocity.y = 0.5f; vm.angularVelocity.z = -1.0f;
    assert(Execute(vm) == 0);
    assert(vm.rotation.x == 0.5f && vm.rotation.y == -0.25f && vm.rotation.z == 0.5f);
    assert((vm.flags & 0xc) == 4 && vm.time.fraction == 0.5f);
    g_AnimationTimeScale = 1.0f;
}
void FrameUvWrapBoundaries()
{
    Program program;
    program.Add(0, 30000);
    const float savedScale = g_AnimationTimeScale;
    g_AnimationTimeScale = 1.0f;
    struct WrapCase { float offset, velocity, expected; };
    const WrapCase cases[] = {
        {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f}, {2.25f, 0.0f, 1.25f},
        {-2.25f, 0.0f, -1.25f}, {0.75f, 0.5f, 0.25f},
        {-0.25f, -0.5f, 0.25f},
        {0.9999999403953552f, 0.0000000298023223876953125f, 0.0f}
    };
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        Vm vm; Start(vm, program);
        vm.uvOffset.x = vm.uvOffset.y = cases[i].offset;
        vm.uvVelocity.x = vm.uvVelocity.y = cases[i].velocity;
        assert(Execute(vm) == 0);
        assert(vm.uvOffset.x == cases[i].expected && vm.uvOffset.y == cases[i].expected);
        assert(vm.time.current == 1 && vm.time.previous == 0);
    }
    // Both ordered comparisons leave an unordered rounded result unwrapped.
    const unsigned int payloads[] = {0x7fc12345u, 0xffc23456u};
    for (unsigned int i = 0; i < sizeof(payloads) / sizeof(payloads[0]); ++i)
    {
        Vm vm; Start(vm, program);
        memcpy(&vm.uvOffset.x, &payloads[i], sizeof(float));
        memcpy(&vm.uvOffset.y, &payloads[i], sizeof(float));
        assert(Execute(vm) == 0);
        unsigned int x, y;
        memcpy(&x, &vm.uvOffset.x, sizeof(x));
        memcpy(&y, &vm.uvOffset.y, sizeof(y));
        assert(x == payloads[i] && y == payloads[i]);
    }
    g_AnimationTimeScale = savedScale;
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

    curve.header.references = 0x3ff;
    curve.args[0].integer = 10002;
    for (int i = 1; i < 10; ++i) curve.args[i].real = i & 1 ? 10000.0f : 10001.0f;
    Start(vm, bezier);
    vm.integers[0] = 16777217;
    vm.integers[1] = -16777217;
    vm.integers[2] = 25;
    vm.flags |= 0x200;
    vm.extraOffset.x = 4.0f; vm.extraOffset.y = -2.0f; vm.extraOffset.z = 9.0f;
    assert(Execute(vm) == 1 && vm.positionTween.duration == 25 && vm.positionTween.mode == 8);
    assert(vm.positionTween.initial.x == 4.0f && vm.positionTween.initial.y == -2.0f &&
           vm.positionTween.initial.z == 9.0f);
    assert(vm.positionTween.control1.x == 16777216.0f && vm.positionTween.control1.y == -16777216.0f &&
           vm.positionTween.control1.z == 16777216.0f);
    assert(vm.positionTween.control2.x == 16777216.0f && vm.positionTween.control2.y == -16777216.0f &&
           vm.positionTween.control2.z == 16777216.0f);
    assert(vm.positionTween.target.x == -16777216.0f && vm.positionTween.target.y == 16777216.0f &&
           vm.positionTween.target.z == -16777216.0f);
}
void IntegerRandomRanges()
{
    const RandomStateView savedPrimary = g_PrimaryRandomState;
    const RandomStateView savedText = g_TextRandomState;
    const RandomStateView primarySeed = {0x1234, 0x55aa, 7};
    const RandomStateView textSeed = {0x5678, 0xaa55, 13};
    const int ranges[] = {0, 1, 37, -1};
    for (unsigned int r = 0; r < sizeof(ranges) / sizeof(ranges[0]); ++r)
    {
        for (int primary = 0; primary < 2; ++primary)
        {
            for (int mask = 0; mask < 4; ++mask)
            {
                Program program;
                Command &op = program.Add(40, 0, static_cast<unsigned short>(mask));
                op.args[0].integer = mask & 1 ? 10001 : 73;
                op.args[1].integer = mask & 2 ? 10000 : ranges[r];
                program.Add(2);
                Vm vm; Start(vm, program);
                vm.flags2 = static_cast<unsigned int>(primary);
                vm.integers[0] = ranges[r];
                vm.integers[1] = 73;
                g_PrimaryRandomState = primarySeed;
                g_TextRandomState = textSeed;
                RandomStateView expectedPrimary = primarySeed;
                RandomStateView expectedText = textSeed;
                unsigned int expected = 0;
                if (ranges[r])
                    expected = RandomNext32(primary ? &expectedPrimary : &expectedText) %
                        static_cast<unsigned int>(ranges[r]);
                assert(Execute(vm) == 1 && !vm.instruction);
                assert(vm.integers[0] == ranges[r]);
                assert(op.args[1].integer == (mask & 2 ? 10000 : ranges[r]));
                if (mask & 1)
                    assert(static_cast<unsigned int>(vm.integers[1]) == expected &&
                        op.args[0].integer == 10001);
                else
                    assert(static_cast<unsigned int>(op.args[0].integer) == expected &&
                        vm.integers[1] == 73);
                assert(!memcmp(&g_PrimaryRandomState, &expectedPrimary, sizeof(expectedPrimary)));
                assert(!memcmp(&g_TextRandomState, &expectedText, sizeof(expectedText)));
            }
        }
    }
    g_PrimaryRandomState = savedPrimary;
    g_TextRandomState = savedText;
}
void ExplicitIntegerArithmetic()
{
    const int opcodes[] = {18, 20, 22, 24, 26};
    const int expected[] = {-13, -21, -68, -4, -1};
    for (int i = 0; i < 5; ++i)
    {
        for (int mask = 0; mask < 8; ++mask)
        {
            Program program;
            Command &op = program.Add(opcodes[i], 0, static_cast<unsigned short>(mask));
            op.args[0].integer = mask & 1 ? 10002 : 0;
            op.args[1].integer = mask & 2 ? 10000 : -17;
            op.args[2].integer = mask & 4 ? 10001 : 4;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.integers[0] = -17;
            vm.integers[1] = 4;
            vm.integers[2] = 99;
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(vm.integers[0] == -17 && vm.integers[1] == 4);
            if (mask & 1)
                assert(vm.integers[2] == expected[i] && op.args[0].integer == 10002);
            else
                assert(op.args[0].integer == expected[i] && vm.integers[2] == 99);
        }
    }
}
void ExplicitIntegerCompoundArithmetic()
{
    const int opcodes[] = {6, 8, 10, 12, 14, 16};
    const int results[] = {4, -13, -21, -68, -4, -1};
    for (int i = 0; i < 6; ++i)
    {
        for (int mask = 0; mask < 4; ++mask)
        {
            Program program;
            Command &op = program.Add(opcodes[i], 0, static_cast<unsigned short>(mask));
            op.args[0].integer = mask & 1 ? 10000 : -17;
            op.args[1].integer = mask & 2 ? 10001 : 4;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.integers[0] = -17;
            vm.integers[1] = 4;
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(vm.integers[1] == 4);
            if (mask & 1)
                assert(vm.integers[0] == results[i] && op.args[0].integer == 10000);
            else
                assert(vm.integers[0] == -17 && op.args[0].integer == results[i]);
            assert(op.args[1].integer == (mask & 2 ? 10001 : 4));
        }
    }
}
void CapturedFloatArithmetic()
{
    // Use an integer reference not exactly representable as float. The
    // native arithmetic rounds each input before applying the operation.
    const int opcodes[] = {7, 9, 11, 13, 15, 19, 21, 23, 25};
    for (unsigned int k = 0; k < sizeof(opcodes) / sizeof(opcodes[0]); ++k)
    {
        int opcode = opcodes[k];
        for (int literal = 0; literal < 2; ++literal)
        {
            Program program;
            Command &op = program.Add(opcode, 0,
                static_cast<unsigned short>(literal ? 1 : opcode >= 19 ? 7 : 3));
            op.args[0].real = 10004.0f;
            op.args[1].real = literal ? (opcode >= 19 ? 16777216.0f : 2.0f) : (opcode >= 19 ? 10000.0f : 10001.0f);
            op.args[2].real = literal ? 2.0f : 10001.0f;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.integers[0] = 16777217;
            vm.integers[1] = 2;
            vm.reals[0] = 16777216.0f;
            float expected;
            switch (opcode)
            {
            case 7: expected = 2.0f; break;
            case 9: case 19: expected = 16777218.0f; break;
            case 11: case 21: expected = 16777214.0f; break;
            case 13: case 23: expected = 33554432.0f; break;
            default: expected = 8388608.0f; break;
            }
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(vm.reals[0] == expected && vm.integers[0] == 16777217 && vm.integers[1] == 2);
        }
    }
    // Subtract two rounded references to distinguish the native float
    // lanes from wide arithmetic on the unrounded integer values.
    Program program;
    Command &difference = program.Add(21, 0, 7);
    difference.args[0].real = 10004.0f;
    difference.args[1].real = 10000.0f;
    difference.args[2].real = 10001.0f;
    program.Add(2);
    Vm vm; Start(vm, program);
    vm.integers[0] = 16777217; vm.integers[1] = 16777216;
    assert(Execute(vm) == 1 && vm.reals[0] == 0.0f);
}
void GeneratedWidthAndCount()
{
    for (int opcode = 104; opcode <= 105; ++opcode)
    {
        for (unsigned short mask = 0; mask < 4; ++mask)
        {
            Program program;
            Command &setup = program.Add(opcode, 0, mask);
            if (mask & 1) setup.args[0].real = 10000.0f;
            else setup.args[0].bits = 0x80000000u;
            setup.args[1].integer = (mask & 2) ? 10001 : 11;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.flags = 0x2f800041;
            vm.integers[0] = 16777217;
            vm.integers[1] = 9;
            assert(Execute(vm) == 1 && !vm.instruction);
            const unsigned int mode = opcode == 104 ? 15 : 16;
            assert(vm.flags == (0x20000041u | (mode << 23)));
            assert(vm.integers[0] == ((mask & 2) ? 9 : 11) && vm.integers[1] == 9);
            if (mask & 1) assert(vm.width == 16777216.0f);
            else
            {
                unsigned int widthBits;
                memcpy(&widthBits, &vm.width, sizeof(widthBits));
                assert(widthBits == 0x80000000u);
            }
        }
        Program sequence;
        Command &first = sequence.Add(opcode);
        first.args[0].real = 8.5f;
        first.args[1].integer = -69;
        Command &second = sequence.Add(opcode == 104 ? 105 : 104, 0, 1);
        second.args[0].real = 10000.0f;
        second.args[1].integer = 17;
        sequence.Add(2);
        Vm vm; Start(vm, sequence);
        assert(Execute(vm) == 1 && vm.width == -69.0f && vm.integers[0] == 17);
    }
}
void DirectPositionLanes()
{
    float literal[] = {7.25f, 0.0f, 1.5f};
    const unsigned int negativeZero = 0x80000000u;
    memcpy(&literal[1], &negativeZero, sizeof(negativeZero));
    const float resolved[] = {16777216.0f, -16777216.0f, 31.0f};
    const CameraVector originalPosition = {120.0f, 4.0f, -1.0f};
    const CameraVector originalOffset = {121.0f, 5.0f, -2.0f};
    for (unsigned short mask = 0; mask < 8; ++mask)
    {
        Program program;
        Command &position = program.Add(48, 0, mask);
        float expected[3];
        for (int lane = 0; lane < 3; ++lane)
        {
            bool reference = (mask & (1 << lane)) != 0;
            position.args[lane].real = reference ? 10000.0f + lane : literal[lane];
            expected[lane] = reference ? resolved[lane] : literal[lane];
        }
        program.Add(2);
        for (int extra = 0; extra <= 1; ++extra)
        {
            Vm vm; Start(vm, program);
            vm.integers[0] = 16777217;
            vm.integers[1] = -16777217;
            vm.integers[2] = 31;
            vm.position = originalPosition;
            vm.extraOffset = originalOffset;
            if (extra) vm.flags |= 0x200;
            assert(Execute(vm) == 1);
            const CameraVector &selected = extra ? vm.extraOffset : vm.position;
            const CameraVector &untouched = extra ? vm.position : vm.extraOffset;
            const CameraVector &original = extra ? originalPosition : originalOffset;
            assert(memcmp(&selected, expected, sizeof(expected)) == 0);
            assert(memcmp(&untouched, &original, sizeof(untouched)) == 0);
        }
    }
}
void ScalarResultTails()
{
    Program program;
    Command &mod = program.Add(27, 0, 1);
    mod.args[0].real = 10004.0f; mod.args[1].real = -9.5f; mod.args[2].real = 4.0f;
    Command &acosOp = program.Add(45, 0, 1);
    acosOp.args[0].real = 10005.0f; acosOp.args[1].real = 1.0f;
    Command &atanOp = program.Add(46, 0, 1);
    atanOp.args[0].real = 10006.0f; atanOp.args[1].real = 0.0f;
    program.Add(2);
    Vm vm; Start(vm, program);
    vm.reals[0] = vm.reals[1] = vm.reals[2] = -1.0f;
    assert(Execute(vm) == 1 && vm.reals[0] == -1.5f);
    assert(vm.reals[1] == 0.0f && vm.reals[2] == 0.0f);
}
void ComparisonContinuations()
{
    // Independently specify the outcome table by relation (less/equal/greater)
    // for the six integer and six floating-point conditional instructions.
    const bool outcomes[6][3] = {
        {false, true, false}, {true, false, true},
        {true, false, false}, {true, true, false},
        {false, false, true}, {false, true, true}
    };
    for (int opcode = 28; opcode <= 39; ++opcode)
    {
        for (int mask = 0; mask < 4; ++mask)
        {
            for (int relation = 0; relation < 3; ++relation)
            {
                Program program;
                Command &branch = program.Add(opcode, 0, static_cast<unsigned short>(mask));
                branch.args[2].integer = program.Offset(3);
                branch.args[3].integer = 7;
                // The fallthrough retains the live clock. The taken path
                // jumps to a marker at frame seven, bypassing the first write.
                Command &fallthrough = program.Add(6, 0, 1);
                fallthrough.args[0].integer = 10002;
                fallthrough.args[1].integer = 11;
                program.Add(2);
                Command &taken = program.Add(6, 7, 1);
                taken.args[0].integer = 10002;
                taken.args[1].integer = 22;
                program.Add(2, 7);
                Vm vm;
                Start(vm, program);
                int left = relation == 0 ? INT_MIN : relation == 1 ? INT_MAX : INT_MAX;
                int right = relation == 0 ? INT_MAX : relation == 1 ? INT_MAX : INT_MIN;
                if (opcode & 1)
                {
                    float x = relation == 0 ? -3.5f : 2.25f;
                    float y = relation == 2 ? -3.5f : 2.25f;
                    vm.reals[0] = x;
                    vm.reals[1] = y;
                    branch.args[0].real = mask & 1 ? 10004.0f : x;
                    branch.args[1].real = mask & 2 ? 10005.0f : y;
                }
                else
                {
                    vm.integers[0] = left;
                    vm.integers[1] = right;
                    branch.args[0].integer = mask & 1 ? 10000 : left;
                    branch.args[1].integer = mask & 2 ? 10001 : right;
                }
                const bool jumps = outcomes[(opcode - 28) / 2][relation];
                assert(Execute(vm) == 1 && !vm.instruction);
                assert(vm.integers[2] == (jumps ? 22 : 11));
                assert(vm.time.current == (jumps ? 7 : 0));
                assert(vm.time.fraction == (jumps ? 7.0f : 0.0f));
            }
        }
    }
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
        branch.args[0].real = 1.0f; branch.args[1].real = nan.real;
        Start(vm, program);
        assert(Execute(vm) == 1 && vm.integers[0] == (opcode == 31 ? 2 : 1));

        // Either resolver can hold an integer wide until its comparison lane stores it.
        const bool acceptsEqual = opcode == 29 || opcode == 35 || opcode == 39;
        for (unsigned short mask = 1; mask <= 3; ++mask)
        {
            branch.header.references = mask;
            branch.args[0].real = mask & 1 ? 10000.0f : 16777216.0f;
            branch.args[1].real = mask & 2 ? 10001.0f : 16777216.0f;
            Start(vm, program);
            vm.integers[0] = 16777217;
            vm.integers[1] = mask == 3 ? 16777216 : 16777217;
            assert(Execute(vm) == 1 && vm.integers[0] == (acceptsEqual ? 2 : 1));
        }
    }
}
void RandomComparisonOperands()
{
    const RandomStateView savedPrimary = g_PrimaryRandomState;
    const RandomStateView savedText = g_TextRandomState;
    const RandomStateView primarySeed = {0x1234, 0, 7};
    const RandomStateView textSeed = {0x5678, 0, 13};
    const bool outcomes[6][3] = {
        {false, true, false}, {true, false, true},
        {true, false, false}, {true, true, false},
        {false, false, true}, {false, true, true}
    };
    for (int opcode = 29; opcode <= 39; opcode += 2)
        for (int primary = 0; primary <= 1; ++primary)
            for (int mask = 0; mask < 4; ++mask)
            {
                Program program;
                Command &branch = program.Add(opcode, 0, static_cast<unsigned short>(mask));
                branch.args[0].real = branch.args[1].real = 10022.0f;
                branch.args[2].integer = program.Offset(3);
                branch.args[3].integer = 0;
                Command &fallthrough = program.Add(6, 0, 1);
                fallthrough.args[0].integer = 10000; fallthrough.args[1].integer = 11;
                program.Add(2);
                Command &taken = program.Add(6, 0, 1);
                taken.args[0].integer = 10000; taken.args[1].integer = 22;
                program.Add(2);
                Vm vm; Start(vm, program);
                vm.flags2 = static_cast<unsigned int>(primary);
                g_PrimaryRandomState = primarySeed;
                g_TextRandomState = textSeed;
                RandomStateView expectedPrimary = primarySeed;
                RandomStateView expectedText = textSeed;
                RandomStateView *expected = primary ? &expectedPrimary : &expectedText;
                // Apply the two requested draws in source-operand order, then round.
                const volatile float left = mask & 1 ? static_cast<float>(RandomNext32(expected)) : 10022.0f;
                const volatile float right = mask & 2 ? static_cast<float>(RandomNext32(expected)) : 10022.0f;
                if (mask == 3) assert(left != right);
                const int relation = left < right ? 0 : left == right ? 1 : 2;
                const bool jumps = outcomes[(opcode - 29) / 2][relation];
                assert(Execute(vm) == 1 && vm.integers[0] == (jumps ? 22 : 11));
                assert(!memcmp(&g_PrimaryRandomState, &expectedPrimary, sizeof(expectedPrimary)));
                assert(!memcmp(&g_TextRandomState, &expectedText, sizeof(expectedText)));
            }
    g_PrimaryRandomState = savedPrimary;
    g_TextRandomState = savedText;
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

    // Marker numbers are signed shorts promoted for the 32-bit operand test.
    marker.args[0].integer = -3;
    Start(vm, program); vm.event = -3;
    assert(Execute(vm) == 0 && vm.integers[0] == 55 && !vm.event);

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

    // An exact match bypasses even an earlier fallback, with a signed timer frame.
    last.args[0].integer = 123;
    last.header.time = selected.header.time = fallback.commands[6].header.time = -4;
    Start(vm, fallback); vm.event = 123; vm.flags = 0x2000;
    vm.time.flags = 0x80; vm.time.scale = NULL;
    assert(Execute(vm) == 1 && vm.integers[0] == 2 && !vm.event);
    assert((vm.flags & 0x2001) == 1 && vm.savedTime.flags == 0x80 && !vm.savedTime.scale);
    assert(vm.time.current == -4 && vm.time.previous == -5 && vm.time.fraction == -4.0f);
    assert(vm.time.flags == 0x81 && vm.time.scale == &g_AnimationTimeScale);

    Program missing;
    missing.Add(63); missing.Add(-1);
    Start(vm, missing); vm.event = 99; vm.flags = 0x2000; vm.uvVelocity.x = 2.25f;
    vm.savedTime.current = 29; vm.savedInstruction = &fallback.commands[1].header;
    assert(Execute(vm) == 0 && !vm.event && vm.time.current == 0 && vm.uvOffset.x == 1.25f);
    assert(!(vm.flags & 0x2001) && vm.savedTime.current == 29);
    assert(vm.savedInstruction == &fallback.commands[1].header);

    // A marker whose low word matches must not stand in for a signed event.
    const short events[] = {-32768, -1, 32767};
    for (unsigned int i = 0; i < sizeof(events) / sizeof(events[0]); ++i)
    {
        Program extremes;
        extremes.Add(69);
        Command &wrong = extremes.Add(64);
        wrong.args[0].integer = static_cast<int>(events[i]) + 65536;
        Command &wrongValue = extremes.Add(6, 0, 1);
        wrongValue.args[0].integer = 10000; wrongValue.args[1].integer = 13;
        extremes.Add(2);
        Command &exact = extremes.Add(64);
        exact.args[0].integer = events[i];
        Command &exactValue = extremes.Add(6, 0, 1);
        exactValue.args[0].integer = 10000; exactValue.args[1].integer = 27;
        extremes.Add(2);
        extremes.Add(-1);
        Start(vm, extremes);
        vm.flags = 0x2000;
        vm.event = events[i];
        assert(Execute(vm) == 1 && vm.integers[0] == 27 && !vm.event);
        assert((vm.flags & 0x2001) == 1 && vm.savedInstruction == &extremes.commands[0].header);
    }
}
void EventActiveBitWrite()
{
    Program program;
    Command &write = program.Add(72, 0, 1);
    program.Add(2);
    // Opcode 72 takes the raw low operand bit even with a reference mask.
    const unsigned int operands[] = {0, 1, 10000, 10001, 0xfffffffeu, 0xffffffffu};
    const unsigned int preserved = 0xb35babf2u;
    for (int initial = 0; initial < 2; ++initial)
        for (unsigned int i = 0; i < sizeof(operands) / sizeof(operands[0]); ++i)
        {
            Vm vm; Start(vm, program);
            vm.flags = preserved | initial;
            vm.integers[0] = 1;
            vm.integers[1] = 0;
            write.args[0].bits = operands[i];
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(vm.flags == (preserved | (operands[i] & 1u)));
        }
}
void PrimaryFlagLaneWrites()
{
    const int opcodes[] = {66, 74};
    const unsigned int shifts[] = {5, 14};
    const unsigned int lanes[] = {7, 1};
    const unsigned int operands[] = {0, 1, 2, 7, 8, 10001, 0xfffffffeu, 0xffffffffu};
    const unsigned int baseline = 0xb35babf2u;
    for (unsigned int lane = 0; lane < sizeof(lanes) / sizeof(lanes[0]); ++lane)
    {
        for (unsigned int refs = 0; refs < 2; ++refs)
        {
            Program program;
            Command &write = program.Add(opcodes[lane], 0, static_cast<unsigned short>(refs));
            program.Add(2);
            const unsigned int mask = lanes[lane] << shifts[lane];
            const unsigned int preserved = baseline & ~mask;
            for (unsigned int old = 0; old <= lanes[lane]; ++old)
            {
                for (unsigned int i = 0; i < sizeof(operands) / sizeof(operands[0]); ++i)
                {
                    Vm vm; Start(vm, program);
                    vm.flags = preserved | (old << shifts[lane]);
                    vm.integers[1] = 0;
                    write.args[0].bits = operands[i];
                    assert(Execute(vm) == 1 && !vm.instruction);
                    assert(vm.flags == (preserved | ((operands[i] & lanes[lane]) << shifts[lane])));
                }
            }
        }
    }
}
void OffsetSnapshotAndSecondaryFlagWrites()
{
    Program program;
    program.Add(83);
    Command &randomFlag = program.Add(87);
    Command &uvFlag = program.Add(99, 0, 1);
    uvFlag.args[0].integer = 10000;
    program.Add(2);

    // Copy payloads, including a signaling NaN, without an x87 round trip.
    const unsigned int words[] = {0x80000000u, 0x7fa12345u, 0xff800000u};
    const unsigned int zeros[] = {0, 0, 0};
    const unsigned int unrelatedFlags = 0xa5a5a5aeu;
    for (int bit = 0; bit <= 1; ++bit)
    {
        Vm vm; Start(vm, program);
        memcpy(&vm.offset, words, sizeof(words));
        vm.flags2 = unrelatedFlags | (bit ? 0x10u : 1u);
        randomFlag.args[0].bytes[0] = static_cast<unsigned char>(0xa0 | bit);
        vm.integers[0] = bit ? 2 : -1;
        assert(Execute(vm) == 1);
        assert(memcmp(&vm.position, words, sizeof(words)) == 0);
        assert(memcmp(&vm.offset, zeros, sizeof(zeros)) == 0);
        assert(vm.flags2 == (unrelatedFlags | (bit ? 1u : 0x10u)));
    }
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

    choose.args[0].integer = 4;
    Start(vm, random); vm.file = &firstFile; vm.spriteSelector = SelectSprite;
    int previousCalls = selectorCalls;
    vm.time.current = 9;
    secondary = g_TextRandomState.calls;
    assert(Execute(vm) == 1 && !vm.instruction && selectorCalls == previousCalls + 1);
    assert(vm.file == &secondFile && vm.spriteId == 8 && vm.spriteChangeTime == 9);
    assert(g_PrimaryRandomState.calls == primary && g_TextRandomState.calls == secondary + 2);
    // Exercise the literal/reference decisions independently in both
    // native random-sprite paths. The count of one makes the selected
    // sprite deterministic without bypassing the actual RNG call.
    for (int selector = 0; selector < 2; ++selector)
    {
        for (int mask = 0; mask < 4; ++mask)
        {
            choose.header.references = static_cast<unsigned short>(mask);
            const int first = selector ? 4 : 8;
            choose.args[0].integer = mask & 1 ? 10000 : first;
            choose.args[1].integer = mask & 2 ? 10001 : 1;
            Start(vm, random);
            vm.file = &firstFile;
            vm.spriteSelector = selector ? SelectSprite : NULL;
            vm.integers[0] = first;
            vm.integers[1] = 1;
            vm.time.current = 11;
            previousCalls = selectorCalls;
            secondary = g_TextRandomState.calls;
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(vm.spriteId == 8 && vm.spriteChangeTime == 11);
            assert(vm.file == (selector ? &secondFile : &firstFile));
            assert(selectorCalls == previousCalls + selector);
            assert(g_PrimaryRandomState.calls == primary &&
                g_TextRandomState.calls == secondary + 2);
            assert(vm.integers[0] == first && vm.integers[1] == 1);
        }
    }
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
void InheritedChildOffsets()
{
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(g_RenderBatch);
    Program child;
    child.Add(2);
    unsigned char *scripts[1] = {reinterpret_cast<unsigned char *>(child.commands)};
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file));
    file.scripts = scripts;
    Program program;
    Command &create = program.Add(97, 0, 6);
    create.args[0].integer = 0;
    create.args[1].real = 10004.0f;
    create.args[2].real = 10005.0f;
    program.Add(2);
    Vm parent; Start(parent, program); parent.file = &file; parent.layer = 9;
    parent.position.z = 11.0f;
    parent.reals[0] = 12.0f; parent.reals[1] = 14.0f;
    assert(Execute(parent) == 1 && !parent.instruction);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    assert(registry->first && registry->executedScripts == 1);
    Vm *created = reinterpret_cast<Vm *>(registry->first->vm);
    assert(!created->parent && created->layer == 9);
    assert(created->extraOffset.x == 12.0f && created->extraOffset.y == 14.0f && created->extraOffset.z == 11.0f);
    free(g_RenderBatch); g_RenderBatch = NULL;
}
void RoundedChildOffsets()
{
    for (int opcode = 96; opcode <= 97; ++opcode)
    {
        for (int mask = 0; mask < 4; ++mask)
        {
            g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
            assert(g_RenderBatch);
            Program child;
            child.Add(2);
            unsigned char *scripts[1] = {reinterpret_cast<unsigned char *>(child.commands)};
            SceneAnimationFileView file;
            memset(&file, 0, sizeof(file));
            file.scripts = scripts;
            Program program;
            Command &create = program.Add(opcode, 0, mask << 1);
            create.args[0].integer = 0;
            create.args[1].real = (mask & 1) ? 10000.0f : -0.0f;
            create.args[2].real = 10001.0f; // A clear reference bit preserves the literal.
            Command &marker = program.Add(6, 0, 1);
            marker.args[0].integer = 10002;
            marker.args[1].integer = 1234;
            program.Add(2);
            Vm parent;
            Start(parent, program);
            parent.file = &file;
            parent.layer = 9;
            parent.position.z = 11.0f;
            parent.integers[0] = 16777217;
            parent.integers[1] = -16777217;
            assert(Execute(parent) == 1 && !parent.instruction);
            SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
            assert(registry->first && registry->executedScripts == 1);
            Vm *created = reinterpret_cast<Vm *>(registry->first->vm);
            assert(created->parent == (opcode == 96 ? &parent : NULL));
            assert(created->layer == 9);
            assert(created->extraOffset.x == ((mask & 1) ? 16777216.0f : 0.0f));
            assert(created->extraOffset.y == ((mask & 2) ? -16777216.0f : 10001.0f));
            unsigned int xBits;
            memcpy(&xBits, &created->extraOffset.x, sizeof(xBits));
            if (!(mask & 1)) assert(xBits == 0x80000000u);
            assert(parent.integers[0] == 16777217 && parent.integers[1] == -16777217);
            assert(parent.integers[2] == 1234);
            free(g_RenderBatch); g_RenderBatch = NULL;
        }
    }
}
void PreservingScriptBindingAndLaserSelector()
{
    struct Owner
    {
        unsigned char unknown000[0x450];
        short descriptor, variant;
    } owner;
    memset(&owner, 0, sizeof(owner)); owner.descriptor = 1; owner.variant = 16;
    memset(g_LaserAnimationDescriptors, 0, sizeof(g_LaserAnimationDescriptors));
    g_LaserAnimationDescriptors[0].sprites[0][0] = -1;
    g_LaserAnimationDescriptors[1].sprites[16][2] = 8;
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000; write.args[1].integer = 98;
    Command &bind = program.Add(3); bind.args[0].integer = 2;
    program.Add(2);
    unsigned char *scripts[2] = {reinterpret_cast<unsigned char *>(program.commands), NULL};
    SceneAnimationFileView file; memset(&file, 0, sizeof(file));
    file.data = &data; file.scripts = scripts; file.sprites = sprites; file.index = 0x12345;
    memset(sprites, 0, sizeof(sprites));
    sprites[8].width = 37; sprites[8].height = 29;
    sprites[8].textureWidth = sprites[8].textureHeight = 128;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (int initialized = 0; initialized < 2; ++initialized)
    {
        Vm vm; Start(vm, program); vm.id = 0x123456; vm.layer = 9;
        vm.position.x = 11; vm.position.y = 13; vm.offset.x = 17; vm.extraOffset.y = 19;
        vm.scale.x = 2; vm.scale.y = 3; vm.extraIntegers[0] = 0x7654321;
        vm.flags = 0x80800c01; vm.flags2 = 0x12345678;
        vm.spriteSelector = SelectLaserLineSprite;
        vm.unknown4b0 = reinterpret_cast<unsigned int>(&owner);
        float customScale = 0.5f;
        vm.time.flags = initialized ? 0x81 : 0x80; vm.time.scale = &customScale;
        vm.time.current = 19; vm.time.previous = 18; vm.time.fraction = 19.25f;
        BindSceneAnimationScriptPreservingVm(&file, reinterpret_cast<SceneAnimationVmView *>(&vm), 0);
        assert(vm.id == 0x123456 && vm.layer == 9 && vm.scale.x == 2 && vm.scale.y == 3);
        assert(vm.position.x == 11 && vm.position.y == 13 && vm.offset.x == 17 && vm.extraOffset.y == 19);
        assert(vm.flags == 0x80800001 && vm.flags2 == 0x12345678);
        assert(vm.scriptId == 0 && vm.fileId == 0x2345 && vm.file == &file && !vm.instruction);
        assert(vm.integers[0] == 98 && vm.extraIntegers[0] == 0x7654321);
        assert(vm.spriteSelector == SelectLaserLineSprite && vm.unknown4b0 == reinterpret_cast<unsigned int>(&owner));
        assert(vm.spriteId == 8 && vm.width == 37 && vm.height == 29);
        assert(vm.time.flags == 0x81 && vm.time.previous == -1 && vm.time.current == 0 && vm.time.fraction == 0);
        assert(vm.time.scale == (initialized ? &customScale : &g_AnimationTimeScale));
        owner.descriptor = 0; owner.variant = -32768;
        assert(SelectLaserLineSprite(&vm, -7) == -7);
        assert(SelectLaserLineSprite(&vm, 2) == 2);
        owner.descriptor = 1; owner.variant = 16;
        owner.descriptor = -32768; owner.variant = -472;
        vm.spriteSelector = SelectLaserCurveSprite;
        assert(SelectLaserCurveSprite(&vm, -32768) == 8);
        assert(SelectLaserCurveSprite(&vm, 32767) == 8);
        BindSceneAnimationScriptPreservingVm(&file, reinterpret_cast<SceneAnimationVmView *>(&vm), 0);
        assert(vm.spriteSelector == SelectLaserCurveSprite && vm.spriteId == 8);
        assert(vm.width == 37 && vm.height == 29);
        owner.variant = -32768;
        assert(SelectLaserCurveSprite(&vm, 0) == -32288);
        owner.variant = 32767;
        assert(SelectLaserCurveSprite(&vm, 0) == 33247);
        owner.descriptor = 1; owner.variant = 16;
    }
    assert(registry->executedScripts == 4);
    for (int busy = 0; busy < 2; ++busy)
    {
        Vm vm; memset(&vm, 0xa5, sizeof(vm)); file.busy = busy;
        BindSceneAnimationScriptPreservingVm(&file, reinterpret_cast<SceneAnimationVmView *>(&vm), busy ? 0 : 1);
        const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&vm);
        for (unsigned int i = 0; i < sizeof(vm); ++i) assert(bytes[i] == 0);
        assert(registry->executedScripts == 4);
    }
    free(g_RenderBatch); g_RenderBatch = NULL;
}
void PositionedScriptBinding()
{
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000;
    write.args[1].integer = 137;
    program.Add(2);
    unsigned char *scripts[2] = {0, reinterpret_cast<unsigned char *>(program.commands)};
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file));
    file.scripts = scripts;
    file.index = 0x12345;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
    SceneVmRegistryView &registry = *reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneAnimationVmView vm;
    vm.layer = 12;
    vm.offset.x = 17.0f;
    const CameraVector position = {-0.0f, 21.0f, -5.0f};
    file.BindScriptAtPosition(&vm, 1, &position);
    const Vm &body = reinterpret_cast<const Vm &>(vm);
    assert(!memcmp(&vm.position, &position, sizeof(position)));
    assert(vm.layer == 12 && vm.offset.x == 17.0f && vm.file == &file && vm.fileId == 0x2345);
    assert(vm.scriptId == 1 && vm.scriptStart == scripts[1] && !vm.instruction);
    assert(body.integers[0] == 137 && registry.executedScripts == 1);
    // Reset precedes the input copy, even when the input is the VM's own position.
    file.BindScriptAtPosition(&vm, 1, &vm.position);
    assert(vm.position.x == 0 && vm.position.y == 0 && vm.position.z == 0);
    assert(body.integers[0] == 137 && registry.executedScripts == 2);
    for (int busy = 0; busy < 2; ++busy)
    {
        memset(&vm, 0xa5, sizeof(vm));
        file.busy = busy;
        file.BindScriptAtPosition(&vm, busy, 0);
        const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&vm);
        for (unsigned int i = 0; i < sizeof(vm); ++i) assert(bytes[i] == 0);
        assert(registry.executedScripts == 2);
    }
    free(g_RenderBatch); g_RenderBatch = NULL;
}
void LaserLineInitializationExamples()
{
    struct Owner
    {
        unsigned char unknown000[0x488];
        SceneAnimationFileView *file;
    } owner;
    struct LineStorage
    {
        unsigned char prefix[0x63c];
        SceneAnimationVmView first, second;
    } storage;
    typedef char LineFixtureLayout[(sizeof(LineStorage) == sizeof(LaserLineInf) &&
        offsetof(LineStorage, first) == 0x63c && offsetof(LineStorage, second) == 0xaf0 &&
        offsetof(Owner, file) == 0x488) ? 1 : -1];
    // A passive owner view with real VMs; call the qualified initializer, not a
    // synthetic virtual replacement or a diagnostic-address-linked image.
    LaserLineInf &line = reinterpret_cast<LaserLineInf &>(storage);
    Program scriptsForVm[2];
    unsigned char *scripts[0x35] = {0};
    for (int i = 0; i < 2; ++i)
    {
        Program &program = scriptsForVm[i];
        program.Add(63);
        program.Add(64).args[0].integer = 2;
        Command &write = program.Add(6, 0, 1);
        write.args[0].integer = 10000; write.args[1].integer = 119 + i;
        program.Add(2);
        program.Add(-1);
        scripts[i == 0 ? 4 : 0x34] = reinterpret_cast<unsigned char *>(program.commands);
    }
    SceneAnimationFileView file;
    memset(&file, 0, sizeof(file));
    file.scripts = scripts; file.index = 11;
    owner.file = &file;
    g_SessionOwner44f4 = &owner;
    g_LaserAnimationDescriptors[1].script = 4;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
    SceneVmRegistryView &registry = *reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    memset(g_SoundManagerQueue.effects.ids, -1, sizeof(g_SoundManagerQueue.effects.ids));
    const SoundEffectRuntimeView *effects =
        reinterpret_cast<const SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
    g_SoundEffectEnqueueDescriptors[3].enqueueValue = 17;
    for (int trial = 0; trial < 3; ++trial)
    {
        memset(storage.prefix, 0, sizeof(storage.prefix));
        line.firstTime.current = 71;
        unsigned char *base = storage.prefix;
        const float velocityZ = 18.0f;
        memcpy(base + 0x64, &velocityZ, sizeof(velocityZ));
        LaserLineInitialDataView settings = {};
        settings.position.x = 10; settings.position.y = -4; settings.position.z = 8;
        settings.length = trial == 0 ? 20.0f : -2.0f;
        if (trial == 2)
        {
            const unsigned int nanBits = 0x7fc00001;
            memcpy(&settings.length, &nanBits, sizeof(nanBits));
        }
        settings.value01c = 3.0f; settings.speed = 5.0f;
        settings.descriptor = 1; settings.variant = -1;
        settings.offsetDistance = trial == 0 ? -0.0f : 4.0f;
        settings.sound = trial == 0 ? -1 : 3;
        settings.followupSound = 9;
        memset(settings.unknown030, 0x5a, sizeof(settings.unknown030));
        assert(line.LaserLineInf::Slot04(&settings) == 0);
        assert(memcmp(line.extension.bytes, &settings, sizeof(settings)) == 0);
        assert(line.transitionState == 2 && line.unknown010 == 0 && line.unknown450 == 0xffff0001u);
        const Vm &first = reinterpret_cast<const Vm &>(line.firstVm);
        const Vm &second = reinterpret_cast<const Vm &>(line.secondVm);
        assert(first.spriteSelector == SelectLaserLineSprite && first.unknown4b0 == reinterpret_cast<unsigned int>(&line));
        assert(first.scriptId == 4 && second.scriptId == 0x34 && first.fileId == 11 && second.fileId == 11);
        assert(first.integers[0] == 119 && second.integers[0] == 120);
        assert(first.event == 0 && second.event == 0 && !first.instruction && !second.instruction);
        assert((first.flags & 0x0f3800e0u) == 0x00000020u && (first.flags & 0xc00000u) == 0xc00000u);
        assert((second.flags & 0x0f8000e0u) == 0x800020u);
        assert(line.secondVm.unknown498[4] == 0 && line.secondVm.unknown498[5] == 0);
        assert(registry.executedScripts == (trial + 1) * 2);
        assert(line.firstTime.current == 71 && line.protectionTime.previous == 29 &&
            line.protectionTime.current == 30 && line.protectionTime.fraction == 30.0f);
        assert(line.secondTime.previous == -1 && line.thirdTime.previous == -1);
        assert(line.position.x == (trial == 0 ? 10.0f : 14.0f) && line.position.y == -4.0f && line.position.z == 8.0f);
        const float *motion = reinterpret_cast<const float *>(base + 0x5c);
        assert(motion[0] == 5.0f && motion[1] == 0.0f && motion[2] == velocityZ);
        assert(line.angle == 0.0f && (trial < 2 ? line.length == settings.length : _isnan(line.length)));
        assert(motion[5] == 3.0f && motion[6] == 5.0f && motion[7] == (trial == 0 ? 0.01f : 0.0f));
        assert(g_SoundManagerQueue.effects.counts[0] == trial);
        if (trial > 0)
            assert(g_SoundManagerQueue.effects.ids[0] == 3 && g_SoundManagerQueue.effects.pans[0][trial - 1] == 0 && effects[3].unknown004 == 17);
    }
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    g_SessionOwner44f4 = NULL;
    free(g_RenderBatch); g_RenderBatch = NULL;
}
void DefaultTweenControlCopies()
{
    const CameraVector oldDefaults = g_AnimationExternalVector;
    const unsigned int defaults[] = {0x80000000u, 0x7fc23456u, 0x40400000u};
    memcpy(&g_AnimationExternalVector, defaults, sizeof(defaults));
    for (int opcode = 56; opcode <= 59; opcode += 3)
    {
        Program program;
        Command &tween = program.Add(opcode, 0, 0x1c);
        tween.args[0].integer = 19;
        tween.args[1].integer = 3;
        tween.args[2].real = 10000.0f;
        tween.args[3].real = 10001.0f;
        tween.args[4].real = 10002.0f;
        program.Add(2);
        for (int extra = 0; extra <= 1; ++extra)
        {
            Vm vm; Start(vm, program);
            vm.integers[0] = 16777217;
            vm.integers[1] = -16777217;
            vm.integers[2] = 31;
            vm.position.x = 20.0f;
            vm.extraOffset.x = 21.0f;
            vm.rotation.x = 22.0f;
            if (extra) vm.flags |= 0x200;
            assert(Execute(vm) == 1);
            const StageVectorTween &selected = opcode == 56 ? vm.positionTween : vm.rotationTween;
            assert(selected.duration == 19 && selected.mode == 3);
            assert(selected.initial.x == (opcode == 59 ? 22.0f : extra ? 21.0f : 20.0f));
            assert(selected.target.x == 16777216.0f && selected.target.y == -16777216.0f && selected.target.z == 31.0f);
            assert(!memcmp(&selected.control1, defaults, sizeof(defaults)));
            assert(!memcmp(&selected.control2, defaults, sizeof(defaults)));
        }
    }
    g_AnimationExternalVector = oldDefaults;
}
void ColorTweenOperandCaptures()
{
    const RandomStateView saved = g_TextRandomState;
    const RandomStateView seed = {0x1234, 0, 0};
    for (int secondary = 0; secondary <= 1; ++secondary)
    {
        for (unsigned int mask = 0; mask < 16; ++mask)
        {
            Program program;
            Command &command = program.Add(secondary ? 78 : 57, 0,
                static_cast<unsigned short>((mask & 1) | ((mask & 14) << 1) | 2));
            command.args[0].integer = (mask & 1) ? 10003 : 19;
            command.args[1].bytes[0] = 0x83;
            command.args[2].integer = (mask & 2) ? 10000 : 10022;
            command.args[3].integer = (mask & 4) ? 10001 : -3;
            command.args[4].integer = (mask & 8) ? 10002 : 0x1234;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.integers[0] = -1; vm.integers[1] = 0x3456;
            vm.integers[2] = INT_MIN + 0x78; vm.integers[3] = 23;
            vm.color.value = 0x11223344; vm.secondaryColor.value = 0x55667788;
            g_TextRandomState = seed;
            assert(Execute(vm) == 1);
            const AnimationIntVectorTween &tween = secondary ? vm.secondaryColorTween : vm.colorTween;
            const AnimationIntVectorTween &other = secondary ? vm.colorTween : vm.secondaryColorTween;
            assert(tween.duration == ((mask & 1) ? 23 : 19) && tween.mode == 0x83);
            assert(tween.initial.x == (secondary ? 0x88 : 0x44));
            assert(tween.initial.y == (secondary ? 0x77 : 0x33));
            assert(tween.initial.z == (secondary ? 0x66 : 0x22));
            assert(tween.target.x == ((mask & 8) ? 0x78 : 0x34));
            assert(tween.target.y == ((mask & 4) ? 0x56 : 0xfd));
            assert(tween.target.z == ((mask & 2) ? 0xff : (10022 & 255)));
            assert(!other.duration && !memcmp(&g_TextRandomState, &seed, sizeof(seed)));
        }
        Program program;
        Command &command = program.Add(secondary ? 78 : 57, 0, 0x1c);
        command.args[0].integer = 19;
        command.args[2].integer = command.args[3].integer = command.args[4].integer = 10022;
        program.Add(2);
        Vm vm; Start(vm, program);
        g_TextRandomState = seed;
        RandomStateView expected = seed;
        unsigned int blue = RandomNext32(&expected) & 255u;
        unsigned int green = RandomNext32(&expected) & 255u;
        unsigned int red = RandomNext32(&expected) & 255u;
        assert(Execute(vm) == 1);
        const AnimationIntVectorTween &tween = secondary ? vm.secondaryColorTween : vm.colorTween;
        assert(tween.target.x == blue && tween.target.y == green && tween.target.z == red);
        assert(!memcmp(&g_TextRandomState, &expected, sizeof(expected)));
    }
    g_TextRandomState = saved;
}
void RotationTweenTargetCapture()
{
    const RandomStateView saved = g_TextRandomState;
    const RandomStateView seed = {0x1234, 0, 0};
    Program program;
    Command &command = program.Add(59, 0, 0x1d);
    command.args[0].integer = 10003;
    command.args[1].integer = 3;
    command.args[2].real = command.args[3].real = command.args[4].real = 10011.0f;
    program.Add(2);
    Vm vm; Start(vm, program);
    vm.integers[3] = 23;
    vm.rotation.x = 1.0f; vm.rotation.y = 2.0f; vm.rotation.z = 3.0f;
    g_TextRandomState = seed;
    RandomStateView expected = seed;
    float z = AnimationRandomUnit(&expected);
    float y = AnimationRandomUnit(&expected);
    float x = AnimationRandomUnit(&expected);
    assert(Execute(vm) == 1);
    assert(vm.rotationTween.duration == 23 && vm.rotationTween.mode == 3);
    assert(vm.rotationTween.initial.x == 1.0f && vm.rotationTween.initial.y == 2.0f && vm.rotationTween.initial.z == 3.0f);
    assert(vm.rotationTween.target.x == x && vm.rotationTween.target.y == y && vm.rotationTween.target.z == z);
    assert(vm.flags & 4);
    assert(!memcmp(&g_TextRandomState, &expected, sizeof(expected)));
    g_TextRandomState = saved;
}
void ScaleTweenOperandOrder()
{
    const RandomStateView saved = g_TextRandomState;
    const RandomStateView seed = {0x1234, 0, 0};
    for (int secondary = 0; secondary <= 1; ++secondary)
    {
        Program program;
        Command &command = program.Add(secondary ? 107 : 60, 0, 0x0d);
        command.args[0].integer = 10002;
        command.args[1].bytes[0] = 0x83;
        command.args[2].real = 10011.0f;
        command.args[3].real = 10011.0f;
        program.Add(2);
        Vm vm; Start(vm, program);
        vm.integers[2] = 23;
        vm.scale = AnimationFloatPair(2.0f, 3.0f);
        vm.secondaryScale = AnimationFloatPair(4.0f, 5.0f);
        g_TextRandomState = seed;
        RandomStateView expected = seed;
        const float y = AnimationRandomUnit(&expected);
        const float x = AnimationRandomUnit(&expected);
        assert(x != y && Execute(vm) == 1);
        const AnimationFloatPairTween &tween = secondary ? vm.secondaryScaleTween : vm.scaleTween;
        const AnimationFloatPairTween &other = secondary ? vm.scaleTween : vm.secondaryScaleTween;
        assert(tween.initial.x == (secondary ? 4.0f : 2.0f));
        assert(tween.initial.y == (secondary ? 5.0f : 3.0f));
        assert(tween.target.x == x && tween.target.y == y);
        assert(tween.duration == 23 && tween.mode == 0x83 && !other.duration);
        assert(tween.time.previous == -1 && tween.time.current == 0 && tween.time.fraction == 0.0f);
        assert((vm.flags & 0x18) == (secondary ? 0x10 : 8));
        assert(!memcmp(&g_TextRandomState, &expected, sizeof(expected)));
    }
    g_TextRandomState = saved;
}
void UvTweenCapturesAndGeneratedContinuation()
{
    for (int opcode = 93; opcode <= 94; ++opcode)
    {
        for (int mask = 0; mask < 8; ++mask)
        {
            Program program;
            Command &setup = program.Add(opcode, 0, static_cast<unsigned short>(mask));
            setup.args[0].integer = mask & 1 ? 10001 : 23;
            // The mode is a raw word even when its reference bit is present.
            setup.args[1].integer = 10002;
            setup.args[2].real = mask & 4 ? 10000.0f : -0.0f;
            program.Add(2);
            Vm vm; Start(vm, program);
            vm.integers[0] = 16777217;
            vm.integers[1] = 23;
            vm.integers[2] = 3;
            vm.uvVelocity.x = 0.25f;
            vm.uvVelocity.y = -0.75f;
            AnimationFloatScalarTween &selected = opcode == 93 ? vm.uVelocityTween : vm.vVelocityTween;
            AnimationFloatScalarTween &other = opcode == 93 ? vm.vVelocityTween : vm.uVelocityTween;
            selected.control1 = 2; selected.control2 = 3;
            other.duration = 99; other.control1 = 12;
            assert(Execute(vm) == 1 && !vm.instruction);
            assert(selected.duration == 23 && selected.mode == 10002);
            assert(selected.initial == (opcode == 93 ? 0.25f : -0.75f));
            unsigned int target;
            memcpy(&target, &selected.target, sizeof(target));
            assert(target == (mask & 4 ? 0x4b800000u : 0x80000000u));
            assert(selected.control1 == 0 && selected.control2 == 0);
            assert(selected.time.current == 0 && selected.time.previous == -1 &&
                selected.time.fraction == 0 && selected.time.scale == &g_AnimationTimeScale);
            assert(other.duration == 99 && other.control1 == 12);
            assert(vm.integers[0] == 16777217 && vm.integers[1] == 23 && vm.integers[2] == 3);
        }
    }
    const RandomStateView saved = g_TextRandomState;
    const unsigned int generatedModeMask = 0x0f800000u;
    const unsigned int unrelatedFlags[] = {0x20000041u, 0xd077fbffu & ~0x40000u};
    for (unsigned int mode = 0; mode < 32; ++mode)
    {
        for (unsigned int pattern = 0; pattern < 2; ++pattern)
        {
            Program program;
            Command &setMode = program.Add(67, 0, static_cast<unsigned short>(pattern));
            // The mode is a raw five-bit field even with the reference bit set.
            setMode.args[0].bits = mode | (pattern ? 10016u : 0u);
            Command &mark = program.Add(6, 0, 1);
            mark.args[0].integer = 10000; mark.args[1].integer = 123;
            program.Add(2);
            Vm vm; Start(vm, program);
            const unsigned int flags = unrelatedFlags[pattern] & ~generatedModeMask;
            vm.flags = flags | ((31u - mode) << 23);
            vm.position.x = 12; vm.position.y = 13; vm.position.z = 14;
            vm.offset.x = 2; vm.offset.y = 3; vm.offset.z = 4;
            void *old = malloc(sizeof(GeneratedAnimationStorage));
            assert(old);
            vm.generated = old;
            const unsigned int before = g_TextRandomState.calls;
            const unsigned int expectedMode = setMode.args[0].bits & 31u;
            assert(Execute(vm) == 1 && !vm.instruction && vm.integers[0] == 123);
            assert(vm.flags == (flags | (expectedMode << 23)));
            GeneratedAnimationVmView &view = *reinterpret_cast<GeneratedAnimationVmView *>(&vm);
            if (expectedMode == 10)
            {
                assert(view.generated && view.updateCallback == &GeneratedAnimationVmView::UpdateGeneratedVertices &&
                    view.drawCallback == &GeneratedAnimationVmView::DrawGeneratedVertices);
                assert(view.generated->vertices[0].position.x == 14 && view.generated->vertices[0].position.y == 16 &&
                    view.generated->vertices[0].z == 18 && view.generated->vertices[0].rhw == 1);
                assert(g_TextRandomState.calls == before + 130);
            }
            else
            {
                assert(vm.generated == old && g_TextRandomState.calls == before);
            }
            free(vm.generated);
        }
    }
    g_TextRandomState = saved;
}
void RibbonParentAndCursorCaptures()
{
    Program program;
    program.Add(0, 100);
    for (int mode = 9; mode <= 13; mode += 4)
    {
        for (int relation = 0; relation < 3; ++relation)
        {
            Vm vm, parent, grandparent;
            Start(vm, program); Start(parent, program); Start(grandparent, program);
            vm.flags = (static_cast<unsigned int>(mode) << 23) | 0x10000u;
            vm.scale.x = 2.0f; vm.scale.y = 4.0f;
            vm.position.x = 16777216.0f; vm.extraOffset.x = 1.0f; vm.offset.x = -16777216.0f;
            vm.position.y = 20.0f; vm.extraOffset.y = 2.0f; vm.offset.y = 5.0f;
            vm.position.z = 30.0f; vm.extraOffset.z = 3.0f; vm.offset.z = 6.0f;
            parent.position.x = 100.0f; parent.extraOffset.x = -10.0f; parent.offset.x = 2.0f;
            parent.position.y = 200.0f; parent.extraOffset.y = 11.0f; parent.offset.y = -3.0f;
            parent.position.z = 300.0f; parent.extraOffset.z = -12.0f; parent.offset.z = 4.0f;
            parent.parent = &grandparent;
            grandparent.position.x = 1000.0f;
            vm.parent = relation == 0 ? 0 : relation == 1 ? &parent : &vm;
            vm.integers[0] = 4; vm.integers[1] = 3;
            vm.secondaryColor.value = 0x12345678;
            vm.uvCorners[0].x = 0.25f; vm.uvCorners[1].x = 0.5f;
            vm.uvOffset.x = 0.25f; vm.uvOffset.y = 0.125f;
            RenderVertex guarded[10], before;
            memset(guarded, 0xa5, sizeof(guarded));
            memcpy(&before, guarded, sizeof(before));
            RenderVertex *vertices = guarded + 1;
            vm.generated = vertices;
            const float x = relation == 1 ? 92.0f : 0.0f;
            const float y = relation == 0 ? 27.0f : relation == 1 ? 235.0f : 54.0f;
            const float z = relation == 0 ? 39.0f : relation == 1 ? 331.0f : 78.0f;
            assert(Execute(vm) == 0 && vm.generated == vertices);
            assert(vertices[0].x == x + 5.0f && vertices[1].x == x + 3.0f);
            assert(vertices[0].y == y && vertices[1].y == y);
            for (int i = 0; i < 8; ++i)
            {
                assert(vertices[i].z == z && vertices[i].rhw == 1.0f);
                assert(vertices[i].color == 0x12345678u);
                assert(vertices[i].u == ((i & 1) ? 0.75f : 0.5f));
                assert(vertices[i].v == static_cast<float>(i / 2) + 0.125f);
            }
            if (mode == 9)
            {
                assert(vertices[6].x == vertices[0].x && vertices[7].x == vertices[1].x);
                assert(vertices[6].y == vertices[0].y && vertices[7].y == vertices[1].y);
            }
            assert(memcmp(&guarded[0], &before, sizeof(before)) == 0);
            assert(memcmp(&guarded[9], &before, sizeof(before)) == 0);
            assert(parent.parent == &grandparent && grandparent.position.x == 1000.0f);
        }
    }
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
        // Filtered owner has the same eligibility and publication protocol,
        // but compares scriptBase before any per-actor effect or marking.
        master->first = nodes;
        const bool filtered[6] = {true, false, true, false, false, true};
        for (int i = 0; i < 6; ++i)
        {
            actors[i].state.flags = flags[i]; actors[i].state.scriptBase = i == 3 ? 24 : 23;
            if (i == 5)
                reinterpret_cast<SecondaryActorEndingSettings *>(actors[i].state.unknown1678)->script = -1;
        }
        assert(RequestSecondaryActorsByScriptCleanup(23) == 3);
        for (int i = 0; i < 6; ++i)
            assert(actors[i].state.flags == (flags[i] | (filtered[i] ? 0x1000000 : 0)));
        assert(file.unknown130 == 5 && registry->executedScripts == 5 && !registry->second);
        assert(registry->firstTail->vm->offset.x == 226 && !g_MainRuntime.criticalDepth[9]);
        assert(master->first == nodes && master->count == 6 && master->time.previous == 2);
        assert(RequestSecondaryActorsByScriptCleanup(-1) == 4 && file.unknown130 == 5);
        master->first = NULL;
        assert(RequestSecondaryActorsByScriptCleanup(23) == 5 && file.unknown130 == 5);
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    g_MainRuntime.flags = 0; free(actors); free(master); g_SecondaryMaster = NULL;
}

SessionDistortionFields *observedDistortion, *replacementDistortion;
int distortionEvents, distortionAction;
void __fastcall ObserveDistortionEnd(AnimationEventVmView *vm, int event)
{
    assert(event == 1 && vm->event == 17);
    assert(observedDistortion->flags & 1);
    assert(reinterpret_cast<StageSceneStorageView *>(g_StagePrimary)->scriptFlags & 1);
    assert(vm->id == observedDistortion->animationIds[distortionEvents]);
    ++distortionEvents;
    if (distortionAction && distortionEvents == 1)
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(replacementDistortion);
    if (distortionAction && distortionEvents == 3) observedDistortion->flags &= ~2u;
}
void SessionDistortionEndServices()
{
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    StageSceneStorageView *stage = static_cast<StageSceneStorageView *>(calloc(1, sizeof(*stage)));
    ReplaySessionView *replay = static_cast<ReplaySessionView *>(calloc(1, sizeof(*replay)));
    unsigned char *workspace = static_cast<unsigned char *>(calloc(1, 0x1b000));
    AsciiSceneView *ascii = static_cast<AsciiSceneView *>(calloc(1, sizeof(*ascii)));
    assert(host && stage && replay && workspace && ascii);
    g_SessionOwner43e4 = host; g_StagePrimary = reinterpret_cast<StageResourceView *>(stage);
    g_AsciiScene = ascii; g_SessionHostPrimarySelection = 1; g_SessionHostSecondarySelection = 1;
    Program program; program.Add(2);
    unsigned char *scripts[128];
    for (int i = 0; i < 128; ++i) scripts[i] = reinterpret_cast<unsigned char *>(program.commands);
    SceneAnimationFileView file; AnimationChunkHeaderView header;
    AnimationSpriteView sprites[264]; memset(&header, 0, sizeof(header)); memset(sprites, 0, sizeof(sprites));
    for (int i = 0; i < 264; ++i)
    { sprites[i].width = sprites[i].height = 16; sprites[i].textureWidth = sprites[i].textureHeight = 256; }
    SessionDistortionFields self, other;
    observedDistortion = &self; replacementDistortion = &other;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    for (int scenario = 0; scenario < 5; ++scenario)
    {
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        memset(host, 0, sizeof(*host)); memset(stage, 0, sizeof(*stage));
        memset(&self, 0, sizeof(self)); memset(&other, 0x5a, sizeof(other));
        memset(&file, 0, sizeof(file)); file.scripts = scripts; file.sprites = sprites; file.data = &header;
        host->attachedFile = &file; ascii->transitionFile = &file;
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        g_ReplaySession = replay; g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspace);
        *reinterpret_cast<int *>(replay->unknown010) = scenario == 2 ? 1 : 0;
        self.flags = scenario == 0 ? 0x22 : scenario == 3 ? 0x21 : 0x23;
        self.index = 2; self.rawScore = 1234560; self.limitedScore = 77; self.duration = 88;
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&self);
        reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->score = 5;
        memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
        for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
        distortionEvents = 0; distortionAction = scenario == 4;
        self.primaryId = CreateSceneAnimationVmId(&file, 1, 4, 0, 1).value;
        self.positionId = CreateSceneAnimationVmId(&file, 1, 4, 0, 1).value;
        for (int i = 0; i < 3; ++i)
        {
            self.animationIds[i] = CreateSceneAnimationVmId(&file, 1, 4, 0, 1).value;
            AnimationEventVmView *vm = reinterpret_cast<AnimationEventVmView *>(
                FindAnimationVmById(g_RenderBatch, AnimationVmId(self.animationIds[i])));
            vm->event = 17; vm->callback = ObserveDistortionEnd;
        }
        unsigned int primary = self.primaryId, position = self.positionId;
        SessionDistortionRecord *selected = reinterpret_cast<SessionDistortionRecord *>(workspace + 3 * 0x45f4 + 2 * 0x90 + 0x66c);
        SessionDistortionRecord *combined = reinterpret_cast<SessionDistortionRecord *>(workspace + 2 * 0x90 + 0x1aa24);
        memset(selected, 0, sizeof(*selected)); memset(combined, 0, sizeof(*combined));
        selected->clears = 99998; combined->clears = 99999;
        selected->attempts = combined->attempts = 123;
        bool success = scenario == 1 || scenario == 2;
        // Inactive/failure paths must not access either recording input.
        if (!success) { g_ReplaySession = NULL; g_ReplayRecordingWorkspace = NULL; }
        EndSessionDistortion();
        if (scenario == 0)
        {
            assert(!distortionEvents && !stage->scriptFlags && self.flags == 0x22);
            assert(self.primaryId == primary && self.positionId == position && registry->executedScripts == 5);
        }
        else
        {
            assert(distortionEvents == 3 && stage->scriptFlags == 1 && !self.primaryId && !self.positionId);
            assert(!(self.flags & 0x21) && self.rawScore == 1234560 && self.limitedScore == 77 && self.duration == 88);
            assert(reinterpret_cast<AnimationBindingVmView *>(FindAnimationVmById(g_RenderBatch,
                AnimationVmId(primary)))->flags & 0x10000000);
            assert(reinterpret_cast<AnimationBindingVmView *>(FindAnimationVmById(g_RenderBatch,
                AnimationVmId(position)))->flags & 0x10000000);
            for (int i = 0; i < 3; ++i)
                assert(reinterpret_cast<AnimationEventVmView *>(FindAnimationVmById(g_RenderBatch,
                    AnimationVmId(self.animationIds[i])))->event == 1);
            SceneAnimationVmView *transition = reinterpret_cast<SceneAnimationVmView *>(
                FindAnimationVmById(g_RenderBatch, AnimationVmId(host->transitionIds[0])));
            assert(transition && transition->scriptId == (success ? 0x2b : 0x2c));
            assert(registry->executedScripts == (success ? 17 : 7));
        }
        assert(reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->score == (success ? 123461 : 5));
        assert(selected->clears == (scenario == 1 ? 99999 : 99998) && combined->clears == 99999);
        assert(selected->attempts == 123 && combined->attempts == 123);
        assert(g_SoundManagerQueue.effects.ids[0] == (success ? 0x30 : -1));
        if (scenario == 4)
        {
            assert(g_StageDistortionGate == reinterpret_cast<StageDistortionGateView *>(&other));
            assert(other.flags == 0x5a5a5a5a && other.primaryId == 0x5a5a5a5a);
        }
        assert(!g_MainRuntime.criticalDepth[9]);
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]); g_MainRuntime.flags = 0;
    free(host); free(stage); free(replay); free(workspace); free(ascii);
    g_SessionOwner43e4 = NULL; g_StagePrimary = NULL; g_ReplaySession = NULL;
    g_ReplayRecordingWorkspace = NULL; g_AsciiScene = NULL; g_StageDistortionGate = NULL;
}

int recordCallbackCount, recordStateSeen, recordEventSeen;
bool alterRecordState;
void __fastcall ObserveRecordCleanup(AnimationEventVmView *vm, int event)
{
    assert(event == 1);
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(
        reinterpret_cast<unsigned char *>(vm) - 8);
    ++recordCallbackCount; recordStateSeen = record->state532; recordEventSeen = vm->event;
    if (alterRecordState) record->state532 = 7;
}
CameraVector &RecordPosition(SessionActorFileRecordView &record)
{ return *reinterpret_cast<CameraVector *>(record.unknown4bc); }
int &RecordEndingScript(SessionActorFileRecordView &record)
{ return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&record) + 0x524); }
unsigned int &RecordFlags(SessionActorFileRecordView &record)
{ return *reinterpret_cast<unsigned int *>(record.unknown000); }

void SessionRecordCleanup()
{
    typedef int (__fastcall *ScreenPredicate)(const CameraVector *, float, float);
    ScreenPredicate predicates[] = {IsSessionActorPositionOutside, IsSessionObjectPositionOutside};
    for (int predicate = 0; predicate < 2; ++predicate)
    {
        ScreenPredicate outside = predicates[predicate];
        CameraVector at = {0, 224, 0};
        assert(!outside(&at, 8, 8));
        at.x = -200; assert(outside(&at, 8, 8) == 1);
        at.x = -199.5f; assert(!outside(&at, 8, 8));
        at.x = 200; assert(outside(&at, 8, 8) == 1);
        at.x = 199.5f; assert(!outside(&at, 8, 8));
        at.x = 0; at.y = -8; assert(outside(&at, 8, 8) == 1);
        at.y = -7.5f; assert(!outside(&at, 8, 8));
        at.y = 456; assert(outside(&at, 8, 8) == 1);
        at.y = 455.5f; assert(!outside(&at, 8, 8));
        unsigned int nan = 0x7fc12345; memcpy(&at.x, &nan, 4); at.y = 224;
        assert(!outside(&at, 8, 8));
        at.x = 0; memcpy(&at.y, &nan, 4); assert(!outside(&at, 8, 8));
    }

    SessionActorFilesStorageView *host = static_cast<SessionActorFilesStorageView *>(
        calloc(1, sizeof(SessionActorFilesStorageView)));
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(host && g_RenderBatch);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(host);
    Program program;
    Command &write = program.Add(6, 0, 1);
    write.args[0].integer = 10000; write.args[1].integer = 97; program.Add(2);
    unsigned char *scripts[2] = {NULL, reinterpret_cast<unsigned char *>(program.commands)};
    SceneAnimationFileView file; memset(&file, 0, sizeof(file)); file.scripts = scripts;
    host->file = reinterpret_cast<AnimationFileView *>(&file);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    SessionActorFileRecordView &record = host->records[0];
    for (int locked = 0; locked < 2; ++locked)
    {
        memset(&record, 0, sizeof(record)); record.state532 = 1;
        RecordPosition(record).x = 10; RecordPosition(record).y = 200;
        RecordEndingScript(record) = 1; RecordFlags(record) = 0x20;
        record.vm.callback = ObserveRecordCleanup; record.vm.event = 17;
        record.firstTime.flags = 0x80; recordCallbackCount = 0;
        alterRecordState = locked != 0; g_MainRuntime.flags = locked ? 0x8000 : 0;
        assert(BeginSessionActorRecordCleanup(&record) == 1);
        assert(recordCallbackCount == 1 && recordStateSeen == 3 && recordEventSeen == 17);
        assert(record.state532 == (alterRecordState ? 7 : 3) && record.vm.event == 1);
        assert(RecordFlags(record) == 0x20 && record.firstTime.previous == -1);
        assert(record.firstTime.flags == 0x81 && record.firstTime.scale == &g_AnimationTimeScale);
        SceneAnimationVmView *published = registry->firstTail->vm;
        assert(published->layer == 23 && published->offset.x == 234 && published->offset.y == 216);
        assert(reinterpret_cast<Vm *>(published)->integers[0] == 97 && !g_MainRuntime.criticalDepth[9]);
        unsigned int before = file.unknown130;
        record.state532 = 2; record.vm.event = 19; RecordPosition(record).x = 300;
        record.firstTime.previous = 77; record.firstTime.current = 55;
        recordCallbackCount = 0;
        assert(BeginSessionActorRecordCleanup(&record) == 1);
        assert(recordStateSeen == 2 && recordEventSeen == 19 && recordCallbackCount == 1);
        assert(record.state532 == 3 && record.vm.event == 1 && RecordFlags(record) == 0x28);
        assert(record.firstTime.previous == 77 && record.firstTime.current == 55);
        assert(file.unknown130 == before && !g_MainRuntime.criticalDepth[9]);
        assert(BeginSessionActorRecordCleanup(&record) == 0 && recordCallbackCount == 1);
    }
    alterRecordState = false; g_MainRuntime.flags = 0;
    memset(host->records, 0, sizeof(host->records));
    for (int i = 0; i < 3; ++i)
    {
        SessionActorFileRecordView &r = host->records[i == 2 ? 1999 : i];
        r.state532 = 1; RecordPosition(r).x = 300; RecordEndingScript(r) = -1;
    }
    *reinterpret_cast<int *>(host->records[1].unknown000 + 4) = 1;
    memset(&host->records[2000], 0xa5, sizeof(host->records[2000]));
    // Make even the excluded final slot active: an accidental 2001st visit
    // would invoke its callback and change state, rather than silently skip state5.
    host->records[2000].state532 = 1;
    host->records[2000].vm.callback = ObserveRecordCleanup;
    RecordPosition(host->records[2000]).x = 0; RecordPosition(host->records[2000]).y = 224;
    RecordEndingScript(host->records[2000]) = -1;
    unsigned int gate[0x80 / 4] = {0};
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(gate);
    gate[0x78 / 4] = 96; gate[0x7c / 4] = 1; SweepSessionActorRecords(0);
    assert(host->records[0].state532 == 1 && host->records[1999].state532 == 1);
    gate[0x78 / 4] = 99; SweepSessionActorRecords(0);
    assert(host->records[0].state532 == 1);
    gate[0x78 / 4] = 100; SweepSessionActorRecords(-1);
    assert(host->records[0].state532 == 3 && host->records[1999].state532 == 3);
    assert(host->records[1].state532 == 1 && host->records[2000].state532 == 1);
    gate[0x78 / 4] = 96; gate[0x7c / 4] = 0; SweepSessionActorRecords(0);
    assert(host->records[1].state532 == 3 && host->records[2000].state532 == 1);
    assert(RecordFlags(host->records[2000]) == 0xa5a5a5a5);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(host); free(g_RenderBatch); g_RenderBatch = NULL;
    g_SecondaryActorFiles = NULL; g_StageDistortionGate = NULL;
}

unsigned int retainedOldIds[4];
int retainedObservations, retainedOldSetting;
void __fastcall ObserveRetainedConstruction(AnimationEventVmView *, int event)
{
    assert(event == 1);
    SessionRetainedHostPrefixView *host = static_cast<SessionRetainedHostPrefixView *>(g_SessionOwner43e4);
    assert(!host->animations); // Publication follows the entire constructor.
    assert(reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings)->value == retainedOldSetting);
    for (int i = 0; i < 4; ++i)
        if (retainedOldIds[i])
        {
            AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(retainedOldIds[i]));
            assert(vm && (reinterpret_cast<SceneAnimationVmView *>(vm)->flags.value & 0x10000000));
        }
    ++retainedObservations;
}

struct TransitionTestOwner : SessionListOwner44f4PrefixView
{
    unsigned char unknown01c[0x488 - 0x1c];
    SceneAnimationFileView *file;
};
typedef int (SessionObjectTransitionView::*TransitionMethod)(int, int);
struct TransitionTestVtable
{
    void *unused[5];
    int (__thiscall *transition)(SessionOwnedNodeView *, int, int);
};
TransitionMethod transitionMethods[] = {
    &SessionObjectTransitionView::TransitionLine,
    &SessionObjectTransitionView::TransitionClippedLine,
    &SessionObjectTransitionView::TransitionNodes
};
void InitializeTransitionList(SessionObjectTransitionView *objects, TransitionTestVtable *tables)
{
    typedef char NativeMethodPointer[(sizeof(TransitionMethod) == 4 &&
        offsetof(TransitionTestVtable, transition) == 0x14 &&
        offsetof(TransitionTestOwner, file) == 0x488) ? 1 : -1];
    // Synthetic input vtables point directly to the three actual owned bodies.
    // This does not reconstruct the still-missing native family constructors.
    memset(objects, 0, sizeof(*objects) * 3);
    memset(tables, 0, sizeof(*tables) * 3);
    for (int family = 0; family < 3; ++family)
    {
        memcpy(&tables[family].transition, &transitionMethods[family], 4);
        objects[family].vtable = reinterpret_cast<SessionOwnedNodeVtableView *>(&tables[family]);
        objects[family].position.y = 100;
        objects[family].length = 33;
    }
}
int ApplyCurveArea(SessionObjectTransitionView &object, const CameraVector &center,
    float radius, unsigned int flags, int respectProtection)
{
    // Passive physical inputs, direct qualified owned body, no vtable or native
    // constructor fixture. This does not execute native-family construction.
    return reinterpret_cast<LaserCurveInf *>(&object)->LaserCurveInf::ApplyArea(
        &center, radius, flags, respectProtection);
}
void ResetCurveInput(SessionObjectTransitionView &object, SessionTransitionNodeView *nodes)
{
    memset(&object, 0, sizeof(object));
    object.nodes = nodes; object.nodeCount = 7; object.transitionState = 7;
    object.nodeScript = -1;
    for (int i = 0; i < 7; ++i)
    {
        memset(&nodes[i], i + 1, sizeof(nodes[i]));
        nodes[i].position.x = static_cast<float>(i * 16);
        nodes[i].position.y = 100;
        nodes[i].position.z = static_cast<float>(40 + i);
    }
}
void CurveAreaExamples(SceneAnimationFileView &file, SecondaryItemPoolView &pool,
    SceneVmRegistryView &registry)
{
    SessionObjectTransitionView object;
    SessionTransitionNodeView nodes[7], original[7];
    CameraVector center = {0, 100, 0};
    unsigned int effects = file.unknown130, items = pool.ringIssues;
    ResetCurveInput(object, nodes); object.protection = 1;
    assert(ApplyCurveArea(object, center, 1000, 2, 1) == 0);
    assert(object.nodeCount == 7 && object.transitionState == 7);
    center.x = 1000;
    assert(ApplyCurveArea(object, center, 0, 2, 0) == 0);
    assert(file.unknown130 == effects && pool.ringIssues == items);

    center.x = 0;
    assert(ApplyCurveArea(object, center, 1000, 2, 0) == 7);
    assert(reinterpret_cast<unsigned char *>(&object)[0x7c] == 1);
    assert(object.nodeCount == 7 && object.transitionState == 7);
    effects += 3; items += 3;
    assert(file.unknown130 == effects && pool.ringIssues == items);
    SceneAnimationVmView *last = registry.firstTail->vm;
    assert(last->scriptId == 2 && last->offset.z == 46 && last->layer == 23);

    ResetCurveInput(object, nodes); memcpy(original, nodes, sizeof(nodes));
    center.x = 8;
    assert(ApplyCurveArea(object, center, 8, 0, 0) == 2);
    assert(object.nodeCount == 5 && object.transitionState == 7);
    assert(!memcmp(nodes, original + 2, 5 * sizeof(*nodes)));
    assert(!reinterpret_cast<unsigned char *>(&object)[0x7c]);
    ++effects;
    assert(file.unknown130 == effects && pool.ringIssues == items);

    ResetCurveInput(object, nodes); memcpy(original, nodes, sizeof(nodes));
    center.x = 40;
    assert(ApplyCurveArea(object, center, 8, 2, 0) == 2);
    assert(object.nodeCount == 3 && !memcmp(nodes, original + 4, 3 * sizeof(*nodes)));
    effects += 2; items += 2;
    assert(file.unknown130 == effects && pool.ringIssues == items);

    ResetCurveInput(object, nodes); memcpy(original, nodes, sizeof(nodes));
    center.x = 88;
    assert(ApplyCurveArea(object, center, 8, 0, 0) == 2);
    assert(object.nodeCount == 5 && !memcmp(nodes, original, 5 * sizeof(*nodes)));
    ++effects;
    assert(file.unknown130 == effects && pool.ringIssues == items);

    ResetCurveInput(object, nodes);
    for (int i = 0; i < 7; ++i) nodes[i].position.x = (i == 1 || i == 4) ? 100.0f : 0.0f;
    memcpy(original, nodes, sizeof(nodes)); center.x = 100;
    assert(ApplyCurveArea(object, center, 0, 0, 0) == 2);
    assert(object.nodeCount == 5 && !memcmp(nodes, original + 2, 5 * sizeof(*nodes)));
    assert(nodes[2].position.x == 100); // A later selected island is retained.
    ++effects;
    assert(file.unknown130 == effects && pool.ringIssues == items);

    ResetCurveInput(object, nodes); object.nodeCount = 1;
    nodes[0].position.x = center.x = 500;
    assert(ApplyCurveArea(object, center, 0, 2, 0) == 1);
    ++effects;
    assert(file.unknown130 == effects && pool.ringIssues == items);

    ResetCurveInput(object, nodes); center.x = 0;
    unsigned int nanBits = 0x7fc00000; float nanRadius;
    memcpy(&nanRadius, &nanBits, sizeof(nanRadius));
    assert(ApplyCurveArea(object, center, nanRadius, 2, 0) == 7);
    effects += 3; items += 3;
    assert(file.unknown130 == effects && pool.ringIssues == items);
    assert(!g_MainRuntime.criticalDepth[9]);
}
void SessionObjectTransitions()
{
    TransitionTestOwner owner; memset(&owner, 0, sizeof(owner)); g_SessionOwner44f4 = &owner;
    SecondaryItemPoolView *pool = static_cast<SecondaryItemPoolView *>(calloc(1, sizeof(*pool)));
    assert(pool); g_SessionRetainedPool = reinterpret_cast<SessionRetainedPoolPrefixView *>(pool);
    Program program; program.Add(2);
    unsigned char *scripts[5];
    for (int i = 0; i < 5; ++i) scripts[i] = reinterpret_cast<unsigned char *>(program.commands);
    SceneAnimationFileView file;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        memset(&file, 0, sizeof(file)); file.scripts = scripts; owner.file = &file;
        memset(pool, 0, sizeof(*pool)); g_MainRuntime.flags = locked ? 0x8000 : 0;
        SessionObjectTransitionView objects[3]; TransitionTestVtable tables[3];
        InitializeTransitionList(objects, tables);
        for (int family = 0; family < 3; ++family)
        {
            objects[family].protection = 1; objects[family].transitionState = 7;
            assert((objects[family].*transitionMethods[family])(1, 1) == 0);
            assert(objects[family].transitionState == 7 && !file.unknown130 && !pool->ringIssues);
            objects[family].length = 16;
            assert((objects[family].*transitionMethods[family])(1, 0) == 0);
            assert(objects[family].transitionState == 1 && !file.unknown130 && !pool->ringIssues);
        }
        objects[0].position.x = objects[1].position.x = 500;
        objects[0].length = objects[1].length = 33;
        assert(objects[0].TransitionLine(1, 0) == 2 && file.unknown130 == 2 && !pool->ringIssues);
        assert(objects[1].TransitionClippedLine(1, 0) == 2 && file.unknown130 == 2 && !pool->ringIssues);
        objects[0].position.x = objects[1].position.x = 0;
        assert(objects[0].TransitionLine(1, 0) == 2 && file.unknown130 == 4 && pool->ringIssues == 2);
        assert(objects[1].TransitionClippedLine(1, 0) == 2 && file.unknown130 == 6 && pool->ringIssues == 4);
        SessionTransitionNodeView nodes[7] = {0};
        for (int j = 0; j < 7; ++j) { nodes[j].position.x = 1000; nodes[j].position.y = 100; }
        nodes[0].position.x = 0; nodes[3].position.x = -224; nodes[6].position.x = 1000;
        objects[2].nodes = nodes; objects[2].nodeCount = 7;
        objects[2].nodeScript = -1; // Signed short produces script 2.
        assert(objects[2].TransitionNodes(1, 0) == 0 && file.unknown130 == 9 && pool->ringIssues == 5);
        SceneAnimationVmView *vm = registry->first->vm;
        assert(vm->scriptId == 4 && vm->layer == 23 && vm->offset.x == 732 && vm->offset.y == 116);
        for (int j = 0; j < 6; ++j) vm = vm->updateNode.next->vm;
        assert(vm->scriptId == 2 && vm->offset.x == 224 && vm->offset.y == 116);
        assert(registry->executedScripts == 9 && !g_MainRuntime.criticalDepth[9]);
        for (int j = 0; j < 5; ++j)
        {
            SecondaryItemView &item = pool->records[616 + j];
            assert(item.state == 5 && item.type == 9 && item.unknown9b8 == 9);
            assert(fabs(item.velocity.y + 0.6) < 0.00001 && item.velocityZ == 0);
        }
        assert(pool->records[616].position.x == 8 && pool->records[617].position.x == 24);
        assert(pool->records[620].position.x == 0 && pool->ringIndex == 5);
        owner.first = &objects[0]; objects[0].next = &objects[1]; objects[1].next = &objects[2];
        assert(TransitionSessionObjects(1, 0) == 1 && file.unknown130 == 9 && pool->ringIssues == 5);
        objects[0].transitionState = objects[1].transitionState = 0;
        objects[0].protection = 1; objects[1].protection = 0;
        assert(TransitionSessionObjects(1, 1) == 1 && file.unknown130 == 11 && pool->ringIssues == 7);
        assert(objects[0].transitionState == 0 && objects[1].transitionState == 1);
        float retainedScale = 0.5f;
        for (int family = 0; family < 3; ++family)
        {
            SceneVmTimer *time = reinterpret_cast<SceneVmTimer *>(
                reinterpret_cast<unsigned char *>(&objects[family]) + 0x438);
            time->flags = family == 1 ? 0x81 : 0x80;
            time->scale = &retainedScale; time->current = 17; time->fraction = 0.75f;
            objects[family].protection = 99;
        }
        assert(ResetAndTransitionSessionObjects() == 0 && file.unknown130 == 18 && pool->ringIssues == 12);
        for (int family = 0; family < 3; ++family)
        {
            SceneVmTimer *time = reinterpret_cast<SceneVmTimer *>(
                reinterpret_cast<unsigned char *>(&objects[family]) + 0x438);
            assert(time->previous == -1 && time->current == 0 && time->fraction == 0 && time->flags == 0x81);
            assert(time->scale == (family == 1 ? &retainedScale : &g_AnimationTimeScale));
            assert(objects[family].transitionState == 1 && objects[family].protection == 0);
        }
        owner.first = NULL;
        assert(ResetAndTransitionSessionObjects() == 0 && TransitionSessionObjects(1, 0) == 1);
        assert(file.unknown130 == 18 && pool->ringIssues == 12 && !g_MainRuntime.criticalDepth[9]);
        CurveAreaExamples(file, *pool, *registry);
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]); g_MainRuntime.flags = 0;
    free(pool); g_SessionRetainedPool = NULL; g_SessionOwner44f4 = NULL;
}
void ResetRecordAreaInput(SessionActorFileRecordView &record, int state, float x,
    float width = 0.0f)
{
    memset(&record, 0, sizeof(record)); record.state532 = static_cast<unsigned short>(state);
    SessionActorRecordAreaFields &fields = *reinterpret_cast<SessionActorRecordAreaFields *>(&record);
    fields.flags = 0x20; fields.position.x = x; fields.position.y = 100; fields.position.z = 7;
    fields.width = width; fields.height = 0; fields.value53c = 123;
    RecordEndingScript(record) = -1;
}
void __fastcall MoveAreaRecordInCallback(AnimationEventVmView *vm, int event)
{
    assert(event == 1);
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(
        reinterpret_cast<unsigned char *>(vm) - 8);
    assert(record->state532 == 3);
    RecordPosition(*record).x = 500;
}
void SessionRecordAreaServices()
{
    SessionActorFilesStorageView *host = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*host)));
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*master)));
    SecondaryActorConstructionView *actors = static_cast<SecondaryActorConstructionView *>(calloc(3, sizeof(*actors)));
    SecondaryItemPoolView *pool = static_cast<SecondaryItemPoolView *>(calloc(1, sizeof(*pool)));
    assert(host && master && actors && pool);
    SecondaryMasterActorNodeView nodes[3];
    struct Gate { unsigned char opaque[0x78]; int value; unsigned int flags; } gate;
    memset(&gate, 0, sizeof(gate));
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(host);
    g_SecondaryMaster = master;
    g_SessionRetainedPool = reinterpret_cast<SessionRetainedPoolPrefixView *>(pool);
    Program program; program.Add(2);
    unsigned char *scripts[97];
    for (int i = 0; i < 97; ++i) scripts[i] = reinterpret_cast<unsigned char *>(program.commands);
    SceneAnimationFileView file;
    unsigned int nanBits = 0x7fc12345; float nanValue; memcpy(&nanValue, &nanBits, 4);
    for (int i = 0; i < 4; ++i)
    {
        g_SessionRecordSmallSpriteColors[i] = 0x10000000u + i;
        g_SessionRecordMediumSpriteColors[i] = 0x20000000u + i;
        g_SessionRecordLargeSpriteColors[i] = 0x30000000u + i;
    }
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        memset(host, 0, sizeof(*host)); memset(master, 0, sizeof(*master));
        memset(actors, 0, 3 * sizeof(*actors)); memset(pool, 0, sizeof(*pool));
        memset(&file, 0, sizeof(file)); file.scripts = scripts;
        host->file = reinterpret_cast<AnimationFileView *>(&file);
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        for (int i = 0; i < 3; ++i)
        {
            nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(actors + i);
            nodes[i].next = i == 2 ? NULL : nodes + i + 1;
            actors[i].state.flags = 0x800; actors[i].state.world.position.y = 100;
            actors[i].state.counter.value = 200000;
        }
        master->first = nodes;
        actors[1].state.world.position.x = 32; actors[2].state.world.position.x = 33;
        actors[1].state.counter.flags = 1; actors[1].state.counter.baseline = 123;
        actors[1].state.counter.scaled = 1400003;
        CameraVector center = {0, 100, 0};
        DamageSecondaryActorsInCircle(&center, 16, 0);
        assert(actors[0].state.counter.value == 100001 && actors[1].state.counter.value == 185714);
        assert(actors[1].state.counter.scaled == 1300004 && actors[2].state.counter.value == 200000);
        for (int i = 0; i < 3; ++i) actors[i].state.counter.value = 200000;
        DamageSecondaryActorsInCircle(&center, nanValue, 1);
        for (int i = 0; i < 3; ++i) assert(actors[i].state.counter.value == 200000);
        actors[0].state.world.position.x = -194; actors[1].state.world.position.x = -193.5f;
        actors[2].state.flags = 0; center.x = -194;
        DamageSecondaryActorsInCircle(&center, 0, 1);
        assert(pool->ringIssues == 1 && pool->records[616].position.x == -193.5f);
        assert(actors[0].state.counter.value == 100001); // Damage precedes radius-2 item clipping.
        center.x = 0; actors[0].state.world.position.x = 26; actors[1].state.world.position.x = 27;
        for (int i = 0; i < 2; ++i)
        { actors[i].state.counter.value = 200000; actors[i].state.counter.flags = 0; }

        ResetRecordAreaInput(host->records[0], 2, 9);
        ResetRecordAreaInput(host->records[1], 2, 11);
        ResetRecordAreaInput(host->records[2], 2, 0);
        reinterpret_cast<SessionActorRecordAreaFields *>(&host->records[2])->filterValue = -1;
        ResetRecordAreaInput(host->records[3], 4, 0); // Cleanup returns0, but circle still emits an item.
        ResetRecordAreaInput(host->records[4], 2, 15, 10);
        ResetRecordAreaInput(host->records[5], 2, 15.25f, 10);
        ResetRecordAreaInput(host->records[2000], 2, 0);
        gate.value = 96; gate.flags = 1;
        assert(CleanupSessionActorRecordsInCircle(&center, 30, 1, -1) == 0);
        assert(host->records[0].state532 == 3 && host->records[1].state532 == 2);
        assert(host->records[2].state532 == 2 && host->records[3].state532 == 4);
        assert(host->records[4].state532 == 3 && host->records[5].state532 == 2);
        assert(host->records[2000].state532 == 2 && pool->ringIssues == 5);
        assert(actors[0].state.counter.value == 100001 && actors[1].state.counter.value == 200000);
        for (int i = 0; i < 3; ++i) actors[i].state.flags = 0;
        for (int boundary = 0; boundary < 2; ++boundary)
        {
            memset(host->records, 0, 10 * sizeof(host->records[0]));
            ResetRecordAreaInput(host->records[0], 2, 25);
            gate.value = boundary ? 100 : 95;
            CleanupSessionActorRecordsInCircle(&center, 30, 0, 0);
            assert(host->records[0].state532 == 3 && pool->ringIssues == 5);
        }
        memset(host->records, 0, 10 * sizeof(host->records[0]));
        ResetRecordAreaInput(host->records[0], 2, 0); gate.flags = 0;
        actors[0].state.flags = 0x800; actors[0].state.world.position.x = 0;
        actors[0].state.counter.value = 200000;
        CleanupSessionActorRecordsInCircle(&center, nanValue, 1, 0);
        assert(host->records[0].state532 == 3 && pool->ringIssues == 6);
        assert(actors[0].state.counter.value == 200000); // Record NaN selection differs from actor selection.
        actors[0].state.flags = 0;
        ResetRecordAreaInput(host->records[0], 2, 0);
        host->records[0].vm.callback = MoveAreaRecordInCallback;
        CleanupSessionActorRecordsInCircle(&center, 0, 1, 0);
        assert(RecordPosition(host->records[0]).x == 500 && pool->ringIssues == 6);

        memset(host->records, 0, 10 * sizeof(host->records[0]));
        CameraVector *query = reinterpret_cast<CameraVector *>(reinterpret_cast<unsigned char *>(host) + 0x44);
        query[0].x = 0; query[0].y = 100; query[1].x = query[1].y = 20;
        AnimationSpriteView sizes[4]; memset(sizes, 0, sizeof(sizes));
        sizes[0].width = 16; sizes[1].width = 32; sizes[2].width = 33; sizes[3].width = nanValue;
        for (int i = 0; i < 7; ++i) ResetRecordAreaInput(host->records[i], i == 1 ? 4 : i == 6 ? 3 : 2, 0);
        RecordPosition(host->records[0]).x = -10; RecordPosition(host->records[1]).x = 10;
        RecordPosition(host->records[5]).x = 11;
        ResetRecordAreaInput(host->records[8], 2, nanValue);
        for (int i = 0; i < 4; ++i)
        {
            host->records[i].vm.sprite = sizes + i;
            reinterpret_cast<SessionActorRecordAreaFields *>(&host->records[i])->variant = static_cast<short>(i == 3 ? 0 : i + 1);
        }
        host->records[8].vm.sprite = sizes;
        gate.value = 99; gate.flags = 1;
        assert(MarkSessionActorRecordsInRectangle(1) == 0 && file.unknown130 == 0 && pool->ringIssues == 6);
        assert(reinterpret_cast<SessionActorRecordAreaFields *>(&host->records[0])->value53c == 123);
        gate.flags = 0;
        assert(MarkSessionActorRecordsInRectangle(7) == 0 && file.unknown130 == 6 && pool->ringIssues == 12);
        const unsigned int colors[] = {0x10000001, 0x20000002, 0x30000003, 0x30000000, 0xffffffff, 0x10000000};
        SceneVmNodeView *node = registry->first;
        for (int i = 0; i < 6; ++i, node = node->next)
        {
            assert(node && node->vm->scriptId == 0x60 && node->vm->layer == 23 && node->vm->color == colors[i]);
            assert(node->vm->offset.y == 116 && node->vm->offset.z == 7);
        }
        assert(!node && registry->executedScripts == 6 && registry->first->vm->offset.x == 214);
        assert(host->records[0].state532 == 2 && host->records[1].state532 == 4);
        assert(reinterpret_cast<SessionActorRecordAreaFields *>(&host->records[0])->value53c == 0);
        assert(RecordFlags(host->records[0]) == 0x28 && RecordFlags(host->records[5]) == 0x20);
        assert(RecordFlags(host->records[2000]) == 0x20 && host->records[2000].state532 == 2);
        MarkSessionActorRecordsInRectangle(0);
        assert(file.unknown130 == 12 && registry->executedScripts == 12 && pool->ringIssues == 12);
        memset(host->records, 0, 10 * sizeof(host->records[0]));
        ResetRecordAreaInput(host->records[0], 2, 500); query[0].x = 500;
        MarkSessionActorRecordsInRectangle(1);
        assert(file.unknown130 == 13 && pool->ringIssues == 13 && registry->firstTail->vm->offset.x == 724);
        assert(!g_MainRuntime.criticalDepth[9]);
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]); g_MainRuntime.flags = 0;
    free(host); free(master); free(actors); free(pool);
    g_SecondaryActorFiles = NULL; g_SecondaryMaster = NULL; g_SessionRetainedPool = NULL; g_StageDistortionGate = NULL;
}
void RetainedAnimationConstruction()
{
    struct TransitionedObject : SessionOwnedNodeView { int state; } transitioned;
    memset(&transitioned, 0, sizeof(transitioned)); transitioned.state = 1;
    TransitionTestOwner objects; memset(&objects, 0, sizeof(objects));
    SessionObjectTransitionView mixed[3]; TransitionTestVtable tables[3];
    SessionTransitionNodeView nodes[4] = {0};
    for (int node = 0; node < 4; ++node) nodes[node].position.y = 100;
    g_SessionOwner44f4 = &objects;
    SessionActorFilesStorageView *records = static_cast<SessionActorFilesStorageView *>(
        calloc(1, sizeof(SessionActorFilesStorageView)));
    SessionRetainedHostPrefixView *host = static_cast<SessionRetainedHostPrefixView *>(
        calloc(1, sizeof(SessionRetainedHostPrefixView)));
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(SecondaryMasterView)));
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(
        calloc(1, sizeof(SecondaryActorConstructionView)));
    assert(records && host && master && actor);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(records);
    g_SessionOwner43e4 = host; g_SecondaryMaster = master;
    unsigned int gate[0x80 / 4] = {0};
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(gate);
    SecondaryMasterActorNodeView actorNode = {reinterpret_cast<SecondaryActorDeleteView *>(actor), NULL};
    master->first = master->last = &actorNode; master->count = 1;
    master->time.flags = 1; master->time.scale = &g_AnimationTimeScale;
    reinterpret_cast<SecondaryActorEndingSettings *>(actor->state.unknown1678)->script = -1;
    unsigned char data[64] = {0};
    SessionRetainedAnimationEntry *entries = reinterpret_cast<SessionRetainedAnimationEntry *>(data);
    entries[0].offset = 32; entries[1].offset = 48; host->data = data;
    Program programs[5]; unsigned char *scripts[5];
    for (int i = 0; i < 5; ++i)
    {
        Command &write = programs[i].Add(6, 0, 1);
        write.args[0].integer = 10000; write.args[1].integer = 100 + i; programs[i].Add(2);
        scripts[i] = reinterpret_cast<unsigned char *>(programs[i].commands);
    }
    SceneAnimationFileView file;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
        assert(g_RenderBatch);
        memset(&file, 0, sizeof(file)); file.scripts = scripts;
        objects.file = &file;
        InitializeTransitionList(mixed, tables);
        mixed[0].next = &transitioned; transitioned.next = &mixed[1];
        mixed[1].next = &mixed[2]; mixed[2].nodes = nodes; mixed[2].nodeCount = 4;
        StageMeshRuntime().animationFile = &file;
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        ActorInstructionSettingsView &settings =
            *reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings);
        settings.value = 88; settings.unknown07c = 0x11223344;
        memset(retainedOldIds, 0, sizeof(retainedOldIds)); retainedObservations = 0;
        int beforeTime = master->time.current;
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        for (int selection = 0; selection < 3; ++selection)
        {
            const int index = selection == 2 ? 1 : 0;
            settings.progress = 7; retainedOldSetting = settings.value;
            SessionActorFileRecordView &record = records->records[0];
            memset(&record, 0, sizeof(record)); record.state532 = 1;
            RecordPosition(record).x = 300; RecordEndingScript(record) = -1;
            record.vm.callback = ObserveRetainedConstruction;
            objects.first = selection == 2 ? &mixed[0] : NULL;
            SelectSessionRetainedAnimation(index);
            SessionRetainedAnimationStorageView *current =
                reinterpret_cast<SessionRetainedAnimationStorageView *>(host->animations);
            assert(current && current->index == index && current->entry == data + (index ? 48 : 32));
            assert(retainedObservations == selection + 1 && record.state532 == 3);
            assert(settings.value == index + 1 && settings.progress == (selection == 1 ? 7u : 0u));
            assert(settings.unknown07c == 0x11223344 && !g_MainRuntime.criticalDepth[9]);
            SceneVmTimer *timers[] = {&current->firstTime, &current->secondTime, &current->thirdTime};
            for (int j = 0; j < 3; ++j)
                assert(timers[j]->previous == -1 && timers[j]->current == 0 && timers[j]->fraction == 0 &&
                    timers[j]->flags == 1 && timers[j]->scale == &g_AnimationTimeScale);
            assert(current->animationIds[0] == 0 && current->animationIds[1] == 0 &&
                current->animationIds[2] == 0 && current->animationIds[7] == 0);
            for (int j = 0; j < 4; ++j)
            {
                unsigned int id = current->animationIds[j + 3]; assert(id);
                SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
                    FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
                assert(vm && vm->scriptId == j && vm->layer == 23);
                assert(reinterpret_cast<Vm *>(vm)->integers[0] == 100 + j);
                assert(!vm->offset.x && !vm->offset.y && !vm->offset.z);
                unsigned char *bytes = reinterpret_cast<unsigned char *>(vm);
                assert(bytes[0x49c] == 16 && bytes[0x49d] == 16);
                retainedOldIds[j] = id;
            }
            for (int j = 0; j < 3; ++j)
                assert(current->vectors[j].x == 8 && !current->vectors[j].y && !current->vectors[j].z);
            assert(!current->value08c && !current->unknown090 && !current->unknown060);
            assert(!current->unknown094 && !current->unknown098 && !current->unknown09c);
            assert(current->colors[0] == 0xf8f08f && current->colors[1] == 0x8088ff && current->colors[2] == 0xd8d8d8);
            assert(master->first == &actorNode && master->count == 1 && actor->state.flags == 0x1000000);
            assert(master->time.current == beforeTime + selection + 1);
            assert(file.unknown130 == static_cast<unsigned int>((selection + 1) * 4 + (selection == 2 ? 6 : 0)));
            assert(registry->executedScripts == file.unknown130 && !registry->second);
            if (selection == 2)
                for (int family = 0; family < 3; ++family) assert(mixed[family].transitionState == 1);
        }
        DestroySessionRetentionAnimations(host->animations); operator delete(host->animations); host->animations = NULL;
        free(g_RenderBatch); g_RenderBatch = NULL;
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]); g_MainRuntime.flags = 0;
    StageMeshRuntime().animationFile = NULL;
    free(actor); free(master); free(host); free(records);
    g_SecondaryMaster = NULL; g_SessionOwner43e4 = g_SessionOwner44f4 = NULL;
    g_SecondaryActorFiles = NULL; g_StageDistortionGate = NULL;
}
}
void SessionActorEmissionExamples();
int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    SecondaryConstructionPairTween pair;
    memset(&pair, 0xa5, sizeof(pair));
    ResetActorPairControl1(&pair); ResetActorPairControl2(&pair);
    assert(pair.control1[0] == 7.0f && pair.control1[1] == 8.0f);
    assert(pair.control2[0] == 7.0f && pair.control2[1] == 8.0f);
    assert(g_AnimationExternalVector.x == 1.0f && g_AnimationExternalVector.y == 2.0f);
    EntryAndClock(); FrameMotionPrecision(); FrameUvWrapBoundaries(); ArithmeticAndReferences();
    IntegerRandomRanges(); ExplicitIntegerArithmetic(); ExplicitIntegerCompoundArithmetic();
    CapturedFloatArithmetic(); GeneratedWidthAndCount(); DirectPositionLanes(); ComparisonContinuations(); OrderedComparisons();
    RandomComparisonOperands();
    ScalarResultTails(); EventWaitAndRestore(); EventActiveBitWrite(); PrimaryFlagLaneWrites();
    OffsetSnapshotAndSecondaryFlagWrites();
    SpriteBindingAndRandom();
    RelatedFactoryRecursion(); InheritedChildOffsets(); RoundedChildOffsets(); DefaultTweenControlCopies();
    ColorTweenOperandCaptures(); RotationTweenTargetCapture(); ScaleTweenOperandOrder(); UvTweenCapturesAndGeneratedContinuation(); RibbonParentAndCursorCaptures(); GeometryAndTweenPhase();
    ActorFactoryPublication();
    PreservingScriptBindingAndLaserSelector();
    PositionedScriptBinding();
    LaserLineInitializationExamples();
    InstructionUiStorage(); InstructionHostAnimationPublication();
    MasterCleanupPublication();
    SessionDistortionEndServices();
    SessionRecordCleanup();
    SessionRecordAreaServices();
    SessionObjectTransitions();
    RetainedAnimationConstruction();
    SessionActorEmissionExamples();
    return 0;
}
