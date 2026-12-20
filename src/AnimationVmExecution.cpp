#include "AnimationVmExecutionState.hpp"
#include "AnimationVmTimers.hpp"
#include "StageSceneDrawing.hpp"
#include "AnimationTween.hpp"
#include "AnimationGeometryMode.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationRandom.hpp"
#include "SceneAnimationRelations.hpp"
#include "GeneratedAnimation.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SecondaryScriptInterpreter.hpp"
#include "Camera.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <stdlib.h>
#pragma intrinsic(fmod, acos, atan)

namespace
{
typedef AnimationVmExecutionView Vm;
typedef AnimationVmInstruction Instruction;
__forceinline AnimationVmArgumentView *Arguments(Vm *vm)
{ return reinterpret_cast<AnimationVmArgumentView *>(vm); }
__forceinline AnimationVmTweenSetupView *Tweens(Vm *vm)
{ return reinterpret_cast<AnimationVmTweenSetupView *>(vm); }
__forceinline SceneAnimationVmView *SceneVm(Vm *vm)
{ return reinterpret_cast<SceneAnimationVmView *>(vm); }
__forceinline int Integer(Vm *vm, Instruction *instruction, int index)
{
    int value = instruction->Operands()[index].integer;
    return (instruction->references & (1u << index)) ?
        ReadAnimationIntArgument(Arguments(vm), value) : value;
}
__forceinline double Real(Vm *vm, Instruction *instruction, int index)
{
    double value = instruction->Operands()[index].real;
    if (instruction->references & (1u << index))
        value = ReadAnimationFloatArgument(Arguments(vm), static_cast<float>(value));
    return value;
}
// Resolve the captured float lane without rounding the resolver's result.
__forceinline double ReadCapturedFloatOperand(Vm *vm, Instruction *instruction, int index)
{
    const float &value = instruction->Operands()[index].real;
    if (instruction->references & (1u << index))
        return ReadAnimationFloatArgument(Arguments(vm), value);
    return value;
}
// Child offsets capture the resolved value in a single-precision lane before publication.
__forceinline float ReadRoundedFloatOperand(Vm *vm, Instruction *instruction, int index)
{
    float value = instruction->Operands()[index].real;
    if (instruction->references & (1u << index))
        value = static_cast<float>(ReadAnimationFloatArgument(Arguments(vm), value));
    return value;
}
__forceinline int *IntegerTarget(Vm *vm, Instruction *instruction)
{
    int *operand = &instruction->Operands()[0].integer;
    return (instruction->references & 1) ? AnimationIntDestination(Arguments(vm), operand) : operand;
}
__forceinline float *RealTarget(Vm *vm, Instruction *instruction)
{
    float *operand = &instruction->Operands()[0].real;
    return (instruction->references & 1) ? AnimationFloatDestination(Arguments(vm), operand) : operand;
}
__forceinline int Add(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) + static_cast<unsigned int>(right)); }
__forceinline int Subtract(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) - static_cast<unsigned int>(right)); }
__forceinline int Multiply(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) * static_cast<unsigned int>(right)); }
__forceinline void SetBits(unsigned int &flags, unsigned int mask, unsigned int value)
{ flags ^= (flags ^ value) & mask; }
__forceinline void SetGeneratedMode(Vm *vm, unsigned int mode)
{
    unsigned int bits = mode << 23;
    vm->flags = (vm->flags & ~(0x0f800000u & ~bits)) | bits;
}
__forceinline void ResetVector(StageVectorTween &tween)
{ ResetAnimationVectorTweenTime(reinterpret_cast<AnimationVectorTweenTimeView *>(&tween)); }
__forceinline void ResetScalar(AnimationFloatScalarTween &tween)
{ ResetAnimationScalarTweenTime(reinterpret_cast<AnimationScalarTweenTimeView *>(&tween)); }
__forceinline void BindSprite(Vm *vm, int sprite)
{
    SceneAnimationFileView *file;
    if (sprite < 0)
    {
        file = static_cast<SceneAnimationFileView *>(g_AsciiScene->transitionFile);
        sprite = 0x108;
    }
    else file = vm->file;
    BindAnimationSprite(file, sprite, reinterpret_cast<AnimationVmView *>(vm));
    vm->spriteChangeTime = vm->time.current;
}
__forceinline void FrameUv(AnimationFloatPair &uv, const CameraVector &point)
{
    uv.x = static_cast<float>(point.x / 640.0);
    uv.y = static_cast<float>(point.y / 480.0);
    if (uv.x < 0.0f) uv.x = 0.0f;
    if (uv.y < 0.0f) uv.y = 0.0f;
}
__forceinline CameraVector RibbonPosition(const Vm *vm, const Vm *parent)
{
    CameraVector sum = {vm->position.x + vm->extraOffset.x,
        vm->position.y + vm->extraOffset.y, vm->position.z + vm->extraOffset.z};
    CameraVector result = {sum.x + vm->offset.x, vm->offset.y + sum.y, vm->offset.z + sum.z};
    if (parent)
    {
        CameraVector parentSum = {parent->position.x + parent->extraOffset.x,
            parent->position.y + parent->extraOffset.y, parent->position.z + parent->extraOffset.z};
        CameraVector parentPosition = {parentSum.x + parent->offset.x,
            parent->offset.y + parentSum.y, parent->offset.z + parentSum.z};
        result.x = parentPosition.x + result.x;
        result.y = parentPosition.y + result.y;
        result.z = parentPosition.z + result.z;
    }
    return result;
}
__forceinline void Polar(RenderVertex &vertex, float angle, float radius)
{ reinterpret_cast<AnimationVmPolarPair *>(&vertex.x)->SetPolar(angle, radius); }
}

int __stdcall ExecuteAnimationVm(AnimationVmView *opaque)
{
    Vm *vm = reinterpret_cast<Vm *>(opaque);
    float savedScale;
    Instruction *instruction;
    float width;
    float scalarResult;
    float *realDestination;
    if (!vm->instruction) goto StopExecution;
    if (vm->flags & 0x40000) return 0;
    savedScale = g_AnimationTimeScale;
    if (vm->flags & 0x80000000u) g_AnimationTimeScale = 1.0f;
    short event = vm->event;
    if (event) goto HandleEvent;
Dispatch:
    instruction = vm->instruction;
    if (instruction->time > vm->time.current) goto FrameUpdate;
    switch (instruction->opcode)
    {
    case 4:
        SetStageTimer(&vm->time, instruction->Operands()[1].integer);
        vm->instruction = reinterpret_cast<Instruction *>(vm->scriptStart + instruction->Operands()[0].integer);
        goto Dispatch;
    case 5:
    {
        int *counter = IntegerTarget(vm, instruction);
        *counter = Subtract(*counter, 1);
        if (Integer(vm, instruction, 0) > 0)
        {
            SetStageTimer(&vm->time, instruction->Operands()[2].integer);
            vm->instruction = reinterpret_cast<Instruction *>(vm->scriptStart + instruction->Operands()[1].integer);
            goto Dispatch;
        }
        break;
    }
    case 69:
        vm->flags &= ~1u;
    case 63:
        event = vm->event;
        if (event) goto HandleEvent;
        vm->flags |= 0x2000;
        AddStageTimerOffset(&vm->time, -1.0f);
        goto FrameUpdate;
    case 81:
        vm->time = vm->savedTime;
        vm->instruction = vm->savedInstruction;
        goto Dispatch;
    case 28:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left == right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 29:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left == right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 30:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left != right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 31:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left != right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 32:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left < right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 33:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left < right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 34:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left <= right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 35:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left <= right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 36:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left > right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 37:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left > right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 38:
    {
        int left;
        if (instruction->references & 1)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
        else
            left = instruction->Operands()[0].integer;
        int right = Integer(vm, instruction, 1);
        if (!(left >= right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case 39:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        if (!(left >= right)) goto AdvanceInstruction;
        goto ConditionalJump;
    }
    case -1:
    case 1:
        vm->flags &= ~1u;
    case 2:
        vm->instruction = NULL;
        g_AnimationTimeScale = savedScale;
    StopExecution:
        return 1;
    // Properties, drawing modes and tween setup.
    case 86:
    {
        unsigned int value = static_cast<unsigned int>(Integer(vm, instruction, 0));
        SetBits(vm->flags, 0x80000000u, value << 31);
        break;
    }
    case 88:
    {
        int script = Integer(vm, instruction, 0);
        CreateRelatedSceneAnimationVmInternal(vm->file, script, SceneVm(vm), 0);
        break;
    }
    case 96:
    {
        int script = Integer(vm, instruction, 0);
        AnimationVmId id = CreateRelatedSceneAnimationVmInternal(vm->file, script, SceneVm(vm), 0);
        Vm *child = reinterpret_cast<Vm *>(ClearMissingAnimationId(&id.value));
        child->extraOffset.x = static_cast<float>(ReadRoundedFloatOperand(vm, instruction, 1));
        child->extraOffset.y = static_cast<float>(ReadRoundedFloatOperand(vm, instruction, 2));
        break;
    }
    case 91:
    {
        int script = Integer(vm, instruction, 0);
        CreateRelatedSceneAnimationVmInternal(vm->file, script, SceneVm(vm), 2);
        break;
    }
    case 90:
    {
        int script = Integer(vm, instruction, 0);
        CreateRelatedSceneAnimationVmInternal(vm->file, script, SceneVm(vm), 4);
        break;
    }
    case 92:
    {
        int script = Integer(vm, instruction, 0);
        CreateRelatedSceneAnimationVmInternal(vm->file, script, SceneVm(vm), 6);
        break;
    }
    case 97:
    {
        int script = Integer(vm, instruction, 0);
        AnimationVmId id = CreateInheritedSceneAnimationVmId(vm->file, script, SceneVm(vm));
        Vm *child = reinterpret_cast<Vm *>(ClearMissingAnimationId(&id.value));
        child->extraOffset.x = static_cast<float>(ReadRoundedFloatOperand(vm, instruction, 1));
        float y = static_cast<float>(ReadRoundedFloatOperand(vm, instruction, 2));
        child->extraOffset.y = y;
        vm->instruction = instruction->Next();
        goto Dispatch;
    }
    case 95:
    {
        int script = Integer(vm, instruction, 0);
        CreateInheritedSceneAnimationVmId(vm->file, script, SceneVm(vm));
        break;
    }
    case 3:
    {
        vm->flags |= 1;
        int sprite;
        if (vm->spriteSelector)
        {
            int input = Integer(vm, instruction, 0);
            sprite = vm->spriteSelector(vm, input);
        }
        else sprite = Integer(vm, instruction, 0);
        BindSprite(vm, sprite);
        break;
    }
    case 102:
    {
        vm->flags |= 1;
        int sprite;
        if (vm->spriteSelector)
        {
            int first;
            if (instruction->references & 1)
                first = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
            else
                first = instruction->Operands()[0].integer;
            unsigned int count;
            if (instruction->references & 2)
                count = static_cast<unsigned int>(ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer));
            else
                count = static_cast<unsigned int>(instruction->Operands()[1].integer);
            unsigned int word = RandomNext32(&g_TextRandomState);
            int input = Add(first, static_cast<int>(word % count));
            sprite = vm->spriteSelector(vm, input);
        }
        else
        {
            int first;
            if (instruction->references & 1)
                first = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[0].integer);
            else
                first = instruction->Operands()[0].integer;
            unsigned int count;
            if (instruction->references & 2)
                count = static_cast<unsigned int>(ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer));
            else
                count = static_cast<unsigned int>(instruction->Operands()[1].integer);
            unsigned int word = RandomNext32(&g_TextRandomState);
            sprite = Add(first, static_cast<int>(word % count));
        }
        SceneAnimationFileView *file;
        if (sprite >= 0)
            file = vm->file;
        else
        {
            file = static_cast<SceneAnimationFileView *>(g_AsciiScene->transitionFile);
            sprite = 0x108;
        }
        file->BindSprite(opaque, sprite);
        vm->spriteChangeTime = vm->time.current;
        vm->instruction = instruction->Next();
        goto Dispatch;
    }
    case 50:
    {
        vm->scale.x = static_cast<float>(Real(vm, instruction, 0));
        float y = static_cast<float>(Real(vm, instruction, 1));
        vm->flags |= 8;
        vm->scale.y = y;
        break;
    }
    case 106:
    {
        vm->secondaryScale.x = static_cast<float>(Real(vm, instruction, 0));
        float y = static_cast<float>(Real(vm, instruction, 1));
        vm->flags |= 0x10;
        vm->secondaryScale.y = y;
        break;
    }
    case 51:
        vm->color.bytes.alpha = static_cast<unsigned char>(Integer(vm, instruction, 0));
        break;
    case 52:
        vm->color.bytes.red = static_cast<unsigned char>(Integer(vm, instruction, 0));
        vm->color.bytes.green = static_cast<unsigned char>(Integer(vm, instruction, 1));
        vm->color.bytes.blue = static_cast<unsigned char>(Integer(vm, instruction, 2));
        break;
    case 77:
        vm->secondaryColor.bytes.alpha = static_cast<unsigned char>(Integer(vm, instruction, 0));
        break;
    case 76:
        vm->secondaryColor.bytes.red = static_cast<unsigned char>(Integer(vm, instruction, 0));
        vm->secondaryColor.bytes.green = static_cast<unsigned char>(Integer(vm, instruction, 1));
        vm->secondaryColor.bytes.blue = static_cast<unsigned char>(Integer(vm, instruction, 2));
        break;
    case 61:
        vm->flags = (vm->flags ^ 0x400) | 8;
        vm->scale.x = static_cast<float>(vm->scale.x * -1.0);
        break;
    case 62:
        vm->flags = (vm->flags ^ 0x800) | 8;
        vm->scale.y = static_cast<float>(vm->scale.y * -1.0);
        break;
    case 49:
    {
        vm->rotation.x = static_cast<float>(Real(vm, instruction, 0));
        vm->rotation.y = static_cast<float>(Real(vm, instruction, 1));
        float z = static_cast<float>(Real(vm, instruction, 2));
        vm->flags |= 4;
        vm->rotation.z = z;
        break;
    }
    case 53:
    {
        vm->angularVelocity.x = static_cast<float>(Real(vm, instruction, 0));
        vm->angularVelocity.y = static_cast<float>(Real(vm, instruction, 1));
        float z = static_cast<float>(Real(vm, instruction, 2));
        vm->flags |= 4;
        vm->angularVelocity.z = z;
        break;
    }
    case 54:
        vm->scaleVelocity.x = static_cast<float>(Real(vm, instruction, 0));
        vm->scaleVelocity.y = static_cast<float>(Real(vm, instruction, 1));
        break;
    case 55:
    {
        int duration = Integer(vm, instruction, 1);
        ConfigureAnimationAlphaTween(Tweens(vm), duration, 0,
            vm->color.bytes.alpha, instruction->Operands()[0].bytes[0]);
        break;
    }
    case 66:
        SetBits(vm->flags, 0xe0, instruction->Operands()[0].bits << 5);
        break;
    case 48:
    {
        // Resolve and narrow Z, Y, X into the local vector before publishing it.
        if (vm->flags & 0x200)
        {
            CameraVector position;
            position.z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
            position.y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
            position.x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
            vm->extraOffset = position;
        }
        else
        {
            CameraVector position;
            position.z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
            position.y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
            position.x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 0));
            vm->position = position;
        }
        break;
    }
    case 75:
        SubtractStageTimerFrames(&vm->time, Integer(vm, instruction, 0));
        break;
    case 72:
        vm->primaryFlags.eventActive = instruction->Operands()[0].bits;
        break;
    case 65:
        SetBits(vm->flags, 0x180000,
            static_cast<unsigned int>(instruction->Operands()[0].halves.low) << 19);
        SetBits(vm->flags, 0x600000,
            static_cast<unsigned int>(instruction->Operands()[0].halves.high) << 21);
        break;
    case 70:
        vm->uvVelocity.x = static_cast<float>(Real(vm, instruction, 0));
        break;
    case 71:
        vm->uvVelocity.y = static_cast<float>(Real(vm, instruction, 0));
        break;
    case 73:
        SetBits(vm->flags, 0x1000, instruction->Operands()[0].bits << 12);
        break;
    case 74:
        SetBits(vm->flags, 0x4000, instruction->Operands()[0].bits << 14);
        break;
    case 89:
        SetBits(vm->flags2, 2, instruction->Operands()[0].bits << 1);
        break;
    case 56:
    {
        vm->positionTween.duration = Integer(vm, instruction, 0);
        // The native defaults are two independent three-word copies.
        memcpy(&vm->positionTween.control1, &g_AnimationExternalVector, sizeof(CameraVector));
        memcpy(&vm->positionTween.control2, &g_AnimationExternalVector, sizeof(CameraVector));
        vm->positionTween.mode = instruction->Operands()[1].integer;
        vm->positionTween.initial = (vm->flags & 0x200) ? vm->extraOffset : vm->position;
        float z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 4));
        float y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 3));
        float x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        CameraVector target = {x, y, z};
        vm->positionTween.target = target;
        ResetVector(vm->positionTween);
        break;
    }
    case 100:
    {
        CameraVector controls[2];
        controls[0].x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        controls[0].y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        controls[0].z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 3));
        controls[1].x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 7));
        controls[1].y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 8));
        controls[1].z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 9));
        vm->positionTween.duration = Integer(vm, instruction, 0);
        vm->positionTween.control1 = controls[0];
        vm->positionTween.control2 = controls[1];
        vm->positionTween.mode = 8;
        vm->positionTween.initial = (vm->flags & 0x200) ? vm->extraOffset : vm->position;
        float z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 6));
        float y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 5));
        float x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 4));
        CameraVector target = {x, y, z};
        vm->positionTween.target = target;
        ResetVector(vm->positionTween);
        break;
    }
    case 57:
    {
        unsigned char initial[3] = {vm->color.bytes.blue, vm->color.bytes.green, vm->color.bytes.red};
        // Resolve full integer lanes in B/G/R order before packing the target.
        int blue = Integer(vm, instruction, 4);
        int green = Integer(vm, instruction, 3);
        int red = Integer(vm, instruction, 2);
        unsigned char target[3] = {static_cast<unsigned char>(blue),
            static_cast<unsigned char>(green), static_cast<unsigned char>(red)};
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationColorTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0], initial, target);
        break;
    }
    case 58:
    {
        unsigned char target = static_cast<unsigned char>(Integer(vm, instruction, 2));
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationAlphaTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0],
            vm->color.bytes.alpha, target);
        break;
    }
    case 78:
    {
        unsigned char initial[3] = {vm->secondaryColor.bytes.blue, vm->secondaryColor.bytes.green,
            vm->secondaryColor.bytes.red};
        int blue = Integer(vm, instruction, 4);
        int green = Integer(vm, instruction, 3);
        int red = Integer(vm, instruction, 2);
        unsigned char target[3] = {static_cast<unsigned char>(blue),
            static_cast<unsigned char>(green), static_cast<unsigned char>(red)};
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationSecondaryColorTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0], initial, target);
        break;
    }
    case 79:
    {
        unsigned char target = static_cast<unsigned char>(Integer(vm, instruction, 2));
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationSecondaryAlphaTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0],
            vm->secondaryColor.bytes.alpha, target);
        break;
    }
    case 59:
    {
        float z = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 4));
        float y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 3));
        float x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        // The native rotation target is captured before the duration read.
        CameraVector target = {x, y, z};
        vm->rotationTween.duration = Integer(vm, instruction, 0);
        memcpy(&vm->rotationTween.control1, &g_AnimationExternalVector, sizeof(CameraVector));
        memcpy(&vm->rotationTween.control2, &g_AnimationExternalVector, sizeof(CameraVector));
        vm->rotationTween.mode = instruction->Operands()[1].integer;
        vm->rotationTween.initial = vm->rotation;
        vm->rotationTween.target = target;
        ResetVector(vm->rotationTween);
        vm->flags |= 4;
        break;
    }
    case 60:
    {
        float y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 3));
        float x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        AnimationFloatPair target(x, y);
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationScaleTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0], &vm->scale, &target);
        vm->flags |= 8;
        break;
    }
    case 107:
    {
        float y = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 3));
        float x = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        AnimationFloatPair target(x, y);
        int duration = Integer(vm, instruction, 0);
        ConfigureAnimationSecondaryScaleTween(Tweens(vm), duration, instruction->Operands()[1].bytes[0],
            &vm->secondaryScale, &target);
        vm->flags |= 0x10;
        break;
    }
    case 93:
    {
        float target = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        vm->uVelocityTween.duration = Integer(vm, instruction, 0);
        vm->uVelocityTween.control1 = vm->uVelocityTween.control2 = 0.0f;
        vm->uVelocityTween.initial = vm->uvVelocity.x;
        vm->uVelocityTween.mode = instruction->Operands()[1].integer;
        vm->uVelocityTween.target = target;
        ResetScalar(vm->uVelocityTween);
        break;
    }
    case 94:
    {
        float target = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        vm->vVelocityTween.duration = Integer(vm, instruction, 0);
        vm->vVelocityTween.control1 = vm->vVelocityTween.control2 = 0.0f;
        vm->vVelocityTween.mode = instruction->Operands()[1].integer;
        vm->vVelocityTween.initial = vm->uvVelocity.y;
        vm->vVelocityTween.target = target;
        ResetScalar(vm->vVelocityTween);
        break;
    }
    case 67:
        vm->primaryFlags.generatedMode = instruction->Operands()[0].bits;
        if (vm->primaryFlags.generatedMode != 10)
            goto AdvanceInstruction;
        CreateGeneratedAnimation(reinterpret_cast<GeneratedAnimationVmView *>(vm));
        vm->instruction = instruction->Next();
        goto Dispatch;
    case 83:
    {
        const CameraVector oldOffset = vm->offset;
        // Preserve the raw float payloads, including signed zero and NaNs.
        vm->offset.x = 0.0f;
        memcpy(&vm->position.x, &oldOffset.x, sizeof(oldOffset.x));
        vm->offset.y = 0.0f;
        memcpy(&vm->position.y, &oldOffset.y, sizeof(oldOffset.y));
        vm->offset.z = 0.0f;
        memcpy(&vm->position.z, &oldOffset.z, sizeof(oldOffset.z));
        break;
    }
    case 84:
    {
        SetGeneratedMode(vm, 9);
        unsigned int count = static_cast<unsigned int>(Integer(vm, instruction, 0));
        vm->generated = malloc(count * (2u * sizeof(RenderVertex)));
        break;
    }
    case 101:
    {
        SetGeneratedMode(vm, 13);
        unsigned int count = static_cast<unsigned int>(Integer(vm, instruction, 0));
        vm->generated = malloc(count * (2u * sizeof(RenderVertex)));
        break;
    }
    case 98:
    {
        CameraVector corners[4];
        BuildAnimationQuadForMode(opaque, corners);
        SetAnimationUv(&vm->uvCorners[0], &corners[0]);
        SetAnimationUv(&vm->uvCorners[1], &corners[1]);
        SetAnimationUv(&vm->uvCorners[2], &corners[2]);
        SetAnimationUv(&vm->uvCorners[3], &corners[3]);
        break;
    }
    case 99:
        vm->secondaryFlags.frameUv = static_cast<unsigned int>(Integer(vm, instruction, 0));
        break;
    case 103:
        SetGeneratedMode(vm, 14);
        vm->width = static_cast<float>(Real(vm, instruction, 0));
        vm->height = static_cast<float>(Real(vm, instruction, 1));
        break;
    case 108:
        SetGeneratedMode(vm, 18);
        vm->width = static_cast<float>(Real(vm, instruction, 0));
        vm->height = static_cast<float>(Real(vm, instruction, 1));
        break;
    case 109:
        SetGeneratedMode(vm, 19);
        vm->width = static_cast<float>(Real(vm, instruction, 0));
        vm->height = static_cast<float>(Real(vm, instruction, 1));
        break;
    case 110:
        SetGeneratedMode(vm, 20);
        vm->width = static_cast<float>(Real(vm, instruction, 0));
        vm->height = static_cast<float>(Real(vm, instruction, 1));
        break;
    case 104:
    {
        SetGeneratedMode(vm, 15);
        const float narrowed = static_cast<float>(Real(vm, instruction, 0));
        // Keep this width capture separate before joining the count read.
        memcpy(&vm->width, &narrowed, sizeof(narrowed));
        goto SetCount;
    }
    case 105:
        SetGeneratedMode(vm, 16);
        width = static_cast<float>(Real(vm, instruction, 0));
        vm->width = width;
    SetCount:
        vm->integers[0] = Integer(vm, instruction, 1);
        break;
    // Arithmetic and value services.
    case 6:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = right;
        break;
    }
    case 7:
    {
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = right;
        break;
    }
    case 18:
    {
        int left;
        if (instruction->references & 2)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            left = instruction->Operands()[1].integer;
        int right;
        if (instruction->references & 4)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[2].integer);
        else
            right = instruction->Operands()[2].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Add(left, right);
        break;
    }
    case 19:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        float *destination = RealTarget(vm, instruction);
        *destination = right + left;
        break;
    }
    case 20:
    {
        int left;
        if (instruction->references & 2)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            left = instruction->Operands()[1].integer;
        int right;
        if (instruction->references & 4)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[2].integer);
        else
            right = instruction->Operands()[2].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Subtract(left, right);
        break;
    }
    case 21:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        float *destination = RealTarget(vm, instruction);
        *destination = left - right;
        break;
    }
    case 22:
    {
        int left;
        if (instruction->references & 2)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            left = instruction->Operands()[1].integer;
        int right;
        if (instruction->references & 4)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[2].integer);
        else
            right = instruction->Operands()[2].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Multiply(left, right);
        break;
    }
    case 23:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        float *destination = RealTarget(vm, instruction);
        *destination = right * left;
        break;
    }
    case 24:
    {
        int left;
        if (instruction->references & 2)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            left = instruction->Operands()[1].integer;
        int right;
        if (instruction->references & 4)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[2].integer);
        else
            right = instruction->Operands()[2].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = left / right;
        break;
    }
    case 25:
    {
        float left = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 2));
        float *destination = RealTarget(vm, instruction);
        *destination = left / right;
        break;
    }
    case 26:
    {
        int left;
        if (instruction->references & 2)
            left = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            left = instruction->Operands()[1].integer;
        int right;
        if (instruction->references & 4)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[2].integer);
        else
            right = instruction->Operands()[2].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = left % right;
        break;
    }
    case 27:
    {
        float right = static_cast<float>(Real(vm, instruction, 2));
        float left = static_cast<float>(Real(vm, instruction, 1));
        scalarResult = static_cast<float>(fmod(static_cast<double>(left), static_cast<double>(right)));
        goto StoreScalarResult;
    }
    case 8:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Add(*destination, right);
        break;
    }
    case 9:
    {
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = right + *destination;
        break;
    }
    case 10:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Subtract(*destination, right);
        break;
    }
    case 11:
    {
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = *destination - right;
        break;
    }
    case 12:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = Multiply(*destination, right);
        break;
    }
    case 13:
    {
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = right * *destination;
        break;
    }
    case 14:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = *destination / right;
        break;
    }
    case 15:
    {
        float right = static_cast<float>(ReadCapturedFloatOperand(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = *destination / right;
        break;
    }
    case 16:
    {
        int right;
        if (instruction->references & 2)
            right = ReadAnimationIntArgument(Arguments(vm), instruction->Operands()[1].integer);
        else
            right = instruction->Operands()[1].integer;
        int *destination = IntegerTarget(vm, instruction);
        *destination = *destination % right;
        break;
    }
    case 17:
    {
        float right = static_cast<float>(Real(vm, instruction, 1));
        float left = static_cast<float>(Real(vm, instruction, 0));
        scalarResult = static_cast<float>(fmod(static_cast<double>(left), static_cast<double>(right)));
        realDestination = &instruction->Operands()[0].real;
        if (instruction->references & 1) goto ResolveScalarDestination;
        *realDestination = scalarResult;
        break;
    }
    case 40:
    {
        unsigned int result;
        if (vm->flags2 & 1)
        {
            unsigned int maximum = static_cast<unsigned int>(Integer(vm, instruction, 1));
            result = maximum ? RandomNext32(&g_PrimaryRandomState) % maximum : 0;
        }
        else
        {
            unsigned int maximum = static_cast<unsigned int>(Integer(vm, instruction, 1));
            result = maximum ? RandomNext32(&g_TextRandomState) % maximum : 0;
        }
        *IntegerTarget(vm, instruction) = static_cast<int>(result);
        break;
    }
    case 41:
    {
        float maximum;
        RandomStateView *random;
        if (vm->flags2 & 1)
        {
            maximum = static_cast<float>(Real(vm, instruction, 1));
            random = &g_PrimaryRandomState;
        }
        else
        {
            maximum = static_cast<float>(Real(vm, instruction, 1));
            random = &g_TextRandomState;
        }
        float result = AnimationRandomRange(random, maximum);
        float *destination = &instruction->Operands()[0].real;
        if (instruction->references & 1)
            destination = AnimationFloatDestination(Arguments(vm), destination);
        *destination = result;
        vm->instruction = instruction->Next();
        goto Dispatch;
    }
    case 42:
    {
        float input = static_cast<float>(Real(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = SecondaryScriptSine(input);
        break;
    }
    case 43:
    {
        float input = static_cast<float>(Real(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = SecondaryScriptCosine(input);
        break;
    }
    case 44:
    {
        float input = static_cast<float>(Real(vm, instruction, 1));
        float *destination = RealTarget(vm, instruction);
        *destination = CameraTangent(input);
        break;
    }
    case 45:
    {
        float input = static_cast<float>(Real(vm, instruction, 1));
        scalarResult = static_cast<float>(acos(static_cast<double>(input)));
        goto StoreScalarResult;
    }
    case 46:
    {
        float input = static_cast<float>(Real(vm, instruction, 1));
        scalarResult = static_cast<float>(atan(static_cast<double>(input)));
    }
    StoreScalarResult:
        realDestination = &instruction->Operands()[0].real;
        if (instruction->references & 1)
        {
        ResolveScalarDestination:
            realDestination = AnimationFloatDestination(Arguments(vm), realDestination);
        }
        *realDestination = scalarResult;
        break;
    case 47:
    {
        float input = static_cast<float>(Real(vm, instruction, 0));
        float *destination = RealTarget(vm, instruction);
        *destination = AddAngles(input, 0.0f);
        break;
    }
    case 85:
        SetBits(vm->flags, 0x40000000, static_cast<unsigned int>(instruction->Operands()[0].bytes[0]) << 30);
        break;
    case 68:
        vm->layer = instruction->Operands()[0].bytes[0];
        break;
    case 80:
        SetBits(vm->flags, 0x10000, static_cast<unsigned int>(instruction->Operands()[0].bytes[0]) << 16);
        break;
    case 82:
        SetBits(vm->flags, 0x20000000, static_cast<unsigned int>(instruction->Operands()[0].bytes[0]) << 29);
        break;
    case 87:
        vm->secondaryFlags.primaryRandom = instruction->Operands()[0].bytes[0];
        break;
    default:
        break;
    }
AdvanceInstruction:
    vm->instruction = instruction->Next();
    goto Dispatch;
ConditionalJump:
    SetStageTimer(&vm->time, instruction->Operands()[3].integer);
    vm->instruction = reinterpret_cast<Instruction *>(vm->scriptStart + instruction->Operands()[2].integer);
    goto Dispatch;
HandleEvent:
    {
        Instruction *fallback = NULL;
        Instruction *marker = reinterpret_cast<Instruction *>(vm->scriptStart);
        for (;; marker = marker->Next())
        {
            if (marker->opcode == 64 && marker->Operands()[0].integer == event) break;
            if (marker->opcode == -1) break;
            if (marker->opcode == 64 && marker->Operands()[0].integer == -1) fallback = marker;
        }
        vm->flags &= ~0x2000u;
        vm->event = 0;
        if (marker->opcode != 64)
        {
            if (!fallback) goto RewindAfterEvent;
            marker = fallback;
        }
        vm->savedTime = vm->time;
        vm->savedInstruction = vm->instruction;
        SetStageTimer(&vm->time, marker->time);
        vm->instruction = marker->Next();
        vm->flags |= 1;
        goto Dispatch;
    }
RewindAfterEvent:
    AddStageTimerOffset(&vm->time, -1.0f);
FrameUpdate:
    {
        if (vm->angularVelocity.x != 0.0f)
        {
            float delta = vm->angularVelocity.x * g_AnimationTimeScale;
            vm->rotation.x = AddAngles(vm->rotation.x, delta);
            vm->flags |= 4;
        }
        if (vm->angularVelocity.y != 0.0f)
        {
            float delta = vm->angularVelocity.y * g_AnimationTimeScale;
            // Retain the returned angle until the flag update and final float store.
            double angle = AddAngles(vm->rotation.y, delta);
            vm->flags |= 4;
            vm->rotation.y = angle;
        }
        if (vm->angularVelocity.z != 0.0f)
        {
            float delta = vm->angularVelocity.z * g_AnimationTimeScale;
            double angle = AddAngles(vm->rotation.z, delta);
            vm->flags |= 4;
            vm->rotation.z = angle;
        }
        if (vm->scaleVelocity.y != 0.0f)
        {
            // The native product stays wide until the final scale addition.
            double delta = static_cast<double>(vm->scaleVelocity.y) * g_AnimationTimeScale;
            vm->flags |= 8;
            vm->scale.y = static_cast<float>(delta + vm->scale.y);
        }
        if (vm->scaleVelocity.x != 0.0f)
        {
            double delta = static_cast<double>(vm->scaleVelocity.x) * g_AnimationTimeScale;
            vm->flags |= 0xc;
            vm->scale.x = static_cast<float>(delta + vm->scale.x);
        }
        vm->uvOffset.x = vm->uvVelocity.x * g_AnimationTimeScale + vm->uvOffset.x;
        if (vm->uvOffset.x >= 1.0f) vm->uvOffset.x -= 1.0f;
        else if (vm->uvOffset.x < 0.0f) vm->uvOffset.x += 1.0f;
        vm->uvOffset.y = vm->uvVelocity.y * g_AnimationTimeScale + vm->uvOffset.y;
        // The native upper-bound test is ordered: unordered values do not wrap.
        if (vm->uvOffset.y >= 1.0f) vm->uvOffset.y -= 1.0f;
        else if (vm->uvOffset.y < 0.0f) vm->uvOffset.y += 1.0f;
        if (vm->flags & 0x4000)
        {
            AnimationVmExecutionGlobals &globals =
                *reinterpret_cast<AnimationVmExecutionGlobals *>(&g_MainRuntime);
            vm->offset.x += globals.additiveOffset.x;
            vm->offset.y += globals.additiveOffset.y;
            vm->offset.z += globals.additiveOffset.z;
        }
        if (vm->flags2 & 0x10)
        {
            CameraVector corners[4];
            BuildAnimationQuadForMode(opaque, corners);
            FrameUv(vm->uvCorners[0], corners[0]);
            FrameUv(vm->uvCorners[1], corners[1]);
            FrameUv(vm->uvCorners[2], corners[2]);
            FrameUv(vm->uvCorners[3], corners[3]);
        }
        if (vm->positionTween.duration)
        {
            if (vm->flags & 0x200) vm->extraOffset = StepStageVectorTween(&vm->positionTween);
            else vm->position = StepStageVectorTween(&vm->positionTween);
        }
        if (vm->colorTween.duration)
        {
            AnimationIntVector color = StepAnimationIntVectorTween(&vm->colorTween);
            vm->color.bytes.red = static_cast<unsigned char>(color.z);
            vm->color.bytes.green = static_cast<unsigned char>(color.y);
            vm->color.bytes.blue = static_cast<unsigned char>(color.x);
        }
        if (vm->alphaTween.duration)
            vm->color.bytes.alpha = static_cast<unsigned char>(StepAnimationIntScalarTween(&vm->alphaTween));
        if (vm->scaleTween.duration)
        {
            vm->scale = StepAnimationFloatPairTween(&vm->scaleTween);
            vm->flags |= 8;
        }
        if (vm->secondaryScaleTween.duration)
        {
            vm->secondaryScale = StepAnimationFloatPairTween(&vm->secondaryScaleTween);
            vm->flags |= 0x10;
        }
        if (vm->rotationTween.duration)
        {
            vm->rotation = StepStageVectorTween(&vm->rotationTween);
            vm->flags |= 4;
        }
        if (vm->secondaryColorTween.duration)
        {
            AnimationIntVector color = StepAnimationIntVectorTween(&vm->secondaryColorTween);
            vm->secondaryColor.bytes.red = static_cast<unsigned char>(color.z);
            vm->secondaryColor.bytes.green = static_cast<unsigned char>(color.y);
            vm->secondaryColor.bytes.blue = static_cast<unsigned char>(color.x);
        }
        if (vm->secondaryAlphaTween.duration)
            vm->secondaryColor.bytes.alpha = static_cast<unsigned char>(StepAnimationIntScalarTween(&vm->secondaryAlphaTween));
        if (vm->uVelocityTween.duration) vm->uvVelocity.x = StepAnimationFloatScalarTween(&vm->uVelocityTween);
        if (vm->vVelocityTween.duration) vm->uvVelocity.y = StepAnimationFloatScalarTween(&vm->vVelocityTween);
        unsigned int mode = (vm->flags >> 23) & 31;
        if (mode == 9)
        {
            float angle = vm->rotation.z;
            int count = Subtract(vm->integers[0], 1);
            float divisor = static_cast<float>(count);
            float angleStep = static_cast<float>(6.2831854820251465 / divisor);
            float textureV = 0.0f;
            float textureStep = static_cast<float>(vm->integers[1]) / divisor;
            // Capture both live pointers before composing the child and parent positions.
            const Vm *parent = vm->parent;
            RenderVertex *vertex = static_cast<RenderVertex *>(vm->generated);
            CameraVector position = RibbonPosition(vm, parent);
            unsigned int color = (vm->flags & 0x10000) ? vm->secondaryColor.value : vm->color.value;
            if (count > 0)
            {
                float z = static_cast<float>(position.z + 0.0);
                do
                {
                    vertex[0].color = color;
                    vertex[0].rhw = 1.0f;
                    vertex[0].u = vm->uvCorners[0].x + vm->uvOffset.x;
                    vertex[0].v = textureV + vm->uvOffset.y;
                    float radius = static_cast<float>(vm->scale.x * 0.5 + vm->scale.y);
                    Polar(vertex[0], angle, radius);
                    vertex[0].x = position.x + vertex[0].x;
                    vertex[0].y += position.y;
                    vertex[0].z = z;
                    vertex[1].color = color;
                    vertex[1].rhw = 1.0f;
                    vertex[1].u = vm->uvCorners[1].x + vm->uvOffset.x;
                    vertex[1].v = textureV + vm->uvOffset.y;
                    radius = static_cast<float>(vm->scale.y - vm->scale.x * 0.5);
                    Polar(vertex[1], angle, radius);
                    vertex[1].x = position.x + vertex[1].x;
                    vertex[1].y += position.y;
                    vertex[1].z = z;
                    vertex += 2;
                    textureV += textureStep;
                    angle = AddAngles(angle, angleStep);
                } while (--count);
            }
            RenderVertex *first = static_cast<RenderVertex *>(vm->generated);
            vertex[0] = first[0];
            vertex[0].v = textureV + vm->uvOffset.y;
            first = static_cast<RenderVertex *>(vm->generated);
            vertex[1] = first[1];
            vertex[1].v = textureV + vm->uvOffset.y;
        }
        else if (mode == 13)
        {
            float angle = NormalizeAngle(static_cast<float>(vm->rotation.z - vm->rotation.x * 0.5));
            float divisor = static_cast<float>(Subtract(vm->integers[0], 1));
            float angleStep = vm->rotation.x / divisor;
            float textureV = 0.0f;
            float textureStep = static_cast<float>(vm->integers[1]) / divisor;
            const Vm *parent = vm->parent;
            RenderVertex *vertex = static_cast<RenderVertex *>(vm->generated);
            CameraVector position = RibbonPosition(vm, parent);
            unsigned int color = (vm->flags & 0x10000) ? vm->secondaryColor.value : vm->color.value;
            int count = vm->integers[0];
            if (count > 0)
            {
                float z = static_cast<float>(position.z + 0.0);
                do
                {
                    vertex[0].color = color;
                    vertex[0].rhw = 1.0f;
                    vertex[0].u = vm->uvCorners[0].x + vm->uvOffset.x;
                    vertex[0].v = textureV + vm->uvOffset.y;
                    float radius = static_cast<float>(vm->scale.x * 0.5 + vm->scale.y);
                    Polar(vertex[0], angle, radius);
                    vertex[0].x = position.x + vertex[0].x;
                    vertex[0].y += position.y;
                    vertex[0].z = z;
                    vertex[1].color = color;
                    vertex[1].rhw = 1.0f;
                    vertex[1].u = vm->uvCorners[1].x + vm->uvOffset.x;
                    vertex[1].v = textureV + vm->uvOffset.y;
                    radius = static_cast<float>(vm->scale.y - vm->scale.x * 0.5);
                    Polar(vertex[1], angle, radius);
                    vertex[1].x = position.x + vertex[1].x;
                    vertex[1].y += position.y;
                    vertex[1].z = z;
                    textureV += textureStep;
                    angle = AddAngles(angle, angleStep);
                    vertex += 2;
                } while (--count);
            }
        }
        if (vm->executionHook && vm->executionHook(vm)) goto StopExecution;
        int previous = vm->time.current;
        vm->time.previous = previous;
        if (*vm->time.scale > static_cast<double>(0.99f) && *vm->time.scale < 1.01f)
        {
            vm->time.current = Add(previous, 1);
            vm->time.fraction = static_cast<float>(vm->time.fraction + 1.0);
        }
        else
        {
            vm->time.fraction = *vm->time.scale + vm->time.fraction;
            vm->time.current = static_cast<int>(vm->time.fraction);
        }
        g_AnimationTimeScale = savedScale;
        return 0;
    }
}
