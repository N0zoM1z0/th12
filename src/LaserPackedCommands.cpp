#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SessionObjectPolar.hpp"
#include "StageTimerFrame.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SoundEffectEnqueue.hpp"
#include <string.h>

namespace
{
struct LaserCommandFields
{
    unsigned char unknown000[0x74];
    float speed;
    unsigned char unknown078[8];
    unsigned int id;
    SessionActorTimedControl timed[18];
    int index;
    unsigned int flags;
};
typedef char LaserCommandLayout[(offsetof(LaserCommandFields, speed) == 0x74 &&
    offsetof(LaserCommandFields, id) == 0x80 &&
    offsetof(LaserCommandFields, timed) == 0x84 &&
    offsetof(LaserCommandFields, index) == 0x42c &&
    offsetof(LaserCommandFields, flags) == 0x430 &&
    offsetof(LaserCommandFields, timed) + 12 * sizeof(SessionActorTimedControl) == 0x2f4) ? 1 : -1];

template<class Laser, int CommandOffset, int SoundOffset, bool Curve>
__forceinline void DecodeLaserCommands(Laser *laser)
{
    LaserCommandFields &fields = *reinterpret_cast<LaserCommandFields *>(laser);
    SessionActorEmissionControl *commands = reinterpret_cast<SessionActorEmissionControl *>(
        reinterpret_cast<unsigned char *>(laser) + CommandOffset);
    while (fields.index < 18)
    {
        int index = fields.index;
        SessionActorEmissionControl &command = commands[index];
        unsigned int type = command.type;
        if (!type || (!command.concurrent && fields.flags)) return;
        if (Curve && (type & fields.flags)) return;
        if (type == 0x80000000u)
        {
            fields.index = index + 1;
            continue;
        }
        switch (type)
        {
        case 1:
            fields.flags |= 1;
            SetStageTimer(&fields.timed[0].time, 0);
            fields.timed[0].vector.z = 0.0f;
            break;
        case 4:
        {
            fields.flags |= 4;
            SessionActorTimedControl &control = fields.timed[1];
            control.magnitude = command.values[0].real;
            float angle = command.values[1].real;
            if (angle <= -990.0) angle = laser->angle;
            else if (angle >= 990.0) angle = SecondaryActorReferenceAngle(&laser->position);
            control.angle = angle;
            SetStageTimer(&control.time, 0);
            control.duration = command.values[2].integer;
            reinterpret_cast<SessionObjectPolarPair *>(&control.vector)->SetPolar(control.angle, control.magnitude);
            if (fields.index)
            {
                int sound = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(laser) + SoundOffset);
                if (sound >= 0) QueueMenuSound(sound);
            }
            break;
        }
        case 8:
        {
            fields.flags |= 8;
            SessionActorTimedControl &control = fields.timed[2];
            control.magnitude = command.values[0].real;
            control.angle = command.values[1].real;
            SetStageTimer(&control.time, 0);
            control.duration = command.values[2].integer;
            if (fields.index)
            {
                int sound = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(laser) + SoundOffset);
                if (sound >= 0) QueueMenuSound(sound);
            }
            break;
        }
        case 0x10:
        case 0x20:
        case 0x40:
        {
            fields.flags |= type;
            SessionActorTimedControl &control = fields.timed[3];
            control.angle = command.values[0].real;
            control.magnitude = command.values[1].real > -999.0 ? command.values[1].real : fields.speed;
            control.time.SetFrame(-1);
            control.duration = command.values[2].integer;
            control.limit = command.values[3].integer;
            control.count = 0;
            break;
        }
        case 0x100:
            if (command.values[2].integer > 0)
            {
                fields.flags |= type;
                SessionActorTimedControl &control = fields.timed[4];
                control.magnitude = command.values[0].real > 0.0f ? command.values[0].real : fields.speed;
                --command.values[2].integer;
                control.limit = command.values[2].integer;
                control.duration = 0;
                control.count = command.values[3].integer;
            }
            break;
        case 0x200:
            laser->protection = command.values[2].integer;
            break;
        case 0x400:
            if (Curve)
            {
                fields.flags |= type;
                SetStageTimer(&fields.timed[12].time, command.values[2].integer);
                fields.timed[12].duration = command.values[3].integer;
            }
            break;
        case 0x800:
        {
            int script = g_LaserAnimationDescriptors[command.values[2].integer].script + command.values[3].integer;
            SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
            SceneAnimationVmView &vm = laser->firstVm;
            vm.Reset();
            vm.unknown498[5] = 16;
            vm.unknown498[4] = 16;
            file->BindScript(&vm, script);
            break;
        }
        case 0x1000:
        {
            fields.flags |= type;
            int frame = command.values[2].integer;
            AssignStageTimerFrame(&fields.timed[5].time, frame);
            break;
        }
        case 0x2000:
            laser->transitionState = 3;
            break;
        case 0x4000:
            QueuePositionedSound(command.values[2].integer, laser->position.x);
            break;
        case 0x20000:
            fields.flags |= 0x20000;
            SetStageTimer(&fields.timed[6].time, command.values[2].integer);
            break;
        case 0x40000:
            fields.flags |= 0x40000;
            // Both selectors really address the same +1BC timer.
            SetStageTimer(&fields.timed[6].time, command.values[2].integer);
            break;
        case 0x80000:
        {
            SessionActorEmissionRequest request;
            reinterpret_cast<SessionObjectPolarPair *>(&request.position)->SetPolar(laser->angle, laser->length);
            request.position.x = laser->position.x + request.position.x;
            request.position.y = laser->position.y + request.position.y;
            request.position.z = 0.0f;
            unsigned int packed = command.values[2].bits;
            request.pattern = static_cast<unsigned short>((packed >> 24) & 0x7f);
            request.descriptor = command.values[2].bytes[2];
            request.variant = command.values[2].bytes[1];
            request.columns = static_cast<short>(command.values[3].integer);
            request.speed = command.values[0].real;
            request.minimumSpeed = command.values[1].real;
            ++fields.index;
            const SessionActorEmissionControl &next = *(&command + 1);
            request.angle = next.values[0].real;
            request.spread = next.values[1].real;
            request.rows = static_cast<short>(next.values[2].integer);
            request.flags = next.values[3].bits;
            request.firstControl = packed & 0xff;
            memcpy(request.controls, commands, sizeof(request.controls));
            EmitSessionActorRecords(&request);
            ++fields.index;
            if (!(packed & 0x80000000u)) continue;
            laser->Transition(0, 0);
            break;
        }
        case 0x200000:
            fields.id = command.values[2].bits;
            fields.index = index + 1;
            continue;
        case 0x400000:
            fields.index = command.values[2].integer;
            continue;
        case 0x800000:
            fields.flags |= 0x800000;
            fields.timed[8].magnitude = command.values[0].real;
            fields.timed[8].angle = command.values[1].real;
            fields.timed[8].time.SetFrame(-1);
            fields.timed[8].duration = command.values[2].integer;
            break;
        case 0x10000000:
            if (command.values[2].integer)
                laser->firstVm.flags.value = (laser->firstVm.flags.value & 0xffffff3f) | 0x20;
            else
                laser->firstVm.flags.value &= 0xffffff1f;
            break;
        }
        ++fields.index;
    }
}
}

void LaserLineInf::Slot00()
{
    DecodeLaserCommands<LaserLineInf, 0x484, 0x638, false>(this);
}

void LaserCurveInf::Slot00()
{
    DecodeLaserCommands<LaserCurveInf, 0x47c, 0x630, true>(this);
}
