#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
LaserAnimationDescriptorView g_LaserAnimationDescriptors[4];
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
namespace
{
SecondaryHostFilesView host;
SecondaryReferenceStateView reference;
SessionActorEmissionRequest captured;
LaserDataInf *active;
SceneAnimationVmView *activeVm;
SessionActorEmissionControl *activeCommands;
int soundCalls, lastSound, positionedCalls, bindCalls, transitionCalls, emissionCalls;
float lastPan;
int boundScript;
int &Index(LaserDataInf *laser)
{ return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(laser) + 0x42c); }
unsigned int &Flags(LaserDataInf *laser)
{ return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(laser) + 0x430); }
float &Speed(LaserDataInf *laser)
{ return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(laser) + 0x74); }
unsigned int &Id(LaserDataInf *laser)
{ return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(laser) + 0x80); }
SessionActorTimedControl &Timed(LaserDataInf *laser, int index)
{ return reinterpret_cast<SessionActorTimedControl *>(reinterpret_cast<unsigned char *>(laser) + 0x84)[index]; }

template<class Laser, int CommandOffset, int SoundOffset, bool Curve> struct Fixture
{
    virtual void Slot00() { assert(false); }
    virtual int Slot04(const void *) { assert(false); return 0; }
    virtual int Slot08() { assert(false); return 0; }
    virtual int Slot0c() { assert(false); return 0; }
    virtual int Unlink() { assert(false); return 0; }
    virtual int Transition(int emit, int protection)
    {
        assert(emit == 0 && protection == 0 && Index(active) == 2);
        ++transitionCalls;
        return 0;
    }
    unsigned char storage[sizeof(Laser) - sizeof(void *)];
    Laser *Reset()
    {
        memset(storage, 0, sizeof(storage));
        Laser *laser = reinterpret_cast<Laser *>(this);
        active = laser;
        activeVm = &laser->firstVm;
        activeCommands = reinterpret_cast<SessionActorEmissionControl *>(reinterpret_cast<unsigned char *>(laser) + CommandOffset);
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(laser) + SoundOffset) = 19;
        laser->position.x = 10; laser->position.y = 20; laser->position.z = 30;
        laser->angle = 0; laser->length = 12;
        Speed(laser) = 7;
        soundCalls = positionedCalls = bindCalls = transitionCalls = emissionCalls = 0;
        return laser;
    }
    void Run()
    {
        Laser *laser = Reset();
        SessionActorEmissionControl *commands = activeCommands;
        commands[0].type = 4; commands[0].values[0].real = 3;
        commands[0].values[1].real = -990; commands[0].values[2].integer = 5;
        Timed(laser, 1).vector.z = 42;
        commands[1] = commands[0]; commands[1].concurrent = 1;
        commands[1].values[1].real = 990;
        commands[2].type = 8; commands[2].values[0].real = 2; commands[2].values[1].real = 0.5f;
        commands[2].values[2].integer = 4;
        laser->Laser::Slot00();
        assert(Index(laser) == (Curve ? 1 : 2) && Flags(laser) == 4);
        assert(Timed(laser,1).duration == 5 && Timed(laser,1).vector.z == 42);
        assert(soundCalls == (Curve ? 0 : 1));
        if (Curve) { assert(Timed(laser,1).angle == 0); Flags(laser) = 0; laser->Laser::Slot00(); }
        assert(Index(laser) == 2 && soundCalls == 1 && lastSound == 19);
        assert(fabs(Timed(laser,1).angle - 1.5707964f) < 0.000001f);
        assert(fabs(Timed(laser,1).vector.y - 3) < 0.000001f);
        assert(Timed(laser,1).time.current == 0 && Timed(laser,1).time.previous == -1);
        Flags(laser) = 0;
        laser->Laser::Slot00();
        assert(Index(laser) == 3 && Flags(laser) == 8 && soundCalls == 2);
        assert(Timed(laser,2).magnitude == 2 && Timed(laser,2).angle == 0.5f && Timed(laser,2).duration == 4);

        laser = Reset(); commands = activeCommands;
        commands[0].type = 1;
        Timed(laser,0).vector.z = 99;
        commands[1].type = 0x10; commands[1].concurrent = -1;
        commands[1].values[0].real = 0.25f; commands[1].values[1].real = -999;
        commands[1].values[2].integer = 12; commands[1].values[3].integer = 3;
        commands[2].type = 0x100; commands[2].concurrent = 1;
        commands[2].values[0].bits = 0x7fc12345u; commands[2].values[2].integer = 3;
        commands[2].values[3].integer = 13;
        commands[3].type = 0x400; commands[3].concurrent = 1;
        commands[3].values[2].integer = 9; commands[3].values[3].integer = 11;
        commands[4].type = 0x1000; commands[4].concurrent = 1; commands[4].values[2].integer = 15;
        commands[5].type = 0x20000; commands[5].concurrent = 1; commands[5].values[2].integer = 2;
        commands[6].type = 0x40000; commands[6].concurrent = 1; commands[6].values[2].integer = 6;
        commands[7].type = 0x800000; commands[7].concurrent = 1;
        commands[7].values[0].real = 8; commands[7].values[1].real = 2;
        commands[7].values[2].integer = 16;
        laser->Laser::Slot00();
        assert(Index(laser) == 8 && Flags(laser) == (0x861111u | (Curve ? 0x400u : 0)));
        assert(Timed(laser,0).vector.z == 0 && Timed(laser,0).time.current == 0);
        assert(Timed(laser,3).magnitude == 7 && Timed(laser,3).angle == 0.25f && Timed(laser,3).limit == 3);
        assert(Timed(laser,3).duration == 12 && Timed(laser,3).count == 0);
        assert(commands[2].values[2].integer == 2 && Timed(laser,4).limit == 2 && Timed(laser,4).count == 13);
        assert(Timed(laser,4).magnitude == 7 && Timed(laser,4).duration == 0);
        assert(Timed(laser,12).time.current == (Curve ? 9 : 0) && Timed(laser,12).duration == (Curve ? 11 : 0));
        assert(Timed(laser,5).time.current == 15 && Timed(laser,5).time.previous == 14);
        assert(Timed(laser,6).time.current == 6 && Timed(laser,7).time.flags == 0);
        assert(Timed(laser,8).magnitude == 8 && Timed(laser,8).angle == 2 && Timed(laser,8).duration == 16);

        laser = Reset(); commands = activeCommands;
        commands[0].type = 0x80000000u;
        commands[1].type = 0x400000; commands[1].values[2].integer = 3;
        commands[2].type = 0x200; commands[2].values[2].integer = 88;
        commands[3].type = 0x200000; commands[3].values[2].bits = 0xdeadbeefu;
        commands[4].type = 0x200; commands[4].values[2].integer = -3;
        commands[5].type = 0x2000;
        commands[6].type = 0x4000; commands[6].values[2].integer = 9;
        commands[7].type = 0x800; commands[7].values[2].integer = 1; commands[7].values[3].integer = 4;
        commands[8].type = 0x10000000; commands[8].values[2].bits = 0x80000000u;
        laser->Laser::Slot00();
        assert(Index(laser) == 9 && Id(laser) == 0xdeadbeefu && laser->protection == -3 && laser->transitionState == 3);
        assert(positionedCalls == 1 && lastSound == 9 && lastPan == 10);
        assert(bindCalls == 1 && boundScript == 104 && (activeVm->flags.value & 0xe0) == 0x20);
        commands[9].type = 0x10000000; commands[9].values[2].integer = 0;
        laser->Laser::Slot00();
        assert(Index(laser) == 10 && (activeVm->flags.value & 0xe0) == 0);
        Index(laser) = 17; commands[17].type = 0x12345;
        laser->Laser::Slot00(); assert(Index(laser) == 18);

        for (int transition = 0; transition < 2; ++transition)
        {
            laser = Reset(); commands = activeCommands;
            commands[0].type = 0x80000;
            commands[0].values[0].real = 4; commands[0].values[1].real = 2;
            commands[0].values[2].bits = 0x03feff07u | (transition ? 0x80000000u : 0);
            commands[0].values[3].integer = 1;
            commands[1].values[0].real = 0.75f; commands[1].values[1].real = 0.125f;
            commands[1].values[2].integer = 1; commands[1].values[3].bits = 0x12345600u;
            commands[2].type = 0x200; commands[2].values[2].integer = 47;
            commands[3].type = 0;
            laser->Laser::Slot00();
            assert(emissionCalls == 1 && transitionCalls == transition && Index(laser) == 3);
            assert(laser->protection == (transition ? 0 : 47));
            assert(captured.position.x == 22 && captured.position.y == 20 && captured.position.z == 0);
            assert(captured.descriptor == 254 && captured.variant == 255 && captured.pattern == 3);
            assert(captured.speed == 4 && captured.minimumSpeed == 2 && captured.angle == 0.75f && captured.spread == 0.125f);
            assert(captured.columns == 1 && captured.rows == 1 && captured.firstControl == 7);
            assert(captured.flags == 0x12345600u && captured.sound == 0 && captured.followupSound == -1);
            assert(!memcmp(captured.controls, commands, sizeof(captured.controls)));
        }
    }
};
}
void __stdcall QueueMenuSound(int sound) { ++soundCalls; lastSound = sound; }
void __stdcall QueuePositionedSound(int sound, float pan) { ++positionedCalls; lastSound = sound; lastPan = pan; }
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{
    assert(this == reinterpret_cast<SceneAnimationFileView *>(host.file) && vm == activeVm);
    assert(vm->unknown498[4] == 16 && vm->unknown498[5] == 16 && vm->color == 0xffffffffu);
    ++bindCalls; boundScript = script;
}
int __stdcall CreateSessionActorRecord(SessionActorFilesStorageView *owner,
    const SessionActorEmissionRequest *request, int column, int row, float)
{
    assert(owner == reinterpret_cast<SessionActorFilesStorageView *>(&host) && column == 0 && row == 0);
    assert(Index(active) == 1);
    captured = *request;
    ++emissionCalls;
    return 0;
}
int main()
{
    g_SecondaryActorFiles = &host;
    host.file = reinterpret_cast<AnimationFileView *>(0x10000);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    reference.position.x = 10; reference.position.y = 100;
    g_LaserAnimationDescriptors[1].script = 100;
    Fixture<LaserLineInf, 0x484, 0x638, false> line;
    Fixture<LaserCurveInf, 0x47c, 0x630, true> curve;
    line.Run(); curve.Run();
    return 0;
}
