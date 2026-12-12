#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SecondaryReferenceState.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Synthetic data inputs, not canonical descriptor/script ownership.
int g_SessionActorCleanupScripts[4] = {41, 43, 47, 53};
SecondaryActorReferencesView *g_SecondaryActorReferences;
extern SoundManagerQueueView g_SoundManagerQueue;
extern SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[];
extern RandomStateView g_TextRandomState;

namespace
{
struct ScriptCommand { AnimationVmInstruction header; AnimationVmOperand operands[2]; };
struct Fixture
{
    SessionActorFilesStorageView *owner;
    SceneAnimationFileView file;
    AnimationChunkHeaderView header;
    AnimationSpriteView sprites[3];
    ScriptCommand program[3];
    unsigned char *scripts[97];
    SecondaryReferenceStateView *reference;
    float alternateScale;
    Fixture() : owner(static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(SessionActorFilesStorageView)))), alternateScale(0.5f)
    {
        assert(owner); g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(owner);
        memset(&file, 0, sizeof(file)); memset(&header, 0, sizeof(header));
        memset(sprites, 0, sizeof(sprites)); memset(program, 0, sizeof(program));
        program[0].header.opcode = 3;
        program[1].header.opcode = 6; program[1].header.references = 1;
        program[1].operands[0].integer = 10000; program[1].operands[1].integer = 35;
        program[2].header.opcode = 2;
        for (int i = 0; i < 3; ++i)
        {
            program[i].header.byteSize = sizeof(ScriptCommand);
            sprites[i].width = static_cast<float>(13 + i * 5); sprites[i].height = 19;
            sprites[i].textureWidth = sprites[i].textureHeight = 256;
        }
        for (int i = 0; i < 97; ++i) scripts[i] = reinterpret_cast<unsigned char *>(program);
        file.scripts = scripts; file.data = &header; file.sprites = sprites; file.index = 4;
        owner->file = reinterpret_cast<AnimationFileView *>(&file);
        reference = static_cast<SecondaryReferenceStateView *>(calloc(1, sizeof(*reference))); assert(reference);
        g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(reference);
        g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
        InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
        InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
        Reset(0);
    }
    ~Fixture()
    {
        g_MainRuntime.flags = 0;
        free(owner); g_SecondaryActorFiles = NULL;
        free(g_RenderBatch); g_RenderBatch = NULL;
        free(reference); g_SecondaryActorReferences = NULL;
        DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
        DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    }
    SessionActorEmissionDescriptor &Descriptor(int row)
    { return *reinterpret_cast<SessionActorEmissionDescriptor *>(&g_LaserAnimationDescriptors[row]); }
    void Reset(int locked)
    {
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        // Prepared existing pool storage is an input fixture. Native host
        // initialization/callback registration is a separate gate. The actual
        // emission owners perform all subsequent selection/publication.
        memset(owner->records, 0, sizeof(owner->records));
        owner->nextRecord = owner->records; owner->records[2000].state532 = 5;
        reinterpret_cast<SessionActorEmissionHostFields *>(owner)->minimumDistanceSquared = 0;
        memset(g_RenderBatch, 0, 0x88ed54);
        memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
        for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
        for (int i = 0; i < 60; ++i) g_SoundEffectEnqueueDescriptors[i].enqueueValue = 7 + i;
        memset(g_LaserAnimationDescriptors, 0, 2 * sizeof(LaserAnimationDescriptorView));
        for (int row = 0; row < 2; ++row)
        {
            SessionActorEmissionDescriptor &descriptor = Descriptor(row);
            descriptor.script = row;
            for (int variant = 0; variant < 3; ++variant)
            for (int sprite = 0; sprite < 3; ++sprite)
                descriptor.spriteWords[variant][sprite] = row ? 2 : variant;
            descriptor.extent = static_cast<float>(8 + row * 4);
            descriptor.metadataScript = 74 + row; descriptor.cleanupMode = 0;
        }
        file.busy = 0; file.unknown130 = 0;
        reference->position.x = 50; reference->position.y = 40; reference->position.z = 0;
        g_TextRandomState.seed = 0x5678; g_TextRandomState.calls = 0;
    }
    SessionActorRecordEmissionFields &Record()
    {
        SessionActorRecordEmissionFields &r = EmissionFields(owner->records);
        memset(&r, 0, sizeof(r)); r.vm.Reset();
        r.position.x = 30; r.position.y = 40; r.position.z = 0.1f;
        r.speed = 3; r.angle = 0.25f; r.velocity.z = 7;
        r.followupSound = r.cleanupScript = -1; r.state = 1; r.flags = 3;
        return r;
    }
    void Run(SessionActorRecordEmissionFields &r, unsigned int type, float a = 2,
        float b = 0.5f, int c = 11, int d = 17)
    {
        SessionActorEmissionControl &command = r.controls[r.controlIndex];
        command.type = type; command.concurrent = 1;
        command.values[0].real = a; command.values[1].real = b;
        command.values[2].integer = c; command.values[3].integer = d;
        UpdateSessionActorRecordControls(owner->records);
    }
};
void Near(float actual, double expected) { assert(fabs(actual - expected) < 0.00001); }
void FactoryExamples(Fixture &f, int locked)
{
    // Independent values from the native float-pi pattern definitions.
    const float expectedAngles[] = {0.75f, -0.25f, -2.4387903f, 2.8443952f, -1.3915929f, -2.3915927f};
    for (int pattern = 0; pattern < 9; ++pattern)
    {
        f.Reset(locked);
        SessionActorEmissionRequest request;
        request.position.x = 30; request.position.y = 40; request.position.z = 81;
        request.angle = 0.25f; request.spread = 0.5f; request.speed = 6; request.minimumSpeed = 2;
        request.columns = 3; request.rows = 2; request.pattern = static_cast<unsigned short>(pattern);
        request.variant = 1; request.flags = 0x100000; request.followupSound = 19;
        SessionActorRecordEmissionFields &r = EmissionFields(f.owner->records);
        r.velocity.z = 7; r.firstTime.flags = 0x81; r.firstTime.scale = &f.alternateScale;
        assert(CreateSessionActorRecord(f.owner, &request, 1, 1, 1.0f) == 0);
        assert(r.state == 1 && r.position.x == 30 && r.position.y == 40 && r.position.z == 0.1f);
        if (pattern < 6) Near(r.angle, expectedAngles[pattern]);
        if (pattern == 7) Near(r.angle, 2.8443952);
        if (pattern != 7 && pattern != 8) assert(r.speed == 4);
        else assert(r.speed >= 2 && r.speed < 6);
        assert(g_TextRandomState.calls == static_cast<unsigned int>(pattern == 6 || pattern == 7 ? 2 : pattern == 8 ? 4 : 0));
        if (pattern == 6 || pattern == 8) assert(r.angle >= 0.25f && r.angle <= 0.5f);
        assert(r.velocity.z == 7 && r.width == 8 && r.height == 8 && r.protection == 10);
        assert(r.firstTime.previous == -1 && r.firstTime.current == 0 && r.firstTime.fraction == 0);
        assert(r.firstTime.flags == 0x81 && r.firstTime.scale == &f.alternateScale);
        assert(r.secondTime.flags == 1 && r.secondTime.scale == &g_AnimationTimeScale);
        assert(r.followupSound == 19 && r.metadataScript == 74 && r.cleanupScript == 6);
        assert(r.controlFlags == 0 && r.initialControlFlags == request.flags && r.controlIndex == 0);
        AnimationVmExecutionView &vm = *reinterpret_cast<AnimationVmExecutionView *>(&r.vm);
        assert(vm.spriteId == 1 && vm.sprite == &f.sprites[1] && vm.integers[0] == 35);
        assert(vm.spriteSelector == SelectSessionActorRecordSprite && vm.unknown4b0 == reinterpret_cast<unsigned int>(f.owner->records));
        assert(vm.event == 2 && f.owner->nextRecord == f.owner->records + 1);
        assert(reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts == 1);
        assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    }
    for (unsigned int mode = 0; mode < 6; ++mode)
    {
        f.Reset(locked); f.Descriptor(0).cleanupMode = mode;
        SessionActorEmissionRequest request; request.variant = 1;
        EmissionFields(f.owner->records).cleanupScript = 83;
        assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0));
        const int expected[] = {6, 43, -1, 16, 6, 83};
        assert(EmissionFields(f.owner->records).cleanupScript == expected[mode]);
        assert(!!(EmissionFields(f.owner->records).flags & 0x10) == (mode == 2));
    }
    f.Reset(locked);
    SessionActorEmissionRequest request; request.angle = 0; request.speed = 3;
    request.position.x = 50; request.position.y = 40; request.offsetRadius = 2;
    reinterpret_cast<SessionActorEmissionHostFields *>(f.owner)->minimumDistanceSquared = 10;
    assert(CreateSessionActorRecord(f.owner, &request, 0, 0, 0) == -1);
    assert(!f.owner->records[0].state532 && f.owner->nextRecord == f.owner->records);
    assert(EmissionFields(f.owner->records).position.x == 52 && EmissionFields(f.owner->records).position.z == 0.1f);
    assert(!reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts);
    request.position.x = 30;
    assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0));
    for (int i = 0; i < 2000; ++i) f.owner->records[i].state532 = 1;
    f.owner->nextRecord = f.owner->records + 1999;
    assert(CreateSessionActorRecord(f.owner, &request, 0, 0, 0) == 1);
    assert(f.owner->nextRecord == f.owner->records + 1999 && f.owner->records[2000].state532 == 5);
    f.owner->records[0].state532 = 0;
    assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0) && f.owner->nextRecord == f.owner->records + 1);
    f.owner->records[1999].state532 = 0; f.owner->nextRecord = f.owner->records + 1999;
    assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0) && f.owner->nextRecord == f.owner->records);

    f.Reset(locked);
    request.offsetRadius = 0; request.position.x = 30; request.position.y = 40;
    request.controls[0].type = 2; request.controls[0].values[2].integer = 2;
    EmissionFields(f.owner->records).velocity.z = 7;
    assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0));
    SessionActorRecordEmissionFields &special = EmissionFields(f.owner->records);
    assert(special.state == 2 && special.vm.event == 9 && special.controlIndex == 1);
    Near(special.position.x, 18); Near(special.position.y, 40); Near(special.position.z, -27.9);
    f.Reset(locked); request.controls[0].values[2].bits = 0x7fffffffu;
    EmissionFields(f.owner->records).velocity.z = 7;
    assert(!CreateSessionActorRecord(f.owner, &request, 0, 0, 0));
    assert(EmissionFields(f.owner->records).vm.event == 6); // Native low-word add7, independent of the high word.
    printf("emission factory lock %d passed\n", locked); fflush(stdout);
}
int cleanupCallbacks;
void __fastcall ObserveControlCleanup(AnimationEventVmView *vm, int event)
{
    assert(event == 1 && vm->event == 17);
    SessionActorRecordEmissionFields &r = *reinterpret_cast<SessionActorRecordEmissionFields *>(
        reinterpret_cast<unsigned char *>(vm) - 8);
    assert(r.state == 3 && r.controlIndex == 0);
    r.controlIndex = 5; ++cleanupCallbacks;
}
void ControlExamples(Fixture &f, int locked)
{
    f.Reset(locked); SessionActorRecordEmissionFields &r = f.Record();
    unsigned char snapshot[sizeof(r)]; memcpy(snapshot, &r, sizeof(r));
    UpdateSessionActorRecordControls(f.owner->records); assert(!memcmp(snapshot, &r, sizeof(r)));
    r.controls[0].type = 0x200; r.controls[0].values[2].integer = 31; r.controlFlags = 1;
    UpdateSessionActorRecordControls(f.owner->records); assert(!r.controlIndex && !r.filter);
    r.controls[0].concurrent = static_cast<int>(0x80000000u);
    UpdateSessionActorRecordControls(f.owner->records); assert(r.controlIndex == 1 && r.filter == 31);
    f.Record(); r.controlFlags = 4; r.controls[0].type = 4; r.controls[0].concurrent = 1;
    UpdateSessionActorRecordControls(f.owner->records); assert(!r.controlIndex && !r.timed[1].magnitude);
    f.Record(); f.Run(r, 0x80000000); assert(r.controlIndex == 1 && !r.controlFlags);
    f.Record(); f.Run(r, 0x80); assert(r.controlIndex == 1 && !r.controlFlags);
    f.Record(); f.Run(r, 1); assert(r.controlFlags == 1 && r.controlIndex == 1 && r.timed[0].time.previous == -1);
    f.Record(); f.Run(r, 4, 2, -990); assert(r.timed[1].angle == 0.25f && r.timed[1].duration == 11);
    Near(r.timed[1].vector.x, 1.93782484); Near(r.timed[1].vector.y, 0.49480792);
    f.Record(); r.controlIndex = 1; r.followupSound = 17; f.Run(r, 8);
    assert(r.timed[2].magnitude == 2 && r.timed[2].angle == 0.5f && r.timed[2].duration == 11);
    assert(g_SoundManagerQueue.effects.ids[0] == 17 && g_SoundManagerQueue.effects.counts[0] == 1);
    for (unsigned int type = 0x10; type <= 0x40; type *= 2)
    {
        f.Record(); f.Run(r, type, 990, -999);
        assert(r.controlFlags == type && r.timed[3].magnitude == 3 && r.timed[3].angle == 0);
        assert(r.timed[3].duration == 11 && r.timed[3].limit == 17 && r.timed[3].count == 0);
    }
    SessionActorEmissionValue nan; nan.bits = 0x7fc01234;
    f.Record(); f.Run(r, 0x10, 0.25f, nan.real); assert(r.timed[3].magnitude == 3);
    f.Record(); f.Run(r, 4, 2, nan.real); assert(_isnan(r.timed[1].angle));
    f.Record(); r.timed[4].time.previous = 73; r.timed[4].duration = 5;
    r.timed[4].vector.z = -4.0f; f.Run(r, 0x100);
    const SessionActorTimedControl &bounce = r.timed[4];
    assert(bounce.magnitude == 2 && bounce.time.previous == 73 && bounce.vector.z == -4.0f);
    assert(bounce.duration == 0 && bounce.limit == 11 && bounce.count == 17);
    f.Record(); f.Run(r, 0x200, 2, 0.5f, -47); assert(r.filter == -47);
    f.Record(); f.Run(r, 0x400, 2, 0.5f, -5, 9);
    assert(r.timed[12].time.current == -5 && r.timed[12].time.previous == -6 && r.timed[12].duration == 9);
    for (int notify = 0; notify < 2; ++notify)
    {
        f.Record(); f.Descriptor(1).cleanupMode = 5; f.Run(r, notify ? 0x1000000 : 0x800, 0, 0, 1, 0);
        assert(r.descriptor == 1 && r.variant == 0 && r.width == 12 && r.height == 12 && r.cleanupScript == 12);
        assert(r.vm.spriteId == 2 && r.vm.sprite == &f.sprites[2] && r.vm.event == (notify ? 2 : 0));
    }
    f.Record(); f.Run(r, 0x1000, 0, 0, 7); assert(r.timed[5].time.current == 7);
    f.Record(); r.vm.callback = ObserveControlCleanup; r.vm.event = 17;
    f.Run(r, 0x2000); assert(r.state == 3 && r.vm.event == 1 && r.controlIndex == 6 && cleanupCallbacks == locked + 1);
    f.Record(); f.Run(r, 0x4000, 0, 0, 18);
    assert(g_SoundManagerQueue.effects.ids[1] == 18 && g_SoundManagerQueue.effects.pans[1][0] == 156);
    f.Record(); f.Run(r, 0x20000, 0, 0, 3); assert(r.timed[6].time.current == 3);
    f.Record(); f.Run(r, 0x40000, 0, 0, 5); assert(r.timed[7].time.current == 5);
    f.Record(); f.Run(r, 0x200000, 0, 0, 9); assert(r.value50c == 9 && r.controlIndex == 1);
    f.Record(); f.Run(r, 0x400000, 0, 0, 3); assert(r.controlIndex == 3);
    f.Record(); f.Run(r, 0x800000, 2, 0.5f, 13);
    assert(r.timed[8].magnitude == 2 && r.timed[8].angle == 0.5f && r.timed[8].duration == 13);
    unsigned int savedControl[3];
    const unsigned int liveControl[3] = {0x80000000u, 0x7f812345u, 0x3f000000u};
    memcpy(savedControl, &g_AnimationExternalVector, sizeof(savedControl));
    memcpy(&g_AnimationExternalVector, liveControl, sizeof(liveControl));
    f.Record(); f.Run(r, 0x2000000, 2, 3, 9, 0x103);
    assert(r.positionTween.initial.x == 30 && r.positionTween.initial.y == 40 && r.positionTween.target.x == 32 && r.positionTween.target.y == 43);
    assert(r.positionTween.target.z == 0 && r.positionTween.duration == 9 && r.positionTween.mode == 3);
    assert(!memcmp(&r.positionTween.control1, liveControl, sizeof(CameraVector)));
    assert(!memcmp(&r.positionTween.control2, liveControl, sizeof(CameraVector)));
    assert(r.positionTween.time.previous == -1 && r.positionTween.time.current == 0);
    memcpy(&g_AnimationExternalVector, savedControl, sizeof(savedControl));
    f.Record(); f.Run(r, 0x4000000, 999, 5); assert(r.angle == 0 && r.speed == 5 && r.velocity.x == 5 && r.velocity.y == 0 && r.velocity.z == 7);
    f.Record(); f.Run(r, 0x4000000, nan.real, nan.real); assert(r.angle == 0.25f && r.speed == 3);
    f.Record(); r.timed[10].time.flags = 0x81; r.timed[10].time.scale = &f.alternateScale;
    f.Run(r, 0x8000000, 0.5f, 2, 7);
    assert(r.timed[10].angle == 0.5f && r.timed[10].magnitude == 2 && r.timed[10].duration == 7);
    assert(r.timed[10].time.flags == 0x81 && r.timed[10].time.scale == &f.alternateScale && r.timed[10].time.previous == -1);
    f.Record(); r.vm.flags.value = 0xffffffffu; f.Run(r, 0x10000000, 0, 0, static_cast<int>(0x80000000u)); assert(r.vm.flags.value == 0xffffff3fu);
    f.Record(); r.vm.flags.value = 0xffffffffu; f.Run(r, 0x10000000, 0, 0, 0); assert(r.vm.flags.value == 0xffffff1fu);
    f.Record(); f.Run(r, 0x20000000, 9, 990, 2);
    assert(r.timed[11].magnitude == 3 && r.timed[11].angle == 0 && r.timed[11].duration == 2 && r.timed[11].vector.x == 3);
    f.Record(); f.Run(r, 0x20000000, 9, 0.25f, 0); assert(!_finite(r.timed[11].magnitude));

    // Both timed polar cases run in one pass and use their own prepared arguments.
    f.Record(); r.controlIndex = 1; r.followupSound = 17;
    r.controls[1].type = 4;
    r.controls[1].values[0].real = 2;
    r.controls[1].values[1].real = -990;
    r.controls[1].values[2].integer = 11;
    r.controls[2].type = 0x20000000u;
    r.controls[2].concurrent = 1;
    r.controls[2].values[0].real = 9;
    r.controls[2].values[1].real = 990;
    r.controls[2].values[2].integer = 2;
    const int soundCount = g_SoundManagerQueue.effects.counts[0];
    UpdateSessionActorRecordControls(f.owner->records);
    assert(r.controlIndex == 3 && r.controlFlags == 0x20000004u);
    assert(r.timed[1].magnitude == 2 && r.timed[1].angle == 0.25f && r.timed[1].duration == 11);
    Near(r.timed[1].vector.x, 1.93782484); Near(r.timed[1].vector.y, 0.49480792);
    assert(r.timed[11].magnitude == 3 && r.timed[11].angle == 0 && r.timed[11].duration == 2);
    assert(r.timed[11].vector.x == 3 && r.timed[11].vector.y == 0);
    assert(g_SoundManagerQueue.effects.ids[0] == 17 && g_SoundManagerQueue.effects.counts[0] == soundCount + 2);
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    printf("emission controls lock %d passed\n", locked); fflush(stdout);
}
void RecursiveExamples(Fixture &f, int locked)
{
    for (int cleanup = 0; cleanup < 2; ++cleanup)
    {
        f.Reset(locked); f.Descriptor(0).cleanupMode = 2;
        SessionActorEmissionRequest request;
        request.position.x = 30; request.position.y = 40; request.speed = 3;
        request.columns = request.rows = 1; request.pattern = 1;
        request.controls[0].type = 0x80000; request.controls[0].concurrent = 1;
        request.controls[0].values[0].real = 4; request.controls[0].values[1].real = 2;
        request.controls[0].values[2].bits = 0x01000002u | (cleanup ? 0x80000000u : 0);
        request.controls[0].values[3].integer = 2;
        request.controls[1].values[0].real = 0.25f; request.controls[1].values[1].real = 0.5f;
        request.controls[1].values[2].integer = 1; request.controls[1].values[3].bits = 0x80;
        request.controls[2].type = 0x200; request.controls[2].concurrent = 1; request.controls[2].values[2].integer = 13;
        assert(EmitSessionActorRecords(&request) == 0);
        assert(EmissionFields(f.owner->records).controlIndex == 3);
        assert(EmissionFields(f.owner->records).filter == (cleanup ? 0 : 13));
        assert(f.owner->records[0].state532 == (cleanup ? 3 : 1));
        for (int i = 1; i < 3; ++i)
        {
            SessionActorRecordEmissionFields &child = EmissionFields(f.owner->records + i);
            assert(child.state == 1 && child.filter == 13 && child.controlIndex == 3 && child.speed == 4);
            assert(child.initialControlFlags == 0x80 && child.followupSound == -1);
            assert(child.position.x == 30 && child.position.y == 40 && child.vm.spriteId == 0);
            assert(reinterpret_cast<AnimationVmExecutionView *>(&child.vm)->integers[0] == 35);
        }
        assert(f.owner->nextRecord == f.owner->records + 1); // Outer publication overwrites the nested cursor3.
        assert(g_SoundManagerQueue.effects.ids[0] == 0 && g_SoundManagerQueue.effects.counts[0] == 1);
        assert(reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts == 3);
    }
    f.Reset(locked);
    SessionActorEmissionRequest empty; empty.flags = 0x80; empty.sound = 22; empty.position.x = -96;
    empty.rows = -1; empty.columns = 3;
    assert(!EmitSessionActorRecords(&empty) && !f.owner->records[0].state532);
    assert(g_SoundManagerQueue.effects.ids[0] == 22 && g_SoundManagerQueue.effects.pans[0][0] == -500);
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    printf("emission recursion lock %d passed\n", locked); fflush(stdout);
}
}

void SessionActorEmissionExamples()
{
    Fixture fixture;
    for (int locked = 0; locked < 2; ++locked)
    {
        FactoryExamples(fixture, locked);
        ControlExamples(fixture, locked);
        RecursiveExamples(fixture, locked);
    }
}
