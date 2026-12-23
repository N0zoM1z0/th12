#include "SecondaryActorInstructionFields.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryActorLookup.hpp"
#include "SecondaryActorAnimation.hpp"
#include "SecondaryActorPosition.hpp"
#include "SecondaryActorPublicationOperands.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "SecondaryInstructionHosts.hpp"
#include "SecondaryInstructionRecords.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SecondaryScriptValues.hpp"
#include "SecondaryScriptInterpreter.hpp"
#include "SecondaryMasterCleanup.hpp"
#include "SecondaryMasterScheduling.hpp"
#include "SecondaryDropEmission.hpp"
#include "SecondaryMotion.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SessionActorEmission.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SessionDistortion.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionScore.hpp"
#include "SessionLaserFactory.hpp"
#include "LaserLineInitialization.hpp"
#include "LaserFamilyInitialization.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmEvents.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmTimers.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "ProjectedAnimation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"
#include <math.h>
#include <new>

// The phase slots are existing float-sized angle storage in a live actor.
// Unlike a heap allocation, placement into one of these members cannot fail.
struct ActorMeshPhaseStorage
{
    float &value;
    explicit ActorMeshPhaseStorage(float &slot) : value(slot) {}
};
inline void *operator new(size_t, ActorMeshPhaseStorage storage)
{
    float *slot = &storage.value;
    __assume(slot != 0);
    return slot;
}

namespace
{
// The opcode stores address individual bits in the observed actor flag word.
struct ActorInstructionFlagBits
{
    unsigned int lower18 : 18;
    unsigned int bit18 : 1;
    unsigned int middle7 : 7;
    unsigned int bit26 : 1;
    unsigned int bit27 : 1;
    unsigned int middle2 : 2;
    unsigned int bit30 : 1;
    unsigned int bit31 : 1;
};
typedef char ActorInstructionFlagBitsSize[(sizeof(ActorInstructionFlagBits) == 4) ? 1 : -1];

struct SessionActorEmissionControlAddressView
{
    unsigned char unknown000[0x4b0];
    SessionActorEmissionControl control;
};
typedef char SessionActorEmissionControlAddressOffset[
    (offsetof(SessionActorEmissionControlAddressView, control) == 0x4b0) ? 1 : -1];
struct SecondaryActorInstructionEmissionRecordView
{
    unsigned char unknown000[0x684];
    short columns, rows;
};
typedef char SecondaryActorInstructionEmissionRecordOffset[
    (offsetof(SecondaryActorInstructionEmissionRecordView, columns) == 0x684 &&
     offsetof(SecondaryActorInstructionEmissionRecordView, rows) == 0x686) ? 1 : -1];
struct SecondaryActorInstructionEmissionSpeedRecordView
{
    unsigned char unknown000[0x4a4];
    float speed, minimumSpeed;
};
typedef char SecondaryActorInstructionEmissionSpeedRecordOffset[
    (offsetof(SecondaryActorInstructionEmissionSpeedRecordView, speed) == 0x4a4 &&
     offsetof(SecondaryActorInstructionEmissionSpeedRecordView, minimumSpeed) == 0x4a8) ? 1 : -1];
// State-relative overlay: the first record begins at 0x48c, so adding
// index * 0x214 to the state base selects later unchecked record slots.
struct SecondaryActorInstructionEmissionBaseView
{
    unsigned char unknown000[0x48c];
    short descriptor, variant;
    CameraVector position;
    float angle, spread, speed, minimumSpeed, offsetRadius;
    SessionActorEmissionControl controls[18];
    float value1d4;
    unsigned char unknown1d8[0x0c];
    unsigned int value1e4, value1e8, value1ec, value1f0, value1f4;
    short columns, rows;
    unsigned short pattern, unknown1fe;
    unsigned int flags;
    int sound, followupSound, firstControl;
    unsigned int unknown210;
};
typedef char SecondaryActorInstructionEmissionBaseLayout[
    (offsetof(SecondaryActorInstructionEmissionBaseView, descriptor) == 0x48c &&
     offsetof(SecondaryActorInstructionEmissionBaseView, position) == 0x490 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, angle) == 0x49c &&
     offsetof(SecondaryActorInstructionEmissionBaseView, speed) == 0x4a4 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, minimumSpeed) == 0x4a8 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, offsetRadius) == 0x4ac &&
     offsetof(SecondaryActorInstructionEmissionBaseView, controls) == 0x4b0 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1d4) == 0x660 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1e4) == 0x670 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1e8) == 0x674 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1ec) == 0x678 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1f0) == 0x67c &&
     offsetof(SecondaryActorInstructionEmissionBaseView, value1f4) == 0x680 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, columns) == 0x684 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, flags) == 0x68c &&
     offsetof(SecondaryActorInstructionEmissionBaseView, sound) == 0x690 &&
     offsetof(SecondaryActorInstructionEmissionBaseView, followupSound) == 0x694 &&
     sizeof(SecondaryActorInstructionEmissionBaseView) == 0x6a0) ? 1 : -1];

// Animation slot position vectors begin at state+120h.
struct SecondaryActorInstructionPositionBankView
{
    unsigned char unknown000[offsetof(SecondaryActorConstructionState, unknown120)];
    CameraVector position;
};
typedef char SecondaryActorInstructionPositionBankLayout[
    offsetof(SecondaryActorInstructionPositionBankView, position) == 0x120 ? 1 : -1];

// The state-relative cursor preserves both physical vector-bank offsets.
struct SecondaryInstructionEmissionVectorView
{
    unsigned char unknown000[offsetof(SecondaryActorConstructionState, unknown152c)];
    SecondaryInstructionRecordVectors vectors;
};
typedef char SecondaryInstructionEmissionVectorLayout[
    (offsetof(SecondaryInstructionEmissionVectorView, vectors) == 0x152c) ? 1 : -1];

template<class T> __forceinline T &At(void *object, int offset)
{ return *reinterpret_cast<T *>(static_cast<unsigned char *>(object) + offset); }
__forceinline SecondaryInstructionSettings &Settings()
{ return *reinterpret_cast<SecondaryInstructionSettings *>(&g_SessionSettings); }
__forceinline SceneAnimationFileView *ActorFile(int index)
{ return reinterpret_cast<SceneAnimationFileView **>(&g_SecondaryMaster->actorFile)[index]; }
__forceinline SecondaryMotionView *Motion(SecondaryConstructionMotion *value)
{ return reinterpret_cast<SecondaryMotionView *>(value); }
__forceinline SecondaryActorInstructionEmissionBaseView &StateRelativeRecord(
    SecondaryActorConstructionState *self, int index)
{
    return *reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
        reinterpret_cast<unsigned char *>(self) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
}
__forceinline SessionActorEmissionRequest &Request(SecondaryActorConstructionState *self, int index)
{ return *reinterpret_cast<SessionActorEmissionRequest *>(&self->records[index]); }
__forceinline SessionActorEmissionRequest &RequestAtOffset(SecondaryActorConstructionState *self,
    unsigned int offset)
{
    return *reinterpret_cast<SessionActorEmissionRequest *>(
        reinterpret_cast<unsigned char *>(self) +
        offsetof(SecondaryActorConstructionState, records) + offset);
}
__forceinline SecondaryInstructionRecordVectors &RecordVectors(SecondaryActorConstructionState *self)
{ return *reinterpret_cast<SecondaryInstructionRecordVectors *>(self->unknown152c); }
__forceinline SceneAnimationVmView *Animation(unsigned int *id)
{ return reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(id)); }
__forceinline int Add(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) + b); }
__forceinline int Interpolate(int low, int high)
{
    int product = static_cast<int>((static_cast<unsigned int>(high) - low) *
        (static_cast<unsigned int>(Settings().rank) + 1024));
    return Add(product / 2048, low);
}
__forceinline void SetEmissionPosition(SecondaryActorConstructionState *self,
    int index, CameraVector &position)
{
    const SecondaryInstructionEmissionVectorView *selected =
        reinterpret_cast<const SecondaryInstructionEmissionVectorView *>(
            reinterpret_cast<const unsigned char *>(self) + static_cast<unsigned int>(index) * sizeof(CameraVector));
    const CameraVector &offset = selected->vectors.values[0];
    const CameraVector &origin = selected->vectors.values[SecondaryInstructionRecordVectorCount];
    if (origin.z > 0.8999999761581421)
    {
        CameraVector sum = {origin.x + offset.x, origin.y + offset.y,
            origin.z + offset.z};
        position = sum;
        position.z = 0.0f;
    }
    else
    {
        CameraVector sum = {self->world.position.x + offset.x,
            self->world.position.y + offset.y, self->world.position.z + offset.z};
        position = sum;
    }
}
// The laser paths load offset X once for both origins and accumulate from
// that value. The record emitter above uses a different operand order.
__forceinline void SetLaserEmissionPosition(SecondaryActorConstructionState *self,
    int index, CameraVector &position)
{
    const SecondaryInstructionEmissionVectorView *selected =
        reinterpret_cast<const SecondaryInstructionEmissionVectorView *>(
            reinterpret_cast<const unsigned char *>(self) + static_cast<unsigned int>(index) * sizeof(CameraVector));
    const CameraVector &offset = selected->vectors.values[0];
    const CameraVector &origin = selected->vectors.values[SecondaryInstructionRecordVectorCount];
    const double x = offset.x;
    if (origin.z > 0.8999999761581421)
    {
        CameraVector sum = {static_cast<float>(x + origin.x), offset.y + origin.y,
            offset.z + origin.z};
        position = sum;
        position.z = 0.0f;
    }
    else
    {
        CameraVector sum = {static_cast<float>(x + self->world.position.x),
            offset.y + self->world.position.y, offset.z + self->world.position.z};
        position = sum;
    }
}
__forceinline void PairTween(SecondaryConstructionPairTween *tween, int duration,
    int mode, const SecondaryMotionPair &initial, const SecondaryMotionPair &target)
{
    tween->duration = duration;
    memcpy(tween->control1, &g_ActorInstructionExternalPair, sizeof(tween->control1));
    memcpy(tween->control2, &g_ActorInstructionExternalPair, sizeof(tween->control2));
    tween->mode = mode;
    memcpy(tween->initial, &initial, sizeof(tween->initial));
    memcpy(tween->target, &target, sizeof(tween->target));
    ResetActorPairTweenTime(tween);
}
__forceinline void PairTweenWithExternalControls(SecondaryConstructionPairTween *tween,
    int duration, int mode, const SecondaryMotionPair &initial, const SecondaryMotionPair &target)
{
    tween->duration = duration;
    ResetActorPairControl1(tween);
    ResetActorPairControl2(tween);
    tween->mode = mode;
    memcpy(tween->initial, &initial, sizeof(tween->initial));
    memcpy(tween->target, &target, sizeof(tween->target));
    ResetActorPairTweenTime(tween);
}
// Creation and distortion share a base separate from the laser region.
// All three laser families start at the same address.
union ActorInstructionCreationScratch
{
    SecondaryActorCreationParameters parameters;
    char distortionName[128];
};
union ActorInstructionLaserScratch
{
    LaserLineInitialDataView line;
    LaserCurveInitialDataView curve;
    unsigned char storage[sizeof(ActorInstructionRecord208)];
};
struct ActorInstructionScratch
{
    ActorInstructionLaserScratch laser;
    ActorInstructionCreationScratch creation;
};
typedef char ActorInstructionScratchLayout[(
    sizeof(SecondaryActorCreationParameters) == 0x50 &&
    sizeof(ActorInstructionCreationScratch) == 0x80 &&
    sizeof(ActorInstructionLaserScratch) == 0x208 &&
    offsetof(ActorInstructionScratch, creation) == 0x208) ? 1 : -1];
__forceinline float ReflectAngle(float angle)
{
    return NormalizeAngle(static_cast<float>(1.5707963705062866 -
        NormalizeAngle(static_cast<float>(angle - 1.5707963705062866))));
}
// Preparation holds the animation publication lock until the common bind/publish tail.
__forceinline SceneAnimationVmView *PrepareActorPublication(SceneAnimationFileView *file,
    const CameraVector *position, bool relative)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 9;
    if (!position)
    {
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else if (relative)
    {
        vm->offset.x = static_cast<float>(position->x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(position->y + 16.0);
        vm->offset.z = position->z;
    }
    else vm->offset = *position;
    return vm;
}
__forceinline void ReleaseActorPublicationLock(bool locked)
{
    if (locked)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}
__forceinline AnimationVmId FinishActorPublication(SceneAnimationFileView *file,
    int script, SceneAnimationVmView *vm, bool back)
{
    file->BindScript(vm, script);
    AnimationVmId id = back ? PublishSceneVmPrimaryBack(vm) : PublishSceneVmPrimaryFront(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
__forceinline void BindAndPublishActorAnimation(SceneAnimationFileView *file, int script,
    const CameraVector *position, bool back, bool relative)
{
    SceneAnimationVmView *vm = PrepareActorPublication(file, position, relative);
    file->BindScript(vm, script);
    if (back) PublishSceneVmPrimaryBack(vm);
    else PublishSceneVmPrimaryFront(vm);
}
}

int SecondaryActorConstructionState::ExecuteInstruction()
{
    SecondaryInstruction *instruction = owner->current->instruction;
    short opcode = instruction->opcode;
    ActorInstructionScratch scratch;
    CameraVector objectPosition;
    // The emission selection cases share their final writes after resolving
    // the first value and choosing the second argument.
    SecondaryActorInstructionEmissionRecordView *selectedEmissionRecord;
    int secondArgument;
    int selectedCount;
    int selectedIndex;
    int selectedRank;
    switch (opcode)
    {
    case 265:
        if (g_SecondaryMaster->slot01c) break;
        // The guarded opcode enters the ordinary relative-creation body.
    case 256:
    case 280:
    {
        int word = Add(At<int>(instruction, 16), 4) / 4;
        SecondaryActorCreationParameters &parameters =
            *new (&scratch.creation.parameters) SecondaryActorCreationParameters;
        memset(&parameters, 0, sizeof(parameters));
        float x = world.position.x;
        if (!(flags & 0x2000000))
        {
            parameters.position.x = ResolveFloatArgument(1, At<float>(instruction, word * 4 + 16)) + x;
            float y = world.position.y;
            parameters.position.y = ResolveFloatArgument(2, At<float>(instruction, word * 4 + 20)) + y;
        }
        else
        {
            CameraVector input;
            input.x = ResolveFloatArgument(1, At<float>(instruction, word * 4 + 16)) + x;
            float y = world.position.y;
            input.y = ResolveFloatArgument(2, At<float>(instruction, word * 4 + 20)) + y;
            input.z = world.position.z;
            SelectActorInstructionCamera(&g_MainRuntime, 0);
            CameraView &camera = StageRuntime(&g_MainRuntime).cameras[0].view;
            D3DXVec3Project(&parameters.position, &input, &camera.viewport,
                &camera.projection, &camera.view, &At<D3DMATRIX>(&g_SessionSettings, 0x248));
            parameters.position.x = static_cast<float>(parameters.position.x - 224.0);
            parameters.position.y = static_cast<float>(parameters.position.y - 16.0);
            parameters.position.z = 0.0f;
        }
        parameters.counterValue = ResolveIntArgument(3, At<int>(instruction, word * 4 + 24));
        parameters.value1604 = ResolveIntArgument(4, At<int>(instruction, word * 4 + 28));
        parameters.primaryDrop = ResolveIntArgument(5, At<int>(instruction, word * 4 + 32));
        memcpy(parameters.values, unknown23c, sizeof(parameters.values));

        CreateSecondaryActor(reinterpret_cast<const char *>(instruction) + 20, &parameters);
        break;
    }
    case 266:
        if (g_SecondaryMaster->slot01c) break;
        // The guarded opcode enters the ordinary absolute-creation body.
    case 257:
    {
        int word = Add(At<int>(instruction, 16), 4) / 4;
        SecondaryActorCreationParameters &parameters =
            *new (&scratch.creation.parameters) SecondaryActorCreationParameters;
        memset(&parameters, 0, sizeof(parameters));
        parameters.position.x = ResolveFloatArgument(1, At<float>(instruction, word * 4 + 16));
        parameters.position.y = ResolveFloatArgument(2, At<float>(instruction, word * 4 + 20));
        parameters.counterValue = ResolveIntArgument(3, At<int>(instruction, word * 4 + 24));
        parameters.value1604 = ResolveIntArgument(4, At<int>(instruction, word * 4 + 28));
        parameters.primaryDrop = ResolveIntArgument(5, At<int>(instruction, word * 4 + 32));
        memcpy(parameters.values, unknown23c, sizeof(parameters.values));

        CreateSecondaryActor(reinterpret_cast<const char *>(instruction) + 20, &parameters);
        break;
    }
    case 271:
        if (g_SecondaryMaster->slot01c) break;
        // The guarded opcode enters the world-relative creation body.
    case 270:
    {
        int word = Add(At<int>(instruction, 16), 4) / 4;
        SecondaryActorCreationParameters &parameters =
            *new (&scratch.creation.parameters) SecondaryActorCreationParameters;
        memset(&parameters, 0, sizeof(parameters));
        parameters.position.x = static_cast<float>(ResolveFloatArgument(1,
            At<float>(instruction, word * 4 + 16)) + At<float>(&g_MainRuntime, 0x204));
        parameters.position.y = static_cast<float>(ResolveFloatArgument(2,
            At<float>(instruction, word * 4 + 20)) + At<float>(&g_MainRuntime, 0x208));
        parameters.position.z = ResolveFloatArgument(3, At<float>(instruction, word * 4 + 24));
        parameters.counterValue = ResolveIntArgument(4, At<int>(instruction, word * 4 + 28));
        parameters.value1604 = ResolveIntArgument(5, At<int>(instruction, word * 4 + 32));
        parameters.primaryDrop = ResolveIntArgument(6, At<int>(instruction, word * 4 + 36));
        memcpy(parameters.values, unknown23c, sizeof(parameters.values));
        parameters.flag25 |= 1;
        CreateSecondaryActor(reinterpret_cast<const char *>(instruction) + 20, &parameters);
        break;
    }
    case 267:
        if (g_SecondaryMaster->slot01c) break;
        // The guarded opcode enters the relative creation body with flag18.
    case 260:
    {
        int word = Add(At<int>(instruction, 16), 4) / 4;
        SecondaryActorCreationParameters &parameters =
            *new (&scratch.creation.parameters) SecondaryActorCreationParameters;
        memset(&parameters, 0, sizeof(parameters));
        float x = world.position.x;
        float first = ResolveFloatArgument(1, At<float>(instruction, word * 4 + 16));
        parameters.position.x = first + x;
        float y = world.position.y;
        float second = ResolveFloatArgument(2, At<float>(instruction, word * 4 + 20));
        parameters.position.y = second + y;
        parameters.counterValue = ResolveIntArgument(3, At<int>(instruction, word * 4 + 24));
        parameters.value1604 = ResolveIntArgument(4, At<int>(instruction, word * 4 + 28));
        parameters.primaryDrop = ResolveIntArgument(5, At<int>(instruction, word * 4 + 32));
        memcpy(parameters.values, unknown23c, sizeof(parameters.values));
        parameters.flag18 = 1;

        CreateSecondaryActor(reinterpret_cast<const char *>(instruction) + 20, &parameters);
        break;
    }
    case 268:
        if (g_SecondaryMaster->slot01c) break;
        // The guarded opcode enters the absolute creation body with flag18.
    case 261:
    {
        int word = Add(At<int>(instruction, 16), 4) / 4;
        SecondaryActorCreationParameters &parameters =
            *new (&scratch.creation.parameters) SecondaryActorCreationParameters;
        memset(&parameters, 0, sizeof(parameters));
        parameters.position.x = ResolveFloatArgument(1, At<float>(instruction, word * 4 + 16));
        parameters.position.y = ResolveFloatArgument(2, At<float>(instruction, word * 4 + 20));
        parameters.counterValue = ResolveIntArgument(3, At<int>(instruction, word * 4 + 24));
        parameters.value1604 = ResolveIntArgument(4, At<int>(instruction, word * 4 + 28));
        parameters.primaryDrop = ResolveIntArgument(5, At<int>(instruction, word * 4 + 32));
        memcpy(parameters.values, unknown23c, sizeof(parameters.values));
        parameters.flag18 = 1;

        CreateSecondaryActor(reinterpret_cast<const char *>(instruction) + 20, &parameters);
        break;
    }
    case 258: At<int>(this, 0x220) = ReadSecondaryIntArgument(owner->current, 0); break;
    case 324:
    {
        unsigned int value = ReadSecondaryIntArgument(owner->current, 0);
        reinterpret_cast<ActorInstructionFlagBits *>(&flags)->bit18 = value; break;
    }
    case 528:
    {
        unsigned int bit = ReadSecondaryIntArgument(owner->current, 0);
        g_SecondaryMaster->flags ^= (g_SecondaryMaster->flags ^ bit) & 1u;
        break;
    }
    case 452: enabled = ReadSecondaryIntArgument(owner->current, 0); break;
    case 453: unknown168c = ReadSecondaryIntArgument(owner->current, 0); break;
    case 535:
    {
        int amount = ReadSecondaryIntArgument(owner->current, 0);
        reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->AddRawScore(amount);
        PublishActorInstructionPopup(amount, &world.position, 0xffffffff); break;
    }
    case 259:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        int script = ReadSecondaryIntArgument(owner->current, 1);
        unsigned int *id = &animationIds[index];
        ReleaseSecondaryAnimation(*reinterpret_cast<const AnimationVmId *>(id));
        *id = 0;
        if (script < 0) break;
        script = ReadSecondaryIntArgument(owner->current, 1);
        *id = CreateActorAnimationVmId(ActorFile(At<int>(this, 0x220)), script,
            Add(enabled, 7)).value;
        if (index == 0)
        {
            At<int>(this, 0x228) = ReadSecondaryIntArgument(owner->current, 1);
            At<int>(this, 0x224) = At<int>(this, 0x220);
        }
        SceneAnimationVmView *vm = Animation(id);
        if (index == 0)
        {
            hitWidth = At<float>(vm, 0x5c) * At<float>(vm, 0x44);
            hitHeight = At<float>(vm, 0x58) * At<float>(vm, 0x40);
        }
        if (flags & 0x20) ClearSecondaryAnimationFlagBit1(id);
        break;
    }
    case 277:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        SceneAnimationVmView *vm = Animation(&animationIds[index]);
        if (vm)
        {
            At<float>(vm, 0x2c) = ReadSecondaryFloatArgument(owner->current, 1);
            vm->flags.value |= 4;
        }
        break;
    }
    case 278:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        SceneAnimationVmView *vm = Animation(&animationIds[index]);
        if (vm)
        {
            At<float>(vm, 0x40) = ReadSecondaryFloatArgument(owner->current, 1);
            vm->flags.value |= 8;
            At<float>(vm, 0x44) = ReadSecondaryFloatArgument(owner->current, 1);
            vm->flags.value |= 8;
        }
        break;
    }
    case 279:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        // The position bank is indexed relative to the actor state.
        float x = ReadSecondaryFloatArgument(owner->current, 1);
        At<float>(this, 0x120 + index * sizeof(CameraVector)) = x;
        SecondaryActorInstructionPositionBankView *record =
            reinterpret_cast<SecondaryActorInstructionPositionBankView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(CameraVector));
        record->position.y = ReadSecondaryFloatArgument(owner->current, 2);
        record->position.z = 0.0f;
        break;
    }
    case 281:
    {
        int value = ReadSecondaryIntArgument(owner->current, 1);
        int index = ReadSecondaryIntArgument(owner->current, 0); values1e0[index] = value; break;
    }
    case 454: PublishActorInstructionHostAnimation(); break;
    case 263:
        if (!(flags & 0x2000000))
        {
            int script, file;
            ReadPublicationOperands(this, script, file);
            BindAndPublishActorAnimation(ActorFile(file), script, &world.position, false, true);
            // The relative front path independently resamples the lock after publication.
            if (g_MainRuntime.flags & 0x8000)
            {
                LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
                --g_MainRuntime.criticalDepth[9];
            }
            break;
        }
        else
        {
            int script, file;
            ReadPublicationOperands(this, script, file);
            BindAndPublishActorAnimation(ActorFile(file), script, &world.position, false, false);
        }

    // Absolute front and relative back share the lock release after publication.
    unlockDetachedActorAnimation:
        ReleaseActorPublicationLock((g_MainRuntime.flags & 0x8000) != 0);
        break;
    case 272:
    {
        if (!(flags & 0x2000000))
        {
            int script, file;
            ReadPublicationOperands(this, script, file);
            BindAndPublishActorAnimation(ActorFile(file), script, &world.position, true, true);
            goto unlockDetachedActorAnimation;
        }
        else
        {
            int script, file;
            ReadPublicationOperands(this, script, file);
            ActorFile(file)->CreateVmId(script, &world.position, 9, 0);
        }
        break;
    }
    case 264:
    {
        int file = ReadSecondaryIntArgument(owner->current, 0);
        int script = ReadSecondaryIntArgument(owner->current, 1);
        CreateActorAnimationVmId(ActorFile(file), script, 9);
        break;
    }
    case 273:
    {
        const CameraVector *position = &world.position;
        int script;
        SceneAnimationFileView *file;
        SceneAnimationVmView *prepared;
        if (!(flags & 0x2000000))
        {
            script = ReadSecondaryIntArgument(owner->current, 1);
            file = ActorFile(ReadSecondaryIntArgument(owner->current, 0));
            prepared = PrepareActorPublication(file, position, true);
        }
        else
        {
            script = ReadSecondaryIntArgument(owner->current, 1);
            file = ActorFile(ReadSecondaryIntArgument(owner->current, 0));
            prepared = PrepareActorPublication(file, position, false);
        }
        unsigned int id = FinishActorPublication(file, script, prepared, false).value;
        SceneAnimationVmView *vm = Animation(&id);
        if (!(flags & 0x2000000))
            vm->offset = *CacheActorInstructionPosition(position);
        else
            vm->offset = *position;
        SecondaryVm *current = owner->current;
        float angle = ReadSecondaryFloatArgument(current, 2);
        At<float>(vm, 0x2c) = angle;
        vm->flags.value |= 4;
        break;
    }
    case 262:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        int script = ReadSecondaryIntArgument(owner->current, 1);
        unsigned int *id = &animationIds[index];
        ReleaseSecondaryAnimation(*reinterpret_cast<const AnimationVmId *>(id));
        *id = 0;
        *id = CreateActorAnimationVmId(ActorFile(At<int>(this, 0x220)), script, 8).value;
        SceneAnimationVmView *vm = Animation(id);
        if (index == 0)
        {
            hitWidth = At<float>(vm, 0x5c) * At<float>(vm, 0x44);
            hitHeight = At<float>(vm, 0x58) * At<float>(vm, 0x40);
        }
        if (flags & 0x20) ClearSecondaryAnimationFlagBit1(id);
        if (index == 0)
        {
            flags |= 0x80000;
            scriptBase = script;
            direction = 0;
            At<int>(this, 0x228) = script;
            At<int>(this, 0x224) = At<int>(this, 0x220);
        }
        break;
    }
    case 276:
        ReleaseSecondaryAnimation(*reinterpret_cast<const AnimationVmId *>(&animationIds[0])); animationIds[0] = 0;
        animationIds[0] = CreateActorAnimationVmId(ActorFile(At<int>(this, 0x220)), scriptBase, 8).value;
        flags &= ~0x80000u; direction = 0;
        At<int>(this, 0x228) = scriptBase; At<int>(this, 0x224) = At<int>(this, 0x220);
        break;
    case 269:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        unsigned int *id = &animationIds[index];
        ReleaseSecondaryAnimation(*reinterpret_cast<const AnimationVmId *>(id));
        *id = 0;
        int script = scriptBase + 5;
        *id = CreateActorAnimationVmId(ActorFile(At<int>(this, 0x220)), script, 8).value;
        SceneAnimationVmView *vm = Animation(id);
        if (index == 0)
        {
            hitWidth = At<float>(vm, 0x5c) * At<float>(vm, 0x44);
            hitHeight = At<float>(vm, 0x58) * At<float>(vm, 0x40);
        }
        if (flags & 0x20) ClearSecondaryAnimationFlagBit1(id);
        break;
    }
    case 274:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        unsigned int *id = &animationIds[index];
        ReleaseSecondaryAnimation(*reinterpret_cast<const AnimationVmId *>(id));
        *id = 0;
        int additional = ReadSecondaryIntArgument(owner->current, 1);
        int script = Add(Add(scriptBase, additional), 5);
        *id = CreateActorAnimationVmId(ActorFile(At<int>(this, 0x220)), script, 8).value;
        SceneAnimationVmView *vm = Animation(id);
        if (index == 0)
        {
            hitWidth = At<float>(vm, 0x5c) * At<float>(vm, 0x44);
            hitHeight = At<float>(vm, 0x58) * At<float>(vm, 0x40);
        }
        if (flags & 0x20) ClearSecondaryAnimationFlagBit1(id);
        break;
    }
    case 275:
    {
        int index = ReadSecondaryIntArgument(owner->current, 0);
        int event = ReadSecondaryIntArgument(owner->current, 1);
        SignalSecondaryAnimationEvent(*reinterpret_cast<const AnimationVmId *>(&animationIds[index]), event);
        break;
    }
    case 327:
    {
        local.position.x = offset.position.x + local.position.x;
        local.position.y = offset.position.y + local.position.y;
        local.position.z = offset.position.z + local.position.z;
        offset.position = g_AnimationExternalVector;
        offset.speed = 0.0f;
        local.speed = 0.0f;
        offset.velocity = g_AnimationExternalVector;
        local.velocity = g_AnimationExternalVector;
        // Retain the two observed flag-update passes on both motion records.
        volatile unsigned int &offsetFlags = offset.flags;
        volatile unsigned int &localFlags = local.flags;
        offsetFlags &= ~3u;
        localFlags &= ~3u;
        offsetFlags &= ~2u;
        localFlags &= ~2u;
        // Reset both Cartesian tweens and all three pairs of polar tweens.
        localTween.duration = 0;
        offsetTween.duration = 0;
        pairTweens[0].duration = 0;
        pairTweens[1].duration = 0;
        pairTweens[2].duration = 0;
        pairTweens[3].duration = 0;
        pairTweens[4].duration = 0;
        pairTweens[5].duration = 0;
        break;
    }
    case 300: case 302:
    {
        SecondaryConstructionMotion *motion = &local;
        if (instruction->opcode != 300)
            motion = &offset;
        float x = ReadSecondaryFloatArgument(owner->current, 0);
        float y = ReadSecondaryFloatArgument(owner->current, 1);
        if (x > -999999.0) motion->position.x = x;
        if (y > -999999.0) motion->position.y = y;
        motion->flags &= ~3u;
        CameraVector combinedPosition = {
            offset.position.x + local.position.x,
            offset.position.y + local.position.y,
            offset.position.z + local.position.z
        };
        world.position = combinedPosition;
        UpdateSecondaryActorPosition(this);
        break;
    }
    case 316: case 317:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 316 ? local : offset;
        float x = ReadSecondaryFloatArgument(owner->current, 0);
        float y = ReadSecondaryFloatArgument(owner->current, 1);
        float z = ReadSecondaryFloatArgument(owner->current, 2);
        motion.position.x = x + motion.position.x;
        motion.position.y = motion.position.y + y;
        motion.position.z = z + motion.position.z;
        UpdateSecondaryActorPosition(this); break;
    }
    case 301: case 303:
    {
        SecondaryConstructionMotion *motion;
        if (instruction->opcode == 301)
            motion = &local;
        else
            motion = &offset;
        SecondaryConstructionVectorTween *tween = &localTween;
        if (instruction->opcode != 301)
            tween = &offsetTween;
        float x = ReadSecondaryFloatArgument(owner->current, 2);
        float y = ReadSecondaryFloatArgument(owner->current, 3);
        int duration = ReadSecondaryIntArgument(owner->current, 0);
        if (duration <= 0)
        {
            tween->duration = 0;
            break;
        }
        tween->duration = ReadSecondaryIntArgument(owner->current, 0);
        memcpy(&tween->control1, &g_AnimationExternalVector, sizeof(tween->control1));
        memcpy(&tween->control2, &g_AnimationExternalVector, sizeof(tween->control2));
        tween->mode = ReadSecondaryIntArgument(owner->current, 1);
        memcpy(&tween->initial, &motion->position, sizeof(tween->initial));
        float targetY = y > -999999.0 ? y : motion->position.y;
        float targetX = x > -999999.0 ? x : motion->position.x;
        CameraVector target = {targetX, targetY, 0.0f};
        memcpy(&tween->target, &target, sizeof(target));
        ResetAnimationVectorTweenTime(reinterpret_cast<AnimationVectorTweenTimeView *>(tween));
        motion->flags &= ~3u;
        break;
    }
    case 325: case 326:
    {
        SecondaryConstructionMotion *motion;
        if (instruction->opcode == 325)
            motion = &local;
        else
            motion = &offset;
        SecondaryConstructionVectorTween *tween = &localTween;
        if (instruction->opcode != 325)
            tween = &offsetTween;
        float x = ReadSecondaryFloatArgument(owner->current, 3);
        float y = ReadSecondaryFloatArgument(owner->current, 4);
        CameraVector control1 = {
            ReadSecondaryFloatArgument(owner->current, 1),
            ReadSecondaryFloatArgument(owner->current, 2), 0.0f
        };
        CameraVector control2 = {
            ReadSecondaryFloatArgument(owner->current, 5),
            ReadSecondaryFloatArgument(owner->current, 6), 0.0f
        };
        tween->duration = ReadSecondaryIntArgument(owner->current, 0);
        tween->control1 = control1;
        tween->control2 = control2;
        tween->mode = 8;
        tween->initial = motion->position;
        float targetY = !(y > -999999.0) ? motion->position.y : y;
        float targetX = !(x > -999999.0) ? motion->position.x : x;
        CameraVector target = {targetX, targetY, 0.0f};
        tween->target = target;
        ResetAnimationVectorTweenTime(reinterpret_cast<AnimationVectorTweenTimeView *>(tween));
        motion->flags &= ~3u; break;
    }
    case 304: case 306: case 328: case 330:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 304 || instruction->opcode == 328 ? local : offset;
        float angle = ReadSecondaryFloatArgument(owner->current, 0);
        float speed = ReadSecondaryFloatArgument(owner->current, 1);
        if (angle > -999999.0)
        {
            if ((flags & 0x40000) && (instruction->opcode == 304 || instruction->opcode == 306))
                angle = ReflectAngle(angle);
            SetActorInstructionMotionAngle(Motion(&motion), angle);
        }
        if (speed > -999999.0) motion.speed = speed;
        motion.flags &= ~3u;
        break;
    }
    case 305: case 307: case 329: case 331:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 305 || instruction->opcode == 329 ? local : offset;
        SecondaryConstructionPairTween &tween = instruction->opcode == 305 || instruction->opcode == 329 ? pairTweens[0] : pairTweens[1];
        float angle = ReadSecondaryFloatArgument(owner->current, 2);
        float speed = ReadSecondaryFloatArgument(owner->current, 3);
        int duration = ReadSecondaryIntArgument(owner->current, 0);
        if (duration <= 0)
        {
            tween.duration = 0;
            break;
        }
        int mode = ReadSecondaryIntArgument(owner->current, 1);
        tween.mode = mode;
        float targetAngle, targetSpeed;
        if (mode != 7)
        {
            if (angle > -999999.0)
            {
                if ((flags & 0x40000) && (instruction->opcode == 305 || instruction->opcode == 307))
                    targetAngle = ReflectAngle(angle);
                else targetAngle = angle;
            }
            else targetAngle = motion.angle;
            targetSpeed = speed > -999999.0 ? speed : motion.speed;
        }
        else
        {
            targetAngle = angle > -999999.0 ? angle : 0.0f;
            targetSpeed = speed > -999999.0 ? speed : 0.0f;
        }
        SecondaryMotionPair initial = {motion.angle, motion.speed};
        SecondaryMotionPair target = {targetAngle, targetSpeed};
        if (fabs(static_cast<float>(initial.x - target.x)) >= 3.1415927410125732)
        {
            if (initial.x > target.x) target.x = static_cast<float>(target.x + 6.2831854820251465);
            else initial.x = static_cast<float>(initial.x + 6.2831854820251465);
        }
        tween.duration = ReadSecondaryIntArgument(owner->current, 0);
        memcpy(tween.control1, &g_ActorInstructionExternalPair, sizeof(tween.control1));
        memcpy(tween.control2, &g_ActorInstructionExternalPair, sizeof(tween.control2));
        memcpy(tween.initial, &initial, sizeof(initial));
        memcpy(tween.target, &target, sizeof(target));
        ResetActorPairTweenTime(&tween); motion.flags &= ~3u;
        break;
    }
    case 308: case 310:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 308 ? local : offset;
        float angle = ReadSecondaryFloatArgument(owner->current, 0);
        float speed = ReadSecondaryFloatArgument(owner->current, 1);
        float radius = ReadSecondaryFloatArgument(owner->current, 2);
        float radial = ReadSecondaryFloatArgument(owner->current, 3);
        if (!(motion.flags & 1)) motion.velocity = motion.position;
        if (angle > -999999.0) SetActorInstructionMotionAngle(Motion(&motion), angle);
        if (speed > -999999.0) motion.speed = speed;
        if (radius > -999999.0) motion.radius = radius;
        if (radial > -999999.0) motion.radialVelocity = radial;
        motion.flags |= 1;
        RecomposeSecondaryMotion(Motion(&motion)); UpdateSecondaryActorPosition(this);
        break;
    }
    case 309: case 311:
    {
        SecondaryConstructionMotion *motion;
        if (instruction->opcode == 309)
            motion = &local;
        else
            motion = &offset;
        SecondaryConstructionPairTween *speedTween;
        if (instruction->opcode == 309)
            speedTween = &pairTweens[0];
        else
            speedTween = &pairTweens[1];
        SecondaryConstructionPairTween *radiusTween = &pairTweens[2];
        if (instruction->opcode != 309)
            radiusTween = &pairTweens[3];
        float speed = ReadSecondaryFloatArgument(owner->current, 2);
        float radius = ReadSecondaryFloatArgument(owner->current, 3);
        float radial = ReadSecondaryFloatArgument(owner->current, 4);
        float targetSpeed = speed > -999999.0 ? speed : motion->speed;
        SecondaryMotionPair speedTarget = {0.0f, targetSpeed};
        SecondaryMotionPair speedInitial = {0.0f, motion->speed};
        float targetRadial = radial > -999999.0 ? radial : motion->radialVelocity;
        float targetRadius = radius > -999999.0 ? radius : motion->radius;
        SecondaryMotionPair radiusTarget = {targetRadius, targetRadial};
        SecondaryMotionPair radiusInitial = {motion->radius, motion->radialVelocity};
        int duration = ReadSecondaryIntArgument(owner->current, 0);
        int mode = ReadSecondaryIntArgument(owner->current, 1);
        if (duration <= 0)
        {
            speedTween->duration = 0;
            radiusTween->duration = 0;
        }
        else
        {
            PairTween(speedTween, duration, mode, speedInitial, speedTarget);
            PairTween(radiusTween, duration, mode, radiusInitial, radiusTarget);
            motion->flags |= 1;
            RecomposeSecondaryMotion(Motion(motion)); UpdateSecondaryActorPosition(this);
        }
        break;
    }
    case 318: case 319:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 318 ? local : offset;
        float x = ReadSecondaryFloatArgument(owner->current, 0);
        float y = ReadSecondaryFloatArgument(owner->current, 1);
        if (x > -999999.0) motion.velocity.x = x;
        if (y > -999999.0) motion.velocity.y = y;
        RecomposeSecondaryMotion(Motion(&motion)); UpdateSecondaryActorPosition(this);
        // Native falls through into the 320/322 arm, re-reading all arguments.
    }
    case 320: case 322:
    {
        SecondaryConstructionMotion &motion = instruction->opcode == 320 ? local : offset;
        float angle = ReadSecondaryFloatArgument(owner->current, 0);
        float speed = ReadSecondaryFloatArgument(owner->current, 1);
        float radius = ReadSecondaryFloatArgument(owner->current, 2);
        float radial = ReadSecondaryFloatArgument(owner->current, 3);
        float tilt = ReadSecondaryFloatArgument(owner->current, 4);
        float ratio = ReadSecondaryFloatArgument(owner->current, 5);
        if (!(motion.flags & 1)) motion.velocity = motion.position;
        if (angle > -999999.0) SetActorInstructionMotionAngle(Motion(&motion), angle);
        if (speed > -999999.0) motion.speed = speed;
        if (radius > -999999.0) motion.radius = radius;
        if (radial > -999999.0) motion.radialVelocity = radial;
        if (tilt > -999999.0) SetSecondaryMotionTilt(Motion(&motion), tilt);
        if (ratio > -999999.0) motion.ellipseRatio = ratio;
        motion.flags |= 3;
        RecomposeSecondaryMotion(Motion(&motion)); UpdateSecondaryActorPosition(this);
        break;
    }
    case 321: case 323:
    {
        SecondaryConstructionMotion *motion = &local;
        if (!(instruction->opcode == 321)) motion = &offset;
        SecondaryConstructionPairTween *speedTween;
        if (instruction->opcode == 321) speedTween = &pairTweens[0];
        else speedTween = &pairTweens[1];
        SecondaryConstructionPairTween *radiusTween;
        if (instruction->opcode == 321) radiusTween = &pairTweens[2];
        else radiusTween = &pairTweens[3];
        SecondaryConstructionPairTween *tiltTween;
        if (instruction->opcode == 321) tiltTween = &pairTweens[4];
        else tiltTween = &pairTweens[5];
        float speed = ReadSecondaryFloatArgument(owner->current, 2);
        float radius = ReadSecondaryFloatArgument(owner->current, 3);
        float radial = ReadSecondaryFloatArgument(owner->current, 4);
        float tilt = ReadSecondaryFloatArgument(owner->current, 5);
        float ratio = ReadSecondaryFloatArgument(owner->current, 6);
        float targetSpeed = speed > -999999.0 ? speed : motion->speed;
        SecondaryMotionPair speedTarget = {0.0f, targetSpeed};
        SecondaryMotionPair speedInitial = {0.0f, motion->speed};
        float targetRadial = radial > -999999.0 ? radial : motion->radialVelocity;
        float targetRadius = radius > -999999.0 ? radius : motion->radius;
        SecondaryMotionPair radiusTarget = {targetRadius, targetRadial};
        SecondaryMotionPair radiusInitial = {motion->radius, motion->radialVelocity};
        float targetRatio = ratio > -999999.0 ? ratio : motion->ellipseRatio;
        float targetTilt = tilt > -999999.0 ? tilt : motion->tilt;
        SecondaryMotionPair tiltTarget = {targetTilt, targetRatio};
        SecondaryMotionPair tiltInitial = {motion->tilt, motion->ellipseRatio};
        int duration = ReadIntArgument(0);
        int mode = ReadIntArgument(1);
        if (duration <= 0)
        {
            speedTween->duration = 0;
            radiusTween->duration = 0;
            tiltTween->duration = 0;
        }
        else
        {
            PairTweenWithExternalControls(speedTween, duration, mode, speedInitial, speedTarget);
            PairTweenWithExternalControls(radiusTween, duration, mode, radiusInitial, radiusTarget);
            PairTweenWithExternalControls(tiltTween, duration, mode, tiltInitial, tiltTarget);
            motion->flags |= 3; motion->velocity = motion->position;
            RecomposeSecondaryMotion(Motion(motion)); UpdateSecondaryActorPosition(this);
        }
        break;
    }
    case 314: local.position = At<CameraVector>(g_SecondaryMaster->slot01c, 0x1074); break;
    case 315: offset.position = At<CameraVector>(g_SecondaryMaster->slot01c, 0x1074); break;
    case 404:
        flags |= 0x10000;
        boundX = ReadSecondaryFloatArgument(owner->current, 0);
        boundY = ReadSecondaryFloatArgument(owner->current, 1);
        boundWidth = ReadSecondaryFloatArgument(owner->current, 2);
        boundHeight = ReadSecondaryFloatArgument(owner->current, 3); break;
    case 405: flags &= ~0x10000u; break;
    case 426:
    {
        double distance = ReadSecondaryFloatArgument(owner->current, 0);
        At<float>(this, 0x16c8) = static_cast<float>(distance * distance); break;
    }
    case 312: case 313:
    {
        SecondaryConstructionMotion *motion;
        if (instruction->opcode == 312)
            motion = &local;
        else
            motion = &offset;
        SecondaryConstructionPairTween *tween = &pairTweens[0];
        if (instruction->opcode != 312)
            tween = &pairTweens[1];
        float angle;
        double half = boundWidth * 0.25;
        if (world.position.x < boundX - half)
            angle = static_cast<float>(ActorInstructionRandomAngle() / 3.0);
        else if (world.position.x > boundX + half)
            angle = NormalizeAngle(static_cast<float>(ActorInstructionRandomAngle() / 3.0 + 3.1415927410125732));
        else if (world.position.x < At<float>(g_SecondaryActorReferences, 0x97c))
        {
            angle = static_cast<float>(ActorInstructionRandomAngle() * 0.25);
            if (RandomNext16(&g_TextRandomState) % 3 == 0)
                angle = static_cast<float>(angle + 3.1415927410125732);
        }
        else
        {
            angle = static_cast<float>(ActorInstructionRandomAngle() * 0.25);
            if (RandomNext16(&g_TextRandomState) % 3 != 0)
                angle = static_cast<float>(angle + 3.1415927410125732);
        }
        half = boundHeight * 0.25;
        if (world.position.y < boundY - half) angle = static_cast<float>(fabs(angle));
        else if (world.position.y > boundY + half) angle = -static_cast<float>(fabs(angle));
        if (fabs(static_cast<float>(angle + 1.5707963705062866)) < 0.05000000074505806)
        {
            if (angle < -1.5707963705062866)
                angle = -1.6207963228225708f;
            else
                angle = -1.5207964181900024f;
        }
        else if (fabs(static_cast<float>(angle - 1.5707963705062866)) < 0.05)
        {
            if (angle < 1.5707963705062866)
                angle = 1.5207964181900024f;
            else
                angle = 1.6207963228225708f;
        }
        tween->mode = ReadIntArgument(1);
        SecondaryMotionPair target = {angle, 0.0f};
        SecondaryMotionPair initial;
        initial.x = angle;
        initial.y = ReadSecondaryFloatArgument(owner->current, 2);
        tween->duration = ReadIntArgument(0);
        ResetActorPairControl1(tween); ResetActorPairControl2(tween);
        memcpy(tween->initial, &initial, sizeof(initial));
        memcpy(tween->target, &target, sizeof(target));
        ResetActorPairTweenTime(tween); motion->flags &= ~3u;
        break;
    }
    case 427:
    {
        float value = ReadSecondaryFloatArgument(owner->current, 1);
        int base = counter.unknown004;
        int integer = ReadIntArgument(2);
        SetActorInstructionHostPair(ReadIntArgument(0), integer,
            static_cast<float>(static_cast<double>(value) / base));
        break;
    }
    case 529: hook1768 = g_SecondaryInstructionUpdateHooks[ReadIntArgument(0)]; break;
    case 530: hook176c = g_SecondaryInstructionDamageHooks[ReadIntArgument(0)]; break;
    case 531: hook1770 = g_SecondaryInstructionContactHooks[ReadIntArgument(0)]; break;
    case 534: (this->*g_SecondaryInstructionUpdateHooks[ReadIntArgument(0)])(); break;
    case 400:
        extentX = ReadSecondaryFloatArgument(owner->current, 0);
        extentY = ReadSecondaryFloatArgument(owner->current, 1); break;
    case 401:
        extentZ = ReadSecondaryFloatArgument(owner->current, 0);
        unknown0dc = ReadSecondaryFloatArgument(owner->current, 1); break;
    case 402:
    {
        unsigned int value = ReadIntArgument(0); flags |= value;
        if (flags & 0x20)
            for (int i = 0; i != 16; ++i) ClearSecondaryAnimationFlagBit1(&animationIds[i]);
        break;
    }
    case 403:
    {
        unsigned int value = ReadIntArgument(0); flags &= ~value;
        if (!(flags & 0x20))
            for (int i = 0; i != 16; ++i) SetSecondaryAnimationFlagBit1(&animationIds[i]);
        break;
    }
    case 406: memset(reinterpret_cast<unsigned char *>(this) + 0x1624, 0, 0x4c); break;
    case 407:
    {
        int index = ReadIntArgument(0); int value = ReadIntArgument(1);
        At<int>(this, 0x1620 + index * 4) = value; break;
    }
    case 408:
    {
        float height = ReadSecondaryFloatArgument(owner->current, 1);
        effect.width = ReadSecondaryFloatArgument(owner->current, 0);
        effect.height = height; break;
    }
    case 409:
        EmitSecondaryDrops(reinterpret_cast<SecondaryDropDistributionView *>(&effect), &world.position); break;
    case 410: effect.id = ReadIntArgument(0); break;
    case 411:
    {
        int value = ReadIntArgument(0);
        counter.value = value;
        counter.unknown004 = value;
        if (flags & 0x400000)
        {
            SetActorInstructionHostPair(0, 0, 0.0f); SetActorInstructionHostPair(1, 0, 0.0f);
            SetActorInstructionHostPair(2, 0, 0.0f); SetActorInstructionHostPair(3, 0, 0.0f);
        }
        counter.unknown008 = counter.value;
        if (flags & 0x400000) flags |= 0x20000000;
        counter.scaled = static_cast<int>(static_cast<unsigned int>(counter.value) * 7);
        break;
    }
    case 412:
    {
        int slot = ReadIntArgument(0); SetSecondaryHostFlag03C(0);
        if (slot < 0)
        {
            if (flags & 0x400000) (&g_SecondaryMaster->slot01c)[index] = 0;
            flags &= ~0x400000u;
        }
        else
        {
            flags |= 0x400000;
            (&g_SecondaryMaster->slot01c)[slot] = reinterpret_cast<SecondaryActorDeleteView *>(owner);
            index = slot;
        }
        break;
    }
    case 415: SetStageTimer(&timer1690, ReadIntArgument(0)); break;
    case 441: SetStageTimer(&timer16a4, ReadIntArgument(0)); break;
    case 451: RequestSecondaryActorsByScriptCleanup(ReadIntArgument(0)); break;
    case 435:
        switch (Settings().difficulty)
        {
        case 0:
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(1);
            break;
        }
        case 1:
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(2);
            break;
        }
        case 2:
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(3);
            break;
        }
        case 3:
        case 4:
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(4);
            break;
        }
        default:
            break;
        }
        break;
    case 436:
        switch (Settings().difficulty)
        {
        case 0:
        {
            float value = ReadSecondaryFloatArgument(owner->current, 1);
            *SecondaryFloatDestination(owner->current, 0) = value;
            break;
        }
        case 1:
        {
            float value = ReadSecondaryFloatArgument(owner->current, 2);
            *SecondaryFloatDestination(owner->current, 0) = value;
            break;
        }
        case 2:
        {
            float value = ReadSecondaryFloatArgument(owner->current, 3);
            *SecondaryFloatDestination(owner->current, 0) = value;
            break;
        }
        case 3:
        case 4:
        {
            float value = ReadSecondaryFloatArgument(owner->current, 4);
            *SecondaryFloatDestination(owner->current, 0) = value;
            break;
        }
        }
        break;
    case 500:
    {
        int index = ReadIntArgument(0);
        SecondaryActorInstructionEmissionBaseView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
        memset(&record->descriptor, 0, sizeof(SessionActorEmissionRequest));
        record->columns = 1; record->angle = 0.0f; record->rows = 1;
        record->speed = 2.0f; record->sound = 22; record->followupSound = 40;
        record->flags = 0x83;
        SecondaryInstructionEmissionVectorView *vectors =
            reinterpret_cast<SecondaryInstructionEmissionVectorView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(CameraVector));
        vectors->vectors.values[0].x = 0.0f;
        RecordVectors(this).values[index].y = 0.0f;
        vectors->vectors.values[SecondaryInstructionRecordVectorCount].x = 0.0f;
        RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].y = 0.0f;
        vectors->vectors.values[SecondaryInstructionRecordVectorCount].z = 0.0f;
        break;
    }
    case 511:
    {
        int destination = ReadIntArgument(0), source = ReadIntArgument(1);
        memcpy(&Request(this, destination), &Request(this, source), sizeof(SessionActorEmissionRequest));
        RecordVectors(this).values[destination] = RecordVectors(this).values[source];
        RecordVectors(this).values[SecondaryInstructionRecordVectorCount + destination] = RecordVectors(this).values[SecondaryInstructionRecordVectorCount + source]; break;
    }
    case 501:
    {
        int index = ReadIntArgument(0);
        SecondaryActorInstructionEmissionBaseView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
        SetEmissionPosition(this, index, record->position);
        reinterpret_cast<SessionActorEmissionHostFields *>(g_SecondaryActorFiles)->minimumDistanceSquared = At<float>(this, 0x16c8);
        EmitSessionActorRecords(reinterpret_cast<SessionActorEmissionRequest *>(&record->descriptor));
        reinterpret_cast<SessionActorEmissionHostFields *>(g_SecondaryActorFiles)->minimumDistanceSquared = 0.0f;
        break;
    }
    case 502:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.descriptor = static_cast<short>(ReadIntArgument(1));
        request.variant = static_cast<short>(ReadIntArgument(2)); break;
    }
    case 503:
    {
        int index = ReadIntArgument(0);
        RecordVectors(this).values[index].x = ReadSecondaryFloatArgument(owner->current, 1);
        RecordVectors(this).values[index].y = ReadSecondaryFloatArgument(owner->current, 2); break;
    }
    case 523:
    {
        int index = ReadIntArgument(0);
        float angle = ReadSecondaryFloatArgument(owner->current, 1);
        float radius = ReadSecondaryFloatArgument(owner->current, 2);
        ActorInstructionPair value;
        value.SetPolar(angle, radius);
        RecordVectors(this).values[index].x = value.x; RecordVectors(this).values[index].y = value.y; break;
    }
    case 524:
    {
        SessionActorEmissionRequest &request = Request(this, ReadIntArgument(0));
        request.offsetRadius = ReadSecondaryFloatArgument(owner->current, 1); break;
    }
    case 525:
    {
        int index = ReadIntArgument(0);
        RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].x = ReadSecondaryFloatArgument(owner->current, 1);
        RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].y = ReadSecondaryFloatArgument(owner->current, 2);
        if (RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].x < -990.0)
            RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].z = 0.0f;
        else
            RecordVectors(this).values[SecondaryInstructionRecordVectorCount + index].z = 1.0f;
        break;
    }
    case 504:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.angle = ReadSecondaryFloatArgument(owner->current, 1);
        request.spread = ReadSecondaryFloatArgument(owner->current, 2);
        break;
    }
    case 505:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.speed = ReadSecondaryFloatArgument(owner->current, 1);
        request.minimumSpeed = ReadSecondaryFloatArgument(owner->current, 2);
        break;
    }
    case 506:
        selectedIndex = ReadIntArgument(0);
        selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
            reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
    readFirstEmissionCount:
        selectedCount = ReadIntArgument(1);
        secondArgument = 2;
    writeEmissionCounts:
        selectedEmissionRecord->columns = static_cast<short>(selectedCount);
        selectedEmissionRecord->rows = static_cast<short>(ReadIntArgument(secondArgument));
        break;
    case 521:
    {
        int index = ReadIntArgument(0);
        int difficulty = Settings().difficulty;
        int argument;
        if (difficulty == 0)
            argument = difficulty + 1;
        else if (difficulty == 1)
            argument = difficulty + 1;
        else
        {
            argument = 3;
            if (difficulty != 2) argument = 4;
        }
        volatile float value = ReadSecondaryFloatArgument(owner->current, argument);
        SecondaryActorInstructionEmissionSpeedRecordView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionSpeedRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
        record->speed = value;
        difficulty = Settings().difficulty;
        if (difficulty == 0)
            argument = difficulty + 5;
        else if (difficulty == 1)
            argument = difficulty + 5;
        else
        {
            argument = 7;
            if (difficulty != 2) argument = 8;
        }
        value = ReadSecondaryFloatArgument(owner->current, argument);
        record->minimumSpeed = value;
        break;
    }
    case 522:
    {
        int index = ReadIntArgument(0);
        int difficulty = Settings().difficulty;
        int argument;
        if (difficulty == 0)
            argument = difficulty + 1;
        else if (difficulty == 1)
            argument = difficulty + 1;
        else
        {
            argument = 3;
            if (difficulty != 2) argument = 4;
        }
        unsigned short columns = static_cast<unsigned short>(ReadIntArgument(argument));
        SecondaryActorInstructionEmissionBaseView &record = StateRelativeRecord(this, index);
        record.columns = static_cast<short>(columns);
        // The row selector reads the live difficulty after writing columns.
        difficulty = Settings().difficulty;
        if (difficulty == 0)
            argument = difficulty + 5;
        else if (difficulty == 1)
            argument = difficulty + 5;
        else
        {
            argument = 7;
            if (difficulty != 2) argument = 8;
        }
        unsigned short rows = static_cast<unsigned short>(ReadIntArgument(argument));
        record.rows = static_cast<short>(rows);
        break;
    }
    case 514:
    {
        const int index = ReadIntArgument(0);
        const int rank = Settings().rank;
        const unsigned int offset = static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord);
        SecondaryActorInstructionEmissionSpeedRecordView *record = reinterpret_cast<SecondaryActorInstructionEmissionSpeedRecordView *>(
            reinterpret_cast<unsigned char *>(this) + offset);
        if (rank >= 512)
        {
            record->speed = ReadFloatArgument(5);
            record->minimumSpeed = ReadFloatArgument(6);
        }
        else if (rank >= -512)
        {
            record->speed = ReadFloatArgument(3);
            record->minimumSpeed = ReadFloatArgument(4);
        }
        else
        {
            record->speed = ReadFloatArgument(1);
            record->minimumSpeed = ReadFloatArgument(2);
        }
        break;
    }
    case 515:
    {
        const int index = ReadIntArgument(0);
        const int rank = Settings().rank;
        const unsigned int offset = static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord);
        SecondaryActorInstructionEmissionSpeedRecordView *record = reinterpret_cast<SecondaryActorInstructionEmissionSpeedRecordView *>(
            reinterpret_cast<unsigned char *>(this) + offset);
        if (rank >= 600)
        {
            record->speed = ReadFloatArgument(9);
            record->minimumSpeed = ReadFloatArgument(10);
        }
        else if (rank >= 200)
        {
            record->speed = ReadFloatArgument(7);
            record->minimumSpeed = ReadFloatArgument(8);
        }
        else if (rank >= -200)
        {
            record->speed = ReadFloatArgument(5);
            record->minimumSpeed = ReadFloatArgument(6);
        }
        else if (rank >= -600)
        {
            record->speed = ReadFloatArgument(3);
            record->minimumSpeed = ReadFloatArgument(4);
        }
        else
        {
            record->speed = ReadFloatArgument(1);
            record->minimumSpeed = ReadFloatArgument(2);
        }
        break;
    }
    case 516:
    {
        int index = ReadIntArgument(0);
        float speedLow = ReadFloatArgument(1), minimumLow = ReadFloatArgument(2);
        float speedHigh = ReadFloatArgument(3), minimumHigh = ReadFloatArgument(4);
        SecondaryActorInstructionEmissionSpeedRecordView *request =
            reinterpret_cast<SecondaryActorInstructionEmissionSpeedRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
        request->speed = static_cast<float>((static_cast<double>(speedHigh) - speedLow) *
            (static_cast<double>(Settings().rank) + 1024.0) * 0.00048828125 + speedLow);
        request->minimumSpeed = static_cast<float>((static_cast<double>(minimumHigh) - minimumLow) *
            (static_cast<double>(Settings().rank) + 1024.0) * 0.00048828125 + minimumLow);
        break;
    }
    case 517:
        selectedIndex = ReadIntArgument(0);
        selectedRank = Settings().rank;
        if (selectedRank >= 512)
        {
            selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
            selectedCount = ReadIntArgument(5);
            secondArgument = 6;
            goto writeEmissionCounts;
        }
        selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
            reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
        if (selectedRank < -512)
            goto readFirstEmissionCount;
        selectedCount = ReadIntArgument(3);
        secondArgument = 4;
        goto writeEmissionCounts;
    case 518:
        selectedIndex = ReadIntArgument(0);
        selectedRank = Settings().rank;
        if (selectedRank >= 600)
        {
            selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
            selectedCount = ReadIntArgument(9);
            secondArgument = 10;
            goto writeEmissionCounts;
        }
        if (selectedRank >= 200)
        {
            selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
            selectedCount = ReadIntArgument(7);
            secondArgument = 8;
            goto writeEmissionCounts;
        }
        if (selectedRank >= -200)
        {
            selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
            selectedCount = ReadIntArgument(5);
            secondArgument = 6;
            goto writeEmissionCounts;
        }
        selectedEmissionRecord = reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
            reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(selectedIndex) * sizeof(SecondaryConstructionRecord));
        if (selectedRank >= -600)
        {
            selectedCount = ReadIntArgument(3);
            secondArgument = 4;
            goto writeEmissionCounts;
        }
        goto readFirstEmissionCount;
    case 519:
    {
        int index = ReadIntArgument(0);
        int columnsLow = ReadIntArgument(1), rowsLow = ReadIntArgument(2);
        int columnsHigh = ReadIntArgument(3), rowsHigh = ReadIntArgument(4);
        SecondaryActorInstructionEmissionRecordView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionRecordView *>(
                reinterpret_cast<unsigned char *>(this) + static_cast<unsigned int>(index) * sizeof(SecondaryConstructionRecord));
        record->columns = static_cast<short>(Interpolate(columnsLow, columnsHigh));
        record->rows = static_cast<short>(Interpolate(rowsLow, rowsHigh)); break;
    }
    case 507:
    {
        SessionActorEmissionRequest &request = Request(this, ReadIntArgument(0));
        request.pattern = static_cast<unsigned short>(ReadIntArgument(1)); break;
    }
    case 508:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.sound = ReadIntArgument(1); request.followupSound = ReadIntArgument(2); break;
    }
    case 509:
    {
        int index = ReadIntArgument(0), command = ReadIntArgument(1);
        unsigned int recordOffset = static_cast<unsigned int>(index) *
            static_cast<unsigned int>(sizeof(SecondaryConstructionRecord));
        unsigned int controlOffset = static_cast<unsigned int>(command) *
            static_cast<unsigned int>(sizeof(SessionActorEmissionControl));
        SessionActorEmissionControlAddressView *controlAddress =
            reinterpret_cast<SessionActorEmissionControlAddressView *>(
                reinterpret_cast<unsigned char *>(this) + controlOffset + recordOffset);
        controlAddress->control.concurrent = ReadIntArgument(2);
        controlAddress->control.type = ReadIntArgument(3);
        controlAddress->control.values[2].integer = ReadIntArgument(4);
        controlAddress->control.values[3].integer = ReadIntArgument(5);
        float firstValue = ReadFloatArgument(6);
        float *firstDestination = reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) +
            (static_cast<unsigned int>(command) * 3 + 0x96) * 8 + recordOffset);
        *firstDestination = firstValue;
        float secondValue = ReadFloatArgument(7);
        controlAddress->control.values[1].real = secondValue;
        break;
    }
    case 600:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.position.x = ReadFloatArgument(1); request.position.y = ReadFloatArgument(2);
        request.position.z = ReadFloatArgument(3); request.value1d4 = ReadFloatArgument(4); break;
    }
    case 601:
    {
        SecondaryActorInstructionEmissionBaseView &request = StateRelativeRecord(this, ReadIntArgument(0));
        request.value1e4 = ReadIntArgument(1); request.value1e8 = ReadIntArgument(2);
        request.value1ec = ReadIntArgument(3); request.value1f0 = ReadIntArgument(4);
        request.value1f4 = ReadIntArgument(5); break;
    }
    case 414:
    {
        int limit = ReadIntArgument(2);
        int value = ReadIntArgument(1);
        int slot = ReadIntArgument(0);
        SecondaryActorConstructionView *actor = owner;
        actor->state.slots[slot].lifeThreshold = value;
        if (value >= 0) SetSecondaryActorThresholdScripts(actor, slot, limit,
            reinterpret_cast<const char *>(instruction) + 32);
        break;
    }
    case 421:
    {
        int slot = ReadIntArgument(0);
        owner->state.slots[slot].frameScript = reinterpret_cast<const char *>(instruction) + 24;
        break;
    }
    case 510: MarkSessionActorRecordsInRectangle(1); TransitionSessionObjects(1, 0); break;
    case 416: QueuePositionedSound(ReadIntArgument(0), world.position.x); break;
    case 417:
    {
        int value2 = ReadIntArgument(2), value1 = ReadIntArgument(1), duration = ReadIntArgument(0);
        CreateStageTransition(1, duration, value1, value2, 0, 70); break;
    }
    case 418:
        SelectSessionRetainedAnimation(ReadIntArgument(0));
        MarkSessionActorRecordsInRectangle(0); TransitionSessionObjects(0, 0);
        RequestSecondaryMasterActorCleanup(); break;
    case 425: RequestSecondaryMasterActorCleanup(); break;
    case 419:
        if (static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations &&
            ReadActorInstructionRetentionValue() == 0) return -1;
        break;
    case 420: if (g_SecondaryMaster->slot01c) return -1; break;
    case 422: case 428: case 437: case 438: case 439:
    {
        char *name = scratch.creation.distortionName;
        int length = At<int>(instruction, 28);
        const unsigned char *encoded = reinterpret_cast<const unsigned char *>(instruction) + 32;
        unsigned char key = 0x77, step = 7;
        for (int i = 0; i < length; ++i)
        {
            name[i] = encoded[i] ^ key;
            key = static_cast<unsigned char>(key + step);
            step = static_cast<unsigned char>(step + 16);
        }
        int selected = ReadSecondaryIntArgument(owner->current, 0);
        switch (static_cast<int>(instruction->opcode))
        {
        case 437: selected = Add(selected, Settings().difficulty); break;
        case 438: selected = Add(Add(selected, Settings().difficulty), -1); break;
        case 439: selected = Add(Add(selected, Settings().difficulty), -2); break;
        }
        ReadSecondaryIntArgument(owner->current, 2);
        int duration = ReadSecondaryIntArgument(owner->current, 1);
        StartSessionDistortion(selected, name, duration);
        counter.flags |= 1;
        counter.scaled = static_cast<int>(static_cast<unsigned int>(counter.value) * 7);
        SetStageTimer(&frame, 0); break;
    }
    case 413: SetStageTimer(&frame, 0); break;
    case 423: EndSessionDistortion(); counter.flags &= ~1u; break;
    case 442: At<unsigned int>(g_StageDistortionGate, 0x7c) |= 8; break;
    case 443: ReleaseActorInstructionDistortion(); break;
    case 444:
    {
        unsigned int value = ReadIntArgument(0);
        reinterpret_cast<ActorInstructionFlagBits *>(&flags)->bit26 = value; break;
    }
    case 602:
    {
        LaserLineInitialDataView &settings = *new (&scratch.laser.line) LaserLineInitialDataView;
        memset(&settings, 0, sizeof(settings));
        int index = ReadIntArgument(0);
        unsigned int offset = static_cast<unsigned int>(index) *
            static_cast<unsigned int>(sizeof(SecondaryConstructionRecord));
        SecondaryActorInstructionEmissionBaseView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
                reinterpret_cast<unsigned char *>(this) + offset);
        memcpy(reinterpret_cast<unsigned char *>(&settings) + 0x30,
            record->controls, sizeof(record->controls));
        SetLaserEmissionPosition(this, index, settings.position);
        settings.descriptor = record->descriptor; settings.variant = record->variant;
        settings.angle = NormalizeAngle(record->angle);
        settings.speed = record->speed;
        settings.sound = record->sound; settings.followupSound = record->followupSound;
        settings.flags |= 1;
        settings.length = record->position.x; settings.value010 = record->position.y;
        settings.value018 = record->position.z; settings.value01c = record->value1d4;
        settings.offsetDistance = record->offsetRadius;
        reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(0); break;
    }
    case 603:
    {
        ActorInstructionRecord208 *recordSettings =
            reinterpret_cast<ActorInstructionRecord208 *>(scratch.laser.storage);
        new (recordSettings) ActorInstructionRecord208;
        int index = ReadIntArgument(0);
        unsigned int offset = static_cast<unsigned int>(index) *
            static_cast<unsigned int>(sizeof(SecondaryConstructionRecord));
        SecondaryActorInstructionEmissionBaseView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
                reinterpret_cast<unsigned char *>(this) + offset);
        memcpy(recordSettings->controls, record->controls, sizeof(recordSettings->controls));
        SetLaserEmissionPosition(this, index, recordSettings->position);
        recordSettings->descriptor = record->descriptor;
        recordSettings->variant = record->variant;
        recordSettings->angle = NormalizeAngle(record->angle);
        recordSettings->value034 = record->value1e8;
        recordSettings->speed = record->speed;
        recordSettings->value030 = record->value1e4;
        recordSettings->value038 = record->value1ec;
        recordSettings->requestPositionX = record->position.x;
        recordSettings->requestPositionY = record->position.y;
        recordSettings->value03c = record->value1f0;
        recordSettings->value028 = record->value1d4;
        recordSettings->sound = record->sound;
        recordSettings->offsetRadius = record->offsetRadius;
        recordSettings->flags = record->value1f4 | 2;
        recordSettings->followupSound = record->followupSound;
        recordSettings->argument1 = ReadIntArgument(1);
        reinterpret_cast<const SessionLaserFactorySettingsView *>(recordSettings)->CreateSessionLaser(1); break;
    }
    case 611:
    {
        LaserCurveInitialDataView &settings = *new (&scratch.laser.curve) LaserCurveInitialDataView;
        memset(&settings, 0, sizeof(settings));
        int index = ReadIntArgument(0);
        unsigned int offset = static_cast<unsigned int>(index) *
            static_cast<unsigned int>(sizeof(SecondaryConstructionRecord));
        SecondaryActorInstructionEmissionBaseView *record =
            reinterpret_cast<SecondaryActorInstructionEmissionBaseView *>(
                reinterpret_cast<unsigned char *>(this) + offset);
        memcpy(reinterpret_cast<unsigned char *>(&settings) + 0x28,
            record->controls, sizeof(record->controls));
        SetLaserEmissionPosition(this, index, settings.position);
        settings.descriptor = record->descriptor; settings.variant = record->variant;
        settings.angle = NormalizeAngle(record->angle);
        settings.nodeCount = record->value1e4;
        settings.speed = record->speed; settings.sound = record->sound;
        settings.followupSound = record->followupSound; settings.value010 = record->value1d4;
        settings.flags |= 1; settings.offsetDistance = record->offsetRadius;
        reinterpret_cast<const SessionLaserFactorySettingsView *>(&settings)->CreateSessionLaser(2); break;
    }
    case 610:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        while (object)
        {
            reinterpret_cast<LaserDataInf *>(object)->Transition(0, 0);
            object->id = 0;
            object = FindSessionInstructionObject(ReadIntArgument(0));
        }
        break;
    }
    case 604:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object)
        {
            objectPosition.x = ReadFloatArgument(1);
            objectPosition.y = ReadFloatArgument(2);
            objectPosition.z = 0.0f;
            At<CameraVector>(object, 0x50) = objectPosition;
        }
        break;
    }
    case 605:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object)
        {
            objectPosition.x = ReadFloatArgument(1);
            objectPosition.y = ReadFloatArgument(2);
            objectPosition.z = 0.0f;
            object->SetVector(&objectPosition);
        }
        break;
    }
    case 606:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object) At<float>(object, 0x74) = ReadFloatArgument(1);
        break;
    }
    case 607:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object) At<float>(object, 0x70) = ReadFloatArgument(1);
        break;
    }
    case 608:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object) At<float>(object, 0x68) = ReadFloatArgument(1);
        break;
    }
    case 609:
    {
        SessionInstructionObjectView *object = FindSessionInstructionObject(ReadIntArgument(0));
        if (object) At<float>(object, 0x470) = ReadFloatArgument(1);
        break;
    }
    case 512:
    {
        float radius = ReadFloatArgument(0);
        CleanupSessionActorRecordsInCircle(&world.position, radius, 1, 0);
        ApplyAreaToSessionObjects(&world.position, radius, 1, 1);
        break;
    }
    case 513:
    {
        float radius = ReadFloatArgument(0);
        CleanupSessionActorRecordsInCircle(&world.position, radius, 0, 0);
        ApplyAreaToSessionObjects(&world.position, radius, 0, 1);
        break;
    }
    case 532:
    {
        float radius = ReadFloatArgument(0);
        CleanupSessionActorRecordsInCircle(&world.position, radius, 1, 1);
        ApplyAreaToSessionObjects(&world.position, radius, 1, 1);
        break;
    }
    case 533:
    {
        float radius = ReadFloatArgument(0);
        CleanupSessionActorRecordsInCircle(&world.position, radius, 0, 1);
        ApplyAreaToSessionObjects(&world.position, radius, 0, 1);
        break;
    }
    case 424:
        SetActorInstructionSetting(reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings), ReadIntArgument(0));
        break;
    case 429:
    {
        int rank = Settings().rank;
        if (rank >= 512)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(2);
        }
        else if (rank >= -512)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(0);
        }
        else
        {
            // Both lower bands read argument zero. The original retains the
            // lower threshold comparison and merges the two write paths.
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(0);
        }
        break;
    }
    case 430:
    {
        int rank = Settings().rank;
        if (rank >= 600)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(4);
        }
        else if (rank >= 200)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(3);
        }
        else if (rank >= -200)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(2);
        }
        else if (rank >= -400)
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(1);
        }
        else
        {
            float *destination = FloatDestination(0);
            *destination = ReadFloatArgument(0);
        }
        break;
    }
    case 431:
    {
        float low = ReadFloatArgument(1), high = ReadFloatArgument(2);
        float value = static_cast<float>((static_cast<double>(Settings().rank) + 1024.0) *
            (static_cast<double>(high) - low) * 0.00048828125 + low);
        *FloatDestination(0) = value; break;
    }
    case 432:
    {
        int rank = Settings().rank;
        if (rank >= 512)
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(2);
        }
        else
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(0);
        }
        break;
    }
    case 433:
    {
        int rank = Settings().rank;
        if (rank >= 600)
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(4);
        }
        else if (rank >= 200)
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(3);
        }
        else if (rank >= -200)
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(2);
        }
        else if (rank >= -400)
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(1);
        }
        else
        {
            int *destination = IntDestination();
            *destination = ReadIntArgument(0);
        }
        break;
    }
    case 434:
    {
        int low = ReadIntArgument(1), high = ReadIntArgument(2);
        int product = static_cast<int>((static_cast<unsigned int>(high) - low) *
            (static_cast<unsigned int>(Settings().rank) + 1024));
        int result = Add(product / 2048, low);
        int *destination = IntDestination();
        *destination = result; break;
    }
    case 440:
    {
        int value = ReadIntArgument(0);
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->cleanupState = value; break;
    }
    case 445: ResetAndTransitionSessionObjects(); break;
    case 446:
    {
        unsigned int value = ReadIntArgument(0);
        reinterpret_cast<ActorInstructionFlagBits *>(&flags)->bit27 = value;
        script16bc = ReadIntArgument(1); flags &= ~0x10000000u; script16c0 = scriptBase; break;
    }
    case 447: g_AnimationTimeScale = ReadFloatArgument(0); break;
    case 520:
    {
        double x = At<float>(g_SecondaryActorReferences, 0x97c);
        double y = At<float>(g_SecondaryActorReferences, 0x980);
        float dx = static_cast<float>(x - ReadFloatArgument(1));
        float dy = static_cast<float>(y - ReadFloatArgument(2));
        float angle = SecondaryScriptAtan2(dy, dx);
        *FloatDestination(0) = angle; break;
    }
    case 448:
    {
        int difficulty = Settings().difficulty;
        float delay;
        if (difficulty == 0)
            delay = static_cast<float>(ReadIntArgument(0));
        else if (difficulty == 1)
            delay = static_cast<float>(ReadIntArgument(1));
        else if (difficulty == 2)
            delay = static_cast<float>(ReadIntArgument(2));
        else
            delay = static_cast<float>(ReadIntArgument(3));
        owner->current->time -= delay;
        break;
    }
    case 526:
        if (mesh) delete mesh;
        mesh = 0; meshLimit = ReadFloatArgument(0); meshProgress = 16.0f;
        meshColor = ReadIntArgument(1);
        new (ActorMeshPhaseStorage(meshPhaseX)) ActorInstructionAngle(0.0f);
        new (ActorMeshPhaseStorage(meshPhaseY)) ActorInstructionAngle(0.0f);
        if (meshLimit > 0.0f) mesh = reinterpret_cast<VmBindingBlockView *>(new StageScriptMesh(17, 17));
        break;
    case 527: SeekStageScriptMarker(ReadIntArgument(0)); break;
    case 449:
    {
        unsigned int value = ReadIntArgument(0);
        reinterpret_cast<ActorInstructionFlagBits *>(&flags)->bit30 = value; break;
    }
    case 450: unknown234 = ReadIntArgument(0); break;
    case 455:
    {
        int exists = SecondaryActorIdExists(ReadIntArgument(1)); *IntDestination() = exists; break;
    }
    case 456:
    {
        SecondaryActorConstructionView *actor = FindSecondaryActorById(ReadIntArgument(2));
        float *x = FloatDestination(0); *x = actor->state.world.position.x;
        float *y = FloatDestination(1); *y = actor->state.world.position.y; break;
    }
    }
    return 0;
}
