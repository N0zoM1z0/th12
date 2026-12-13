#include "LaserLineInitialization.hpp"
#include "SessionObjectTransition.hpp"
#include "SceneAnimationFactory.hpp"
#include "SecondaryItemFactory.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
MainRuntimeView g_MainRuntime = {0};
void *g_SessionOwner44f4;

namespace
{
struct OwnerFixture
{
    unsigned char prefix[0x10];
    LaserDataInf sentinel;
    LaserDataInf *last;
    int count;
    unsigned int serial;
    unsigned char unknown470[0x18];
    SceneAnimationFileView *file;
};
typedef char OwnerLayout[(offsetof(OwnerFixture, last) == 0x464 &&
    offsetof(OwnerFixture, file) == 0x488) ? 1 : -1];
OwnerFixture *owner;
SceneAnimationFileView file;
unsigned int vmStorage[sizeof(SceneAnimationVmView) / sizeof(unsigned int)];
CameraVector lastItem, lastEffect;
LaserLineInitialDataView childSettings;
int itemCount, effectCount, bindCount, childCount;

SceneAnimationVmView *Vm()
{
    return reinterpret_cast<SceneAnimationVmView *>(vmStorage);
}
void ClearObservations()
{
    itemCount = effectCount = bindCount = childCount = 0;
    memset(&file, 0, sizeof(file));
    memset(&childSettings, 0, sizeof(childSettings));
    owner->last = &owner->sentinel;
    owner->sentinel.next = NULL;
    owner->count = 0;
    owner->serial = 0xffff;
    owner->file = &file;
}
void ReleaseChild()
{
    assert(owner->count == 1 && owner->last == owner->sentinel.next);
    delete static_cast<LaserLineInf *>(owner->last);
    ClearObservations();
}
void Counts(int items, int effects, int children)
{
    assert(itemCount == items && effectCount == effects && bindCount == effects);
    assert(childCount == children && file.unknown130 == static_cast<unsigned int>(effects));
    assert(g_MainRuntime.criticalDepth[9] == 0);
}
LaserLineInitialDataView &Input(LaserLineInf &line)
{
    return *reinterpret_cast<LaserLineInitialDataView *>(&line.extension);
}
float &FloatAt(LaserDataInf &laser, unsigned int offset)
{
    return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
unsigned char &Disabled(LaserDataInf &laser)
{
    return reinterpret_cast<unsigned char *>(&laser)[0x7c];
}
void Prepare(LaserDataInf &laser, float x, float length)
{
    laser.position.x = x;
    laser.position.y = 100.0f;
    laser.position.z = 42.0f;
    laser.angle = 0.0f;
    laser.length = length;
    laser.protection = 0;
    Disabled(laser) = 0;
}
void PrepareInfinite(LaserInfiniteInf &laser, float x, float length)
{
    Prepare(laser, x, length);
    FloatAt(laser, 0x70) = 12.0f;
    FloatAt(laser, 0x474) = 100.0f;
    short *descriptors = reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(&laser) + 0x4a4);
    descriptors[0] = 7;
    descriptors[1] = 3;
}
void Examples()
{
    OwnerFixture storage;
    owner = &storage;
    g_SessionOwner44f4 = owner;
    ClearObservations();
    LaserLineInf line;
    LaserInfiniteInf infinite;
    Prepare(line, 0, 16);
    PrepareInfinite(infinite, 0, 16);
    Input(line).variant = 3;
    CameraVector center = {8, 100, 999}, size = {0, 0, 999};
    line.protection = infinite.protection = 1;
    assert(line.LaserLineInf::Slot18(NULL, NULL, 2, 1) == 0);
    assert(infinite.LaserInfiniteInf::Slot18(NULL, NULL, 2, 1) == 0);
    Counts(0, 0, 0);
    assert(line.LaserLineInf::Slot18(&center, &size, 2, 0) == 1);
    assert(line.length == 16 && Disabled(line) == 1);
    assert(lastItem.x == 8 && lastItem.z == 0 && lastEffect.z == 0);
    assert(lastEffect.x == 232 && lastEffect.y == 116);
    assert(infinite.LaserInfiniteInf::Slot18(&center, &size, 2, 0) == 0);
    Counts(1, 1, 0);

    ClearObservations();
    PrepareInfinite(infinite, 0, 17);
    assert(infinite.LaserInfiniteInf::Slot18(&center, &size, 2, 0) == 1);
    assert(infinite.length == 0 && !Disabled(infinite));
    Counts(1, 1, 0);

    ClearObservations();
    Prepare(line, 0, 64);
    Input(line).value010 = 64;
    assert(line.LaserLineInf::Slot18(&center, &size, 0, 0) == 1);
    assert(line.position.x == 16 && line.position.z == 42 && line.length == 48);
    assert(Input(line).value010 == 48 && FloatAt(line, 0x78) == 16 && !Disabled(line));
    Counts(0, 1, 0);

    ClearObservations();
    Prepare(line, 0, 80);
    Input(line).value010 = Input(line).length = 80;
    Input(line).unknown030[17] = 0x5a;
    center.x = 24;
    assert(line.LaserLineInf::Slot18(&center, &size, 2, 0) == 1);
    assert(line.length == 16 && Input(line).value010 == 16 && Disabled(line));
    Counts(1, 1, 1);
    assert(childSettings.length == 48 && childSettings.value010 == 48);
    assert(childSettings.position.x == 32 && childSettings.position.y == 100 && childSettings.position.z == 42);
    assert(childSettings.variant == 3 && childSettings.unknown030[17] == 0x5a);
    ReleaseChild();

    PrepareInfinite(infinite, 500, 49);
    center.x = 508;
    assert(infinite.LaserInfiniteInf::Slot18(&center, &size, 2, 0) == 1);
    assert(infinite.length == 0 && !Disabled(infinite));
    Counts(0, 0, 1);
    assert(childSettings.position.x == 516 && childSettings.position.z == 42);
    assert(childSettings.length == 32 && childSettings.value010 == 32);
    assert(childSettings.value018 == 84 && childSettings.value01c == 12);
    assert(childSettings.descriptor == 7 && childSettings.variant == 3 && childSettings.speed == 8);
    assert(childSettings.sound == 0 && childSettings.followupSound == 0 && childSettings.unknown030[17] == 0);
    ReleaseChild();

    PrepareInfinite(infinite, 0, 49);
    center.x = 24;
    assert(infinite.LaserInfiniteInf::Slot18(&center, &size, 0, 0) == 1);
    assert(infinite.length == 16);
    Counts(0, 1, 1);
    assert(childSettings.length == 16 && childSettings.position.x == 32);
    ReleaseChild();

    Prepare(line, 0, 80);
    Input(line).value010 = Input(line).length = 80;
    owner->count = 256;
    assert(line.LaserLineInf::Slot18(&center, &size, 0, 0) == 1);
    assert(line.length == 16 && owner->count == 256 && owner->last == &owner->sentinel);
    Counts(0, 1, 0);
    ClearObservations();

    Prepare(line, 500, 16);
    center.x = 508;
    assert(line.LaserLineInf::Slot18(&center, &size, 2, 0) == 1);
    Counts(0, 1, 0); // Line still emits offscreen, unlike infinite.
    ClearObservations();
    Prepare(line, 0, 32);
    center.x = 0;
    unsigned int nan = 0x7fc12345;
    memcpy(&size.x, &nan, sizeof(nan));
    assert(line.LaserLineInf::Slot18(&center, &size, 2, 0) == 2);
    Counts(2, 2, 0);
}
}

SecondaryItemView *__stdcall CreateSecondaryItem(int type, const CameraVector *at,
    float angle, float speed)
{
    assert(type == 9 && angle == -1.5707963705062866f && speed == 0.6000000238418579f);
    lastItem = *at;
    ++itemCount;
    return NULL;
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    memset(vmStorage, 0, sizeof(vmStorage));
    assert(g_MainRuntime.criticalDepth[9] == ((g_MainRuntime.flags & 0x8000) ? 1 : 0));
    return Vm();
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{
    assert(this == &file && vm == Vm() && script == 10);
    assert(vm->layer == 23 && (vm->flags2 & 1));
    ++bindCount;
}
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *vm)
{
    assert(vm == Vm() && bindCount == effectCount + 1);
    lastEffect = vm->offset;
    ++effectCount;
    return AnimationVmId(effectCount);
}

// Only test observers and unrelated virtual slots, not production substitutes.
void LaserLineInf::Slot00() {}
int LaserLineInf::Slot04(const void *settings)
{
    assert(owner->last == this && previous->next == this && next == NULL);
    assert(owner->count == 1 && owner->serial == 0x10000);
    assert(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(this) + 0x80) == owner->serial);
    memcpy(&childSettings, settings, sizeof(childSettings));
    ++childCount;
    return 0;
}
int LaserLineInf::Slot08() { return 0; }
int LaserLineInf::Slot0c() { return 0; }
int LaserLineInf::Unlink() { return 0; }
int LaserLineInf::Transition(int, int) { return 0; }
int LaserLineInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserLineInf::Slot24(const CameraVector *, float) { return 0; }
int LaserLineInf::Slot2c() { return 0; }
int LaserLineInf::Slot34() { return 0; }
int LaserLineInf::Slot40() { return 0; }
void LaserInfiniteInf::Slot00() {}
int LaserInfiniteInf::Slot04(const void *) { return 0; }
int LaserInfiniteInf::Slot08() { return 0; }
int LaserInfiniteInf::Slot0c() { return 0; }
int LaserInfiniteInf::Unlink() { return 0; }
int LaserInfiniteInf::Transition(int, int) { return 0; }
int LaserInfiniteInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserInfiniteInf::Slot24(const CameraVector *, float) { return 0; }
void LaserCurveInf::Slot00() {}
int LaserCurveInf::Slot04(const void *) { return 0; }
int LaserCurveInf::Slot08() { return 0; }
int LaserCurveInf::Slot0c() { return 0; }
int LaserCurveInf::Unlink() { return 0; }
int LaserCurveInf::Transition(int, int) { return 0; }
int LaserCurveInf::Slot18(const CameraVector *, const CameraVector *, unsigned int, int) { return 0; }
int LaserCurveInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserCurveInf::Slot24(const CameraVector *, float) { return 0; }
int LaserCurveInf::Slot2c() { return 0; }
int LaserCurveInf::Slot30() { return 0; }
int LaserCurveInf::Slot34() { return 0; }
int LaserCurveInf::Slot50() { return 0; }

int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for (int locked = 0; locked < 2; ++locked)
    {
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        Examples();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    return 0;
}
