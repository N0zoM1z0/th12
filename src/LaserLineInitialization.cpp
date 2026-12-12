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
__forceinline LaserLineInitialDataView &LineSettings(LaserLineInf &line)
{
    return *reinterpret_cast<LaserLineInitialDataView *>(line.extension.bytes);
}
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
    LineSettings(*this) = *static_cast<const LaserLineInitialDataView *>(input);
    const short descriptor = LineSettings(*this).descriptor;
    const short variant = LineSettings(*this).variant;
    transitionState = 2;
    unknown010 = 0;
    LaserLineSelectionView &selection = *reinterpret_cast<LaserLineSelectionView *>(this);
    selection.descriptor = descriptor;
    selection.variant = variant;
    firstVm.Reset();
    AnimationVmExecutionView &first = *reinterpret_cast<AnimationVmExecutionView *>(&firstVm);
    first.spriteSelector = SelectLaserLineSprite;
    first.unknown4b0 = reinterpret_cast<unsigned int>(this);
    SceneAnimationFileView *file = static_cast<LaserLineOwnerView *>(g_SessionOwner44f4)->file;
    BindSceneAnimationScriptPreservingVm(file, &firstVm,
        g_LaserAnimationDescriptors[selection.descriptor].script);
    SendLaserInitialEvent(firstVm);
    // The two native mask updates are distinct writes, not one merged mask.
    volatile unsigned int &firstFlags = firstVm.flags.value;
    firstFlags = (firstFlags & 0xffffff3f) | 0x20;
    firstFlags = (firstFlags & 0xf0c7ffff) | 0xc00000;
    const short liveVariant = LineSettings(*this).variant;
    int script = liveVariant + 0x35;
    file = static_cast<LaserLineOwnerView *>(g_SessionOwner44f4)->file;
    secondVm.Reset();
    secondVm.unknown498[5] = 16;
    secondVm.unknown498[4] = 16;
    file->BindScript(&secondVm, script);
    SendLaserInitialEvent(secondVm);
    volatile unsigned int &secondFlags = secondVm.flags.value;
    secondFlags = (secondFlags & 0xffffff3f) | 0x20;
    secondFlags = (secondFlags & 0xf0ffffff) | 0x800000;
    SetStageTimer(&protectionTime, 30);
    const int sound = LineSettings(*this).sound;
    if (sound >= 0) QueuePositionedSound(sound, 0.0f);
    secondTime.SetFrame(-1);
    thirdTime.SetFrame(-1);
    LaserLineMotionView &motion = *reinterpret_cast<LaserLineMotionView *>(this);
    const LaserLineInitialDataView &settings = LineSettings(*this);
    motion.position = settings.position;
    if (settings.offsetDistance != 0.0f)
    {
        __declspec(align(8)) SessionObjectPolarPair offset;
        offset.SetPolar(settings.angle, settings.offsetDistance);
        motion.position.x = offset.x + motion.position.x;
        motion.position.y += offset.y;
    }
    const float length = settings.length;
    motion.length = length;
    motion.value070 = settings.value01c;
    const float speed = settings.speed;
    motion.speed = speed;
    const float angle = settings.angle;
    motion.angle = angle;
    if (length > 0.0f) motion.value078 = 0.01f;
    else motion.value078 = 0.0f;
    motion.velocity.SetPolar(angle, speed);
    return 0;
}
