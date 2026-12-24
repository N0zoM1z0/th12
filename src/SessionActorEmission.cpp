#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SecondaryReferenceState.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include "AnimationVmExecutionState.hpp"
#include <string.h>
#include "AnimationVmTimers.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SessionActorEmission.hpp"
#include "SessionActorFilesLifetime.hpp"

namespace
{
__forceinline float RandomEmissionRange(const float &high, const float &low)
{
    float span = high - low;
    float unit = static_cast<float>(static_cast<double>(RandomNext32(&g_TextRandomState)) * (1.0 / 4294967296.0));
    float offset = unit * span;
    return low + offset;
}
}

int __stdcall CreateSessionActorRecord(SessionActorFilesStorageView *owner,
    const SessionActorEmissionRequest *request, int column, int row, float referenceAngle)
{
    SessionActorFileRecordView *record = owner->nextRecord;
    int examined = 0;
    for (; examined < 2000; ++examined)
    {
        if (!record->state532) break;
        ++record;
        if (record->state532 == 5) record = owner->records;
    }
    if (examined >= 2000) return 1;
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    float speed = request->speed;
    if (request->rows > 1)
        speed = static_cast<float>(request->speed -
            ((static_cast<double>(request->speed) - request->minimumSpeed) * row) / request->rows);
    float angle = 0.0f;
    switch (request->pattern)
    {
    case 0:
    case 1:
        if (request->columns & 1)
            angle = static_cast<float>(((column + 1) / 2) * static_cast<double>(request->spread) + 0.0);
        else
            angle = static_cast<float>((column / 2) * static_cast<double>(request->spread) + request->spread * 0.5 + 0.0);
        if (column & 1) angle = static_cast<float>(angle * -1.0);
        if (!request->pattern) angle = angle + referenceAngle;
        angle = request->angle + angle;
        break;
    case 2:
    case 3:
    {
        if (request->pattern == 2) angle = static_cast<float>(referenceAngle + 0.0);
        float step = static_cast<float>((column * 6.2831854820251465) / request->columns + angle);
        angle = static_cast<float>(request->spread * static_cast<double>(row) + request->angle + step);
        break;
    }
    case 4:
    case 5:
    {
        if (request->pattern == 4) angle = static_cast<float>(referenceAngle + 0.0);
        float halfStep = static_cast<float>(3.1415927410125732 / request->columns + angle);
        float step = static_cast<float>((column * 6.2831854820251465) / request->columns + halfStep);
        angle = static_cast<float>(request->spread * static_cast<double>(row) + request->angle + step);
        break;
    }
    case 6:
        angle = RandomEmissionRange(request->angle, request->spread);
        break;
    case 7:
    {
        speed = RandomEmissionRange(request->speed, request->minimumSpeed);
        float step = static_cast<float>((column * 6.2831854820251465) / request->columns + 0.0);
        angle = static_cast<float>(request->spread * static_cast<double>(row) + request->angle + step);
        break;
    }
    case 8:
        angle = RandomEmissionRange(request->angle, request->spread);
        speed = RandomEmissionRange(request->speed, request->minimumSpeed);
        break;
    }
    self.speed = speed;
    angle = AddAngles(angle, 0.0f);
    self.angle = angle;
    self.position = request->position;
    if (request->offsetRadius != 0.0f)
    {
        SessionActorRecordPolarPair offset;
        offset.SetPolar(angle, request->offsetRadius);
        self.position.x = self.position.x + offset.x;
        self.position.y = offset.y + self.position.y;
    }
    self.position.z = 0.10000000149011612f;
    float minimum = reinterpret_cast<SessionActorEmissionHostFields *>(owner)->minimumDistanceSquared;
    if (minimum > 0.0f)
    {
        const CameraVector &reference = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
        double dy = static_cast<double>(self.position.y) - reference.y;
        double dx = static_cast<double>(self.position.x) - reference.x;
        float squared = static_cast<float>(dx * dx + dy * dy);
        if (squared < minimum) return -1;
    }
    self.flags |= 1;
    self.state = 1;
    self.firstTime.SetFrame(-1);
    self.secondTime.SetFrame(-1);
    self.filter = 0;
    reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(angle, speed);
    self.controlFlags = request->flags;
    self.variant = request->variant;
    self.descriptor = request->descriptor;
    self.value540 = 0;
    self.flags = (self.flags & ~0xcu) | 2;
    self.vm.Reset();
    reinterpret_cast<AnimationVmExecutionView *>(&self.vm)->spriteSelector = SelectSessionActorRecordSprite;
    reinterpret_cast<AnimationVmExecutionView *>(&self.vm)->unknown4b0 = reinterpret_cast<unsigned int>(record);
    BindSceneAnimationScriptPreservingVm(reinterpret_cast<SceneAnimationFileView *>(owner->file),
        &self.vm, EmissionDescriptor(request->descriptor).script);
    self.flags &= ~0x10u;
    switch (EmissionDescriptor(request->descriptor).cleanupMode)
    {
    case 0: self.cleanupScript = request->variant * 2 + 4; break;
    case 1: self.cleanupScript = g_SessionActorCleanupScripts[request->variant]; break;
    case 2: self.cleanupScript = -1; self.flags |= 0x10; break;
    case 3: self.cleanupScript = 16; break;
    case 4: self.cleanupScript = 6; break;
    }
    self.metadataScript = EmissionDescriptor(request->descriptor).metadataScript;
    self.followupSound = request->followupSound;
    self.protection = 10;
    self.width = self.height = EmissionDescriptor(request->descriptor).extent;
    self.initialControlFlags = request->flags;
    self.controlFlags = 0;
    self.controlIndex = request->firstControl;
    memcpy(self.controls, request->controls, sizeof(self.controls));
    AnimationVmEventCallback callback = self.vm.callback;
    if (request->controls[self.controlIndex].type == 2)
    {
        short event = static_cast<short>(static_cast<unsigned short>(
            request->controls[self.controlIndex].values[2].bits) + 7);
        if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&self.vm), event);
        self.vm.event = event;
        self.state = 2;
        CameraVector offset = {static_cast<float>(self.velocity.x * 4.0),
            static_cast<float>(self.velocity.y * 4.0), static_cast<float>(self.velocity.z * 4.0)};
        self.position.x -= offset.x;
        self.position.y -= offset.y;
        self.position.z -= offset.z;
        ++self.controlIndex;
    }
    else
    {
        if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&self.vm), 2);
        self.vm.event = 2;
    }
    UpdateSessionActorRecordControls(record);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self.vm));
    ++record;
    owner->nextRecord = record->state532 == 5 ? owner->records : record;
    return 0;
}

namespace
{
__forceinline float ResolveControlAngle(SessionActorRecordEmissionFields &self, const float &angle)
{
    if (angle <= -990.0) return self.angle;
    if (angle >= 990.0) return SecondaryActorReferenceAngle(&self.position);
    return angle;
}
__forceinline void FollowupSound(SessionActorRecordEmissionFields &self)
{
    if (self.controlIndex && self.followupSound >= 0) QueueMenuSound(self.followupSound);
}
typedef char BounceControlSlots[(
    offsetof(SessionActorRecordEmissionFields, timed) + 4 * sizeof(SessionActorTimedControl) +
        offsetof(SessionActorTimedControl, duration) == 0x7f8 &&
    offsetof(SessionActorTimedControl, limit) == 0x2c &&
    offsetof(SessionActorTimedControl, count) == 0x30) ? 1 : -1];

__forceinline void RebindRecordSprite(SessionActorFileRecordView *record,
    const SessionActorEmissionControl &command)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    self.descriptor = static_cast<short>(command.values[2].integer);
    self.variant = static_cast<short>(command.values[3].integer);
    self.width = self.height = EmissionDescriptor(command.values[2].integer).extent;
    self.vm.Reset();
    reinterpret_cast<AnimationVmExecutionView *>(&self.vm)->spriteSelector = SelectSessionActorRecordSprite;
    reinterpret_cast<AnimationVmExecutionView *>(&self.vm)->unknown4b0 = reinterpret_cast<unsigned int>(record);
    BindSceneAnimationScriptPreservingVm(reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file),
        &self.vm, EmissionDescriptor(command.values[2].integer).script);
    self.flags &= ~0x10u;
    switch (EmissionDescriptor(self.descriptor).cleanupMode)
    {
    case 0: self.cleanupScript = self.variant * 2 + 4; break;
    case 1: self.cleanupScript = g_SessionActorCleanupScripts[self.variant]; break;
    case 2: self.cleanupScript = -1; self.flags |= 0x10; break;
    case 3: self.cleanupScript = 16; break;
    case 4: self.cleanupScript = 6; break;
    case 5: self.cleanupScript = 12; break;
    }
}
}

void __fastcall UpdateSessionActorRecordControls(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    while (self.controlIndex < 18)
    {
        int index = self.controlIndex;
        const SessionActorEmissionControl *current = &self.controls[index];
        const SessionActorEmissionControl &command = *current;
        unsigned int type = command.type;
        if (!type || (!command.concurrent && self.controlFlags) || (type & self.controlFlags)) return;
        if (type == 0x80000000u)
        {
            self.controlIndex = index + 1;
            continue;
        }
        switch (command.type)
        {
        case 1:
            self.controlFlags |= 1;
            SetStageTimer(&self.timed[0].time, 0);
            self.timed[0].vector.z = 0.0f;
            break;
        case 4:
            self.controlFlags |= 4;
            self.timed[1].magnitude = command.values[0].real;
            self.timed[1].angle = ResolveControlAngle(self, command.values[1].real);
            SetStageTimer(&self.timed[1].time, 0);
            {
                float magnitude = self.timed[1].magnitude;
                self.timed[1].duration = command.values[2].integer;
                float angle = self.timed[1].angle;
                reinterpret_cast<SessionActorRecordPolarPair *>(&self.timed[1].vector)->SetPolar(angle, magnitude);
                FollowupSound(self);
            }
            break;
        case 8:
            self.controlFlags |= 8;
            self.timed[2].magnitude = command.values[0].real;
            self.timed[2].angle = command.values[1].real;
            SetStageTimer(&self.timed[2].time, 0);
            self.timed[2].duration = command.values[2].integer;
            FollowupSound(self);
            break;
        case 0x10:
        case 0x20:
        case 0x40:
            self.controlFlags |= type;
            self.timed[3].angle = ResolveControlAngle(self, command.values[0].real);
            self.timed[3].magnitude = command.values[1].real > -999.0 ? command.values[1].real : self.speed;
            SetStageTimer(&self.timed[3].time, 0);
            self.timed[3].duration = command.values[2].integer;
            self.timed[3].limit = command.values[3].integer;
            self.timed[3].count = 0;
            break;
        case 0x100:
            self.controlFlags |= type;
            self.timed[4].magnitude = command.values[0].real;
            // This slot uses duration as the elapsed bounce count and count as the wall mask.
            self.timed[4].limit = command.values[2].integer;
            self.timed[4].duration = 0;
            self.timed[4].count = command.values[3].integer;
            break;
        case 0x200:
            self.filter = command.values[2].integer;
            break;
        case 0x400:
            self.controlFlags |= type;
            SetStageTimer(&self.timed[12].time, command.values[2].integer);
            self.timed[12].duration = command.values[3].integer;
            break;
        case 0x800:
            RebindRecordSprite(record, command);
            break;
        case 0x2000:
            BeginSessionActorRecordCleanup(record);
            break;
        case 0x1000:
            self.controlFlags |= type;
            SetStageTimer(&self.timed[5].time, command.values[2].integer);
            break;
        case 0x4000:
            QueuePositionedSound(command.values[2].integer, self.position.x);
            break;
        case 0x20000:
            self.controlFlags |= type;
            SetStageTimer(&self.timed[6].time, command.values[2].integer);
            break;
        case 0x40000:
            self.controlFlags |= type;
            SetStageTimer(&self.timed[7].time, command.values[2].integer);
            break;
        case 0x80000:
        {
            SessionActorEmissionRequest request;
            request.speed = command.values[0].real;
            request.minimumSpeed = command.values[1].real;
            request.position = self.position;
            unsigned int packed = command.values[2].bits;
            request.pattern = static_cast<unsigned short>((packed >> 24) & 0x7f);
            request.firstControl = packed & 0xff;
            const unsigned int keep = packed & 0x80000000u;
            request.descriptor = command.values[2].bytes[2];
            request.variant = static_cast<signed char>(command.values[2].bytes[1]);
            request.columns = static_cast<short>(command.values[3].integer);
            self.controlIndex = index + 1;
            ++current;
            request.rows = static_cast<short>(current->values[2].integer);
            request.angle = current->values[0].real;
            request.spread = current->values[1].real;
            request.flags = current->values[3].bits;
            memcpy(request.controls, self.controls, sizeof(request.controls));
            EmitSessionActorRecords(&request);
            ++self.controlIndex;
            if (!keep) continue;
            BeginSessionActorRecordCleanup(record);
            break;
        }
        case 0x200000:
            self.value50c = command.values[2].integer;
            self.controlIndex = index + 1;
            continue;
        case 0x400000:
            self.controlIndex = command.values[2].integer;
            continue;
        case 0x800000:
            self.controlFlags |= 0x800000;
            self.timed[8].magnitude = command.values[0].real;
            self.timed[8].angle = command.values[1].real;
            SetStageTimer(&self.timed[8].time, 0);
            self.timed[8].duration = command.values[2].integer;
            break;
        case 0x1000000:
        {
            RebindRecordSprite(record, command);
            SceneAnimationVmView &vm = self.vm;
            AnimationVmEventCallback callback = vm.callback;
            if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&vm), 2);
            vm.event = 2;
            break;
        }
        case 0x4000000:
        {
            if (command.values[0].real >= 990.0)
            {
                float offset = static_cast<float>(command.values[0].real - 999.0);
                self.angle = AddAngles(SecondaryActorReferenceAngle(&self.position), offset);
            }
            else if (command.values[0].real >= -990.0)
                self.angle = command.values[0].real;
            if (command.values[1].real >= -990.0) self.speed = command.values[1].real;
            reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, self.speed);
            break;
        }
        case 0x2000000:
        {
            self.controlFlags |= 0x2000000;
            self.timed[9].vector.x = command.values[0].real;
            self.timed[9].vector.y = command.values[1].real;
            if (command.values[3].bits & 0x100)
            {
                self.timed[9].vector.x = self.timed[9].vector.x + self.position.x;
                self.timed[9].vector.y = self.position.y + self.timed[9].vector.y;
                self.timed[9].vector.z = self.position.z + self.timed[9].vector.z;
            }
            self.timed[9].magnitude = self.speed;
            self.timed[9].vector.z = 0.0f;
            self.timed[9].duration = command.values[2].integer;
            self.timed[9].limit = command.values[3].bits & 0xff;
            SetStageTimer(&self.timed[9].time, 0);
            self.positionTween.initial = self.position;
            self.positionTween.target = self.timed[9].vector;
            memcpy(&self.positionTween.control1, &g_AnimationExternalVector,
                   sizeof(self.positionTween.control1));
            memcpy(&self.positionTween.control2, &g_AnimationExternalVector,
                   sizeof(self.positionTween.control2));
            self.positionTween.duration = command.values[2].integer;
            self.positionTween.mode = command.values[3].bits & 0xff;
            ResetAnimationVectorTweenTime(reinterpret_cast<AnimationVectorTweenTimeView *>(&self.positionTween));
            break;
        }
        case 0x8000000:
            self.controlFlags |= 0x8000000;
            reinterpret_cast<SessionActorRecordPolarPair *>(&self.timed[10].vector)->SetPolar(command.values[0].real, command.values[1].real);
            self.timed[10].vector.z = 0.0f;
            self.timed[10].angle = command.values[0].real;
            self.timed[10].magnitude = command.values[1].real;
            self.timed[10].duration = command.values[2].integer;
            self.timed[10].time.SetFrame(-1);
            break;
        case 0x10000000:
            if (command.values[2].integer)
                self.vm.flags.value = (self.vm.flags.value & ~0xc0u) | 0x20;
            else
                self.vm.flags.value &= ~0xe0u;
            break;
        case 0x20000000:
            self.controlFlags |= 0x20000000;
            self.timed[11].magnitude = static_cast<float>((static_cast<double>(command.values[0].real) - self.speed) / command.values[2].integer);
            self.timed[11].angle = ResolveControlAngle(self, command.values[1].real);
            SetStageTimer(&self.timed[11].time, 0);
            {
                float magnitude = self.timed[11].magnitude;
                self.timed[11].duration = command.values[2].integer;
                float angle = self.timed[11].angle;
                reinterpret_cast<SessionActorRecordPolarPair *>(&self.timed[11].vector)->SetPolar(angle, magnitude);
                FollowupSound(self);
            }
            break;
        }
        ++self.controlIndex;
    }
}
