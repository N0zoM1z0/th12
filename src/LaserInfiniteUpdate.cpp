#include "LaserInfiniteControlFields.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include "StageSceneDrawing.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"

namespace
{
// The lifetime class owns the storage. This projection names only the
// independently observed motion, phase and wait fields used by slot +08.
struct InfiniteUpdateFields
{
    unsigned char unknown000[0x70];
    float width, speed, secondVmGate;
    unsigned char unknown07c[0x188 - 0x7c];
    StageTimerView wait;
    unsigned char unknown19c[0x460 - 0x19c];
    CameraVector velocity;
    unsigned char unknown46c[4];
    float angularSpeed, targetLength;
    unsigned char unknown478[4];
    float targetWidth;
    unsigned char unknown480[4];
    int startup, fadeIn, active, fadeOut;
    unsigned char unknown494[0x4a8 - 0x494];
    unsigned int followFlags;
};
struct FollowActorPositionView
{
    unsigned char unknown000[0x1074];
    CameraVector position;
};
typedef char InfiniteUpdateLayout[(
    offsetof(InfiniteUpdateFields, wait) == 0x188 &&
    offsetof(InfiniteUpdateFields, velocity) == 0x460 &&
    offsetof(InfiniteUpdateFields, angularSpeed) == 0x470 &&
    offsetof(InfiniteUpdateFields, targetLength) == 0x474 &&
    offsetof(InfiniteUpdateFields, targetWidth) == 0x47c &&
    offsetof(InfiniteUpdateFields, startup) == 0x484 &&
    offsetof(InfiniteUpdateFields, fadeOut) == 0x490 &&
    offsetof(InfiniteUpdateFields, followFlags) == 0x4a8) ? 1 : -1];
}

int LaserInfiniteInf::Slot08()
{
    InfiniteUpdateFields &fields = *reinterpret_cast<InfiniteUpdateFields *>(this);
    LaserInfiniteControlFields &control = *reinterpret_cast<LaserInfiniteControlFields *>(this);
    float scalar;
    CameraVector scratch;
    Slot00();
    unsigned int flags = control.controlFlags;
    if (flags)
    {
        if (flags & 0x1000)
        {
            if (fields.wait.current <= 0) control.controlFlags = flags ^ 0x1000;
            else AddStageTimerOffset(&fields.wait, -1.0f);
        }
        if (protection) --protection;
    }

    if (length < fields.targetLength)
    {
        scalar = fields.speed * g_AnimationTimeScale + length;
        length = scalar;
        if (fields.targetLength < scalar) length = fields.targetLength;
    }
    scalar = fields.angularSpeed * g_AnimationTimeScale;
    angle = AddAngles(angle, scalar);
    if (fields.followFlags & 1)
    {
        SecondaryActorDeleteView *actor = g_SecondaryMaster->slot01c;
        if (actor) position = reinterpret_cast<FollowActorPositionView *>(actor)->position;
    }
    const double motionScale = g_AnimationTimeScale;
    const double firstProduct = motionScale * fields.velocity.x;
    scratch.x = static_cast<float>(firstProduct);
    scratch.y = static_cast<float>(fields.velocity.y * motionScale);
    scratch.z = static_cast<float>(motionScale * fields.velocity.z);
    volatile CameraVector &livePosition = position;
    livePosition.x = livePosition.x + scratch.x;
    livePosition.y = livePosition.y + scratch.y;
    livePosition.z = livePosition.z + scratch.z;

    switch (transitionState)
    {
    case 3:
        if (firstTime.current >= fields.startup)
        {
            SetStageTimer(&firstTime, 0);
            transitionState = 4;
        }
        break;
    case 4:
        if (firstTime.current >= fields.fadeIn)
        {
            SetStageTimer(&firstTime, 0);
            fields.width = fields.targetWidth;
            transitionState = 2;
        }
        else
        {
            fields.width = fields.targetWidth * firstTime.fraction / fields.fadeIn;
            break;
        }
        // Entering the active state also performs its first expiry test.
    case 2:
        if (firstTime.current < fields.active) break;
        SetStageTimer(&firstTime, 0);
        transitionState = 5;
        // A zero-duration fade out terminates on the same update.
    case 5:
        if (firstTime.current >= fields.fadeOut) return 1;
        fields.width = fields.targetWidth - firstTime.fraction * fields.targetWidth / fields.fadeOut;
        break;
    }

    if ((transitionState == 4 || transitionState == 2) && length > 16.0f)
    {
        scratch = position;
        double contactWidth;
        if (fields.width < 32.0f) contactWidth = fields.width * 0.5;
        else contactWidth = fields.width - (16.0 + fields.width) / 3.0;
        int contact = ClassifyRotatedSecondaryContact(&scratch, angle, static_cast<float>(contactWidth), length);
        if (contact == 1)
        {
            scratch.x = 32.0f;
            scratch.y = 32.0f;
            scratch.z = 0.0f;
            Slot18(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position,
                &scratch, 0, 1);
        }
        else if (contact == 2 && firstTime.current % 3 == 0)
            RegisterSecondaryGraze(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position);
    }
    SceneAnimationVmView *vm = &firstVm;
    volatile unsigned int &vmFlags = vm->flags.value;
    const AnimationSpriteView *sprite = firstVm.sprite;
    double scale = static_cast<double>(fields.width) / sprite->width;
    vmFlags |= 8;
    vm->scaleX = static_cast<float>(scale);
    sprite = firstVm.sprite;
    scale = static_cast<double>(length) / sprite->height;
    vmFlags |= 8;
    vm->scaleY = static_cast<float>(scale);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
    if (fields.secondVmGate == 0.0f)
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&secondVm));
    return 0;
}
