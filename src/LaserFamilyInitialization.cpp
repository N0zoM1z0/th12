#include "LaserFamilyInitialization.hpp"
#include "LaserAnimationDescriptors.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "SessionObjectTransition.hpp"
#include "SessionObjectPolar.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <stdlib.h>

namespace
{
struct LaserFamilyOwnerView
{
    unsigned char unknown000[0x488];
    SceneAnimationFileView *file;
};
struct LaserFamilySelectionView
{
    unsigned char unknown000[0x450];
    short descriptor, variant;
};
struct LaserFamilyMotionView
{
    unsigned char unknown000[0x50];
    CameraVector position;
    SessionObjectPolarPair velocity;
    float velocityZ, angle, length, value070, speed, value078;
    unsigned int unknown07c, id;
};
struct LaserCurveInitialNodeView
{
    CameraVector position;
    float angle, speed;
};
typedef char LaserFamilyInitializationLayout[(
    offsetof(LaserFamilySelectionView, variant) == 0x452 &&
    offsetof(LaserFamilyMotionView, velocity) == 0x5c &&
    offsetof(LaserFamilyMotionView, value070) == 0x70 &&
    offsetof(LaserFamilyMotionView, id) == 0x80 &&
    sizeof(LaserCurveInitialNodeView) == 0x14) ? 1 : -1];

__forceinline void SendLaserFamilyInitialEvent(SceneAnimationVmView &vm)
{
    if (vm.callback) vm.callback(reinterpret_cast<AnimationEventVmView *>(&vm), 2);
    vm.event = 2;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&vm));
}
}

int LaserInfiniteInf::Slot04(const void *input)
{
    LaserInfiniteInitialDataView &settings =
        *reinterpret_cast<LaserInfiniteInitialDataView *>(extension.bytes);
    settings = *static_cast<const LaserInfiniteInitialDataView *>(input);
    transitionState = 3;
    unknown010 = 1;
    LaserFamilySelectionView &selection = *reinterpret_cast<LaserFamilySelectionView *>(this);
    selection.descriptor = settings.descriptor;
    selection.variant = settings.variant;
    firstVm.Reset();
    AnimationVmExecutionView &first = *reinterpret_cast<AnimationVmExecutionView *>(&firstVm);
    first.spriteSelector = SelectLaserLineSprite;
    first.unknown4b0 = reinterpret_cast<unsigned int>(this);
    SceneAnimationFileView *file = static_cast<LaserFamilyOwnerView *>(g_SessionOwner44f4)->file;
    BindSceneAnimationScriptPreservingVm(file, &firstVm,
        g_LaserAnimationDescriptors[selection.descriptor].script);
    SendLaserFamilyInitialEvent(firstVm);
    firstVm.flags.value = (firstVm.flags.value & 0xffffff3f) | 0x20;
    firstVm.flags.value = (firstVm.flags.value & 0xf0c7ffff) | 0xc00000;
    int script = settings.variant + 0x35;
    file = static_cast<LaserFamilyOwnerView *>(g_SessionOwner44f4)->file;
    secondVm.Reset();
    secondVm.unknown498[5] = 16;
    secondVm.unknown498[4] = 16;
    file->BindScript(&secondVm, script);
    SendLaserFamilyInitialEvent(secondVm);
    secondVm.flags.value = (secondVm.flags.value & 0xffffff3f) | 0x20;
    secondVm.flags.value = (secondVm.flags.value & 0xf0ffffff) | 0x800000;
    if (settings.sound >= 0) QueuePositionedSound(settings.sound, 0.0f);
    position = settings.position;
    if (settings.offsetDistance != 0.0f)
    {
        SessionObjectPolarPair offset;
        offset.SetPolar(settings.angle, settings.offsetDistance);
        position.x += offset.x;
        position.y += offset.y;
    }
    LaserFamilyMotionView &motion = *reinterpret_cast<LaserFamilyMotionView *>(this);
    motion.length = settings.length;
    motion.value070 = 2.0f;
    motion.id = settings.id;
    unknown65c = 0;
    motion.speed = settings.speed;
    motion.angle = settings.angle;
    return 0;
}

int LaserCurveInf::Slot04(const void *input)
{
    LaserCurveInitialDataView &settings =
        *reinterpret_cast<LaserCurveInitialDataView *>(extension.bytes);
    settings = *static_cast<const LaserCurveInitialDataView *>(input);
    transitionState = 2;
    unknown010 = 2;
    LaserFamilySelectionView &selection = *reinterpret_cast<LaserFamilySelectionView *>(this);
    selection.descriptor = settings.descriptor;
    selection.variant = settings.variant;
    firstVm.Reset();
    AnimationVmExecutionView &first = *reinterpret_cast<AnimationVmExecutionView *>(&firstVm);
    first.spriteSelector = SelectLaserCurveSprite;
    first.unknown4b0 = reinterpret_cast<unsigned int>(this);
    SceneAnimationFileView *file = static_cast<LaserFamilyOwnerView *>(g_SessionOwner44f4)->file;
    BindSceneAnimationScriptPreservingVm(file, &firstVm, selection.descriptor + 0xd9);
    SendLaserFamilyInitialEvent(firstVm);
    firstVm.flags.value = (firstVm.flags.value & 0xffffff3f) | 0x20;
    firstVm.flags.value = (firstVm.flags.value & 0xf0c7ffff) | 0xc00000;
    int script = settings.variant + 0x35;
    file = static_cast<LaserFamilyOwnerView *>(g_SessionOwner44f4)->file;
    secondVm.Reset();
    secondVm.unknown498[5] = 16;
    secondVm.unknown498[4] = 16;
    file->BindScript(&secondVm, script);
    SendLaserFamilyInitialEvent(secondVm);
    secondVm.flags.value = (secondVm.flags.value & 0xffffff3f) | 0x20;
    secondVm.flags.value = (secondVm.flags.value & 0xf0ffffff) | 0x800000;
    storagefa0 = malloc(settings.nodeCount * 56u);
    nodes = static_cast<SessionTransitionNodeView *>(malloc(settings.nodeCount * 20u));
    position = settings.position;
    if (settings.offsetDistance != 0.0f)
    {
        SessionObjectPolarPair offset;
        offset.SetPolar(settings.angle, settings.offsetDistance);
        position.x += offset.x;
        position.y += offset.y;
    }
    for (int index = 0; index < settings.nodeCount; ++index)
    {
        reinterpret_cast<LaserCurveInitialNodeView *>(nodes)[index].position = position;
        reinterpret_cast<LaserCurveInitialNodeView *>(nodes)[index].angle = settings.angle;
        reinterpret_cast<LaserCurveInitialNodeView *>(nodes)[index].speed = settings.speed;
    }
    SetStageTimer(&protectionTime, 30);
    if (settings.sound >= 0) QueuePositionedSound(settings.sound, 0.0f);
    secondTime.SetFrame(-1);
    LaserFamilyMotionView &motion = *reinterpret_cast<LaserFamilyMotionView *>(this);
    motion.value070 = settings.value010;
    motion.angle = settings.angle;
    motion.speed = settings.speed;
    motion.velocity.SetPolar(motion.angle, motion.speed);
    return 0;
}
