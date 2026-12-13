#include "LaserLineInitialization.hpp"
#include "SessionObjectPolar.hpp"
#include "SessionObjectGeometry.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryGraze.hpp"
#include "StageSceneDrawing.hpp"
#include "StageTween.hpp"

namespace
{
struct LineUpdateFields
{
    unsigned char unknown000[0x5c];
    CameraVector velocity;
    float angle, length, width, speed, removedLength;
    unsigned char unknown07c[0x188 - 0x7c];
    StageTimerView wait;
    unsigned char unknown19c[0x430 - 0x19c];
    unsigned int controlFlags;
};
typedef char LineUpdateLayout[(offsetof(LineUpdateFields, velocity) == 0x5c &&
    offsetof(LineUpdateFields, width) == 0x70 &&
    offsetof(LineUpdateFields, removedLength) == 0x78 &&
    offsetof(LineUpdateFields, wait) == 0x188 &&
    offsetof(LineUpdateFields, controlFlags) == 0x430) ? 1 : -1];
}

int LaserLineInf::Slot08()
{
    LineUpdateFields &fields = *reinterpret_cast<LineUpdateFields *>(this);
    LaserLineInitialDataView &settings = *reinterpret_cast<LaserLineInitialDataView *>(&extension);
    CameraVector scratch = {0.0f, 0.0f, 0.0f};
    float scalar;
    do
    {
        Slot00();
        if (!fields.controlFlags) break;
        int completed = 0;
        if (fields.controlFlags & 1) completed = Slot28();
        if (fields.controlFlags & 4) completed += Slot2c();
        if (fields.controlFlags & 8) completed += Slot30();
        if (fields.controlFlags & 0x10) completed += Slot34();
        if (fields.controlFlags & 0x40) completed += Slot38();
        if (fields.controlFlags & 0x20) completed += Slot3c();
        if (fields.controlFlags & 0x100) completed += Slot40();
        if (fields.controlFlags & 0x20000) completed += Slot44();
        if (fields.controlFlags & 0x40000) completed += Slot48();
        if (fields.controlFlags & 0x800000) completed += Slot4c();
        if (fields.controlFlags & 0x1000)
        {
            StageTimerView &wait = fields.wait;
            if (wait.current <= 0)
            {
                fields.controlFlags ^= 0x1000;
                ++completed;
            }
            else
            {
                wait.previous = wait.current;
                if (*wait.scale > static_cast<double>(0.99f) && *wait.scale < 1.01f)
                    wait.fraction = static_cast<float>(wait.fraction - 1.0);
                else
                {
                    scalar = static_cast<float>(*wait.scale * 1.0);
                    wait.fraction -= scalar;
                }
                wait.current = static_cast<int>(wait.fraction);
            }
        }
        if (protection) --protection;
        if (!completed) break;
    } while (true);

    if (settings.value010 > length)
    {
        scalar = fields.speed * g_AnimationTimeScale + length;
        length = scalar;
        if (settings.value010 < scalar) length = settings.value010;
    }
    else
    {
        fields.removedLength = fields.speed * g_AnimationTimeScale + fields.removedLength;
        scratch.x = g_AnimationTimeScale * fields.velocity.x;
        scratch.y = fields.velocity.y * g_AnimationTimeScale;
        scratch.z = g_AnimationTimeScale * fields.velocity.z;
        position.x += scratch.x;
        position.y = scratch.y + position.y;
        position.z += scratch.z;
        if (settings.value018 > 0.0f && settings.value018 < length + fields.removedLength)
        {
            scalar = settings.value018 - fields.removedLength;
            length = settings.value010 = scalar;
            if (length <= 0.0f) return 1;
        }
    }
    if (protectionTime.current <= 0)
    {
        reinterpret_cast<SessionObjectPolarPair *>(&scratch)->SetPolar(angle, length);
        scratch.x = position.x + scratch.x;
        scratch.y = position.y + scratch.y;
        scratch.z = position.z + scratch.z;
        if (IsSessionObjectPositionOutside(&position, fields.width, fields.width) &&
            IsSessionObjectPositionOutside(&scratch, fields.width, fields.width)) return 1;
    }
    else AddStageTimerOffset(&protectionTime, -1.0f);

    if (length > 16.0f && fields.width > 3.0f)
    {
        scalar = static_cast<float>(length / 10.0);
        reinterpret_cast<SessionObjectPolarPair *>(&scratch)->SetPolar(angle, scalar);
        scratch.x = scratch.x + position.x;
        scratch.y = position.y + scratch.y;
        scratch.z = position.z + scratch.z;
        float width;
        if (fields.width < 32.0f) width = static_cast<float>(fields.width * 0.5);
        else width = static_cast<float>(fields.width - (16.0 + fields.width) * 0.5);
        scalar = static_cast<float>(length * 4.0 / 5.0);
        int contact = ClassifyRotatedSecondaryContact(&scratch, angle, width, scalar);
        if (contact == 1)
        {
            CameraVector bounds = {32.0f, 32.0f, 0.0f};
            Slot18(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position,
                &bounds, 0, 1);
        }
        else if (contact == 2)
        {
            if (secondTime.current % 3 == 0)
                RegisterSecondaryGraze(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position);
            AdvanceStageTimer(&secondTime);
        }
    }
    volatile unsigned int &vmFlags = firstVm.flags.value;
    vmFlags |= 8;
    firstVm.scaleX = fields.width / firstVm.sprite->width;
    vmFlags |= 8;
    firstVm.scaleY = length / firstVm.sprite->height;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&firstVm));
    if (fields.removedLength == 0.0f)
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&secondVm));
    AdvanceStageTimer(&thirdTime);
    return 0;
}
