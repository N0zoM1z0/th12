#include "LaserLineInitialization.hpp"
#include "LaserAnimationDescriptors.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "SessionObjectPolar.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"

namespace
{
struct LaserLineOwnerView
{
    unsigned char unknown000[0x488];
    SceneAnimationFileView *file;
};
struct LaserLineSelectionView
{
    unsigned char unknown000[0x450];
    short descriptor, variant;
};
struct LaserLineMotionView
{
    unsigned char unknown000[0x50];
    CameraVector position;
    SessionObjectPolarPair velocity;
    float velocityZ, angle, length, value070, speed, value078;
};
typedef char LaserLineInitializationLayout[(
    offsetof(LaserLineOwnerView, file) == 0x488 &&
    offsetof(LaserLineSelectionView, variant) == 0x452 &&
    offsetof(LaserLineMotionView, velocity) == 0x5c &&
    offsetof(LaserLineMotionView, length) == 0x6c &&
    offsetof(LaserLineMotionView, value078) == 0x78) ? 1 : -1];

__forceinline void SendLaserInitialEvent(SceneAnimationVmView &vm)
{
    if (vm.callback) vm.callback(reinterpret_cast<AnimationEventVmView *>(&vm), 2);
    vm.event = 2;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&vm));
}
}

int LaserLineInf::Slot04(const void *input)
{
    LaserLineInitialDataView &settings =
        *reinterpret_cast<LaserLineInitialDataView *>(extension.bytes);
    settings = *static_cast<const LaserLineInitialDataView *>(input);
    transitionState = 2;
    unknown010 = 0;
    LaserLineSelectionView &selection = *reinterpret_cast<LaserLineSelectionView *>(this);
    selection.descriptor = settings.descriptor;
    selection.variant = settings.variant;
    firstVm.Reset();
    AnimationVmExecutionView &first = *reinterpret_cast<AnimationVmExecutionView *>(&firstVm);
    first.spriteSelector = SelectLaserLineSprite;
    first.unknown4b0 = reinterpret_cast<unsigned int>(this);
    SceneAnimationFileView *file = static_cast<LaserLineOwnerView *>(g_SessionOwner44f4)->file;
    BindSceneAnimationScriptPreservingVm(file, &firstVm,
        g_LaserAnimationDescriptors[selection.descriptor].script);
    SendLaserInitialEvent(firstVm);
    firstVm.flags.value = (firstVm.flags.value & 0xffffff3f) | 0x20;
    firstVm.flags.value = (firstVm.flags.value & 0xf0c7ffff) | 0xc00000;
    int script = settings.variant + 0x35;
    file = static_cast<LaserLineOwnerView *>(g_SessionOwner44f4)->file;
    secondVm.Reset();
    secondVm.unknown498[5] = 16;
    secondVm.unknown498[4] = 16;
    file->BindScript(&secondVm, script);
    SendLaserInitialEvent(secondVm);
    secondVm.flags.value = (secondVm.flags.value & 0xffffff3f) | 0x20;
    secondVm.flags.value = (secondVm.flags.value & 0xf0ffffff) | 0x800000;
    SetStageTimer(&protectionTime, 30);
    if (settings.sound >= 0) QueuePositionedSound(settings.sound, 0.0f);
    secondTime.SetFrame(-1);
    thirdTime.SetFrame(-1);
    LaserLineMotionView &motion = *reinterpret_cast<LaserLineMotionView *>(this);
    motion.position = settings.position;
    if (settings.offsetDistance != 0.0f)
    {
        SessionObjectPolarPair offset;
        offset.SetPolar(settings.angle, settings.offsetDistance);
        motion.position.x += offset.x;
        motion.position.y += offset.y;
    }
    motion.length = settings.length;
    motion.value070 = settings.value01c;
    motion.speed = settings.speed;
    motion.angle = settings.angle;
    motion.value078 = motion.length > 0.0f ? 0.009999999776482582f : 0.0f;
    motion.velocity.SetPolar(motion.angle, motion.speed);
    return 0;
}
