#include "SecondaryActorRecordTransforms.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale = 1.0f;
LaserAnimationDescriptorView g_LaserAnimationDescriptors[32];
int g_SessionActorCleanupScripts[16];
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
SoundManagerQueueView g_SoundManagerQueue;
ActorInstructionPair g_ActorInstructionExternalPair;

namespace
{
SecondaryActorConstructionState *state;
SessionActorFilesStorageView *files;
SecondaryReferenceStateView *reference;
SceneVmRegistryView *renderer;
SceneAnimationVmView *primary;
SceneAnimationFileView *file;
unsigned char script;
unsigned char *scripts[164];
int primaryCalls, bindingCalls, eventCalls, cleanupCalls;

template<class T> T &At(void *pointer, unsigned int offset)
{
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(pointer) + offset);
}
SessionActorRecordEmissionFields &Record(int index)
{
    return EmissionFields(&files->records[index]);
}
SessionActorEmissionDescriptor &Descriptor(int index)
{
    return *reinterpret_cast<SessionActorEmissionDescriptor *>(&g_LaserAnimationDescriptors[index]);
}
void __fastcall Event(AnimationEventVmView *vm, int event)
{
    assert(event == 2 && vm->event == 77);
    ++eventCalls;
}
void ResetRecords()
{
    memset(files, 0, sizeof(*files));
    memset(state, 0, sizeof(*state));
    memset(reference, 0, sizeof(*reference));
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i)
        g_SoundManagerQueue.effects.ids[i] = -1;
    files->file = reinterpret_cast<AnimationFileView *>(file);
    state->meshProgress = 42.0f;
    primaryCalls = bindingCalls = eventCalls = cleanupCalls = 0;
    renderer->executedScripts = 0;
}
void Active(int index, float x, float y, bool inside, short variant)
{
    SessionActorRecordEmissionFields &fields = Record(index);
    fields.flags = 0x11;
    fields.state = 1;
    fields.position.x = x;
    fields.position.y = y;
    fields.position.z = 9;
    fields.value540 = inside ? 1 : 0;
    fields.variant = variant;
    fields.descriptor = inside ? 27 : 3;
    fields.cleanupScript = 91;
    fields.speed = 4;
    fields.velocity.z = 7;
    fields.vm.layer = 23;
}
void Converted(int index, bool inside, short variant, int mode)
{
    SessionActorRecordEmissionFields &fields = Record(index);
    assert(fields.value540 == static_cast<int>(inside));
    assert(fields.descriptor == (inside ? 27 : 3));
    assert(fields.variant == variant && fields.state == 1);
    float extent = inside ? static_cast<float>(14.0 * 1.2000000476837158) : 6.0f;
    assert(fields.width == extent && fields.height == extent);
    assert(fields.vm.scriptId == (inside ? 163 : 38));
    assert(fields.vm.event == 2 && fields.vm.layer == 23);
    assert(fields.vm.file == file && fields.vm.instruction == &script);
    AnimationVmExecutionView &vm = *reinterpret_cast<AnimationVmExecutionView *>(&fields.vm);
    assert(vm.spriteSelector == SelectSessionActorRecordSprite);
    assert(vm.unknown4b0 == reinterpret_cast<unsigned int>(&files->records[index]));
    int expected = mode == 0 ? variant * 2 + 4 :
        mode == 1 ? g_SessionActorCleanupScripts[variant] :
        mode == 2 ? -1 : mode == 3 ? 16 : mode == 4 ? 6 : 91;
    assert(fields.cleanupScript == expected);
    assert(fields.flags == (mode == 2 ? 0x11u : 1u));
    assert(fields.position.z == 9 && fields.speed == 4 && fields.velocity.z == 7);
}
void Transform()
{
    for (int mode = 0; mode < 6; ++mode)
    {
        ResetRecords();
        Descriptor(3).cleanupMode = Descriptor(27).cleanupMode = mode;
        Active(0, 0, 0, false, 6);
        Active(1, 3, 4, false, 13);
        Active(2, 9, 0, false, 2);
        Active(3, 10, 0, true, 1); // equality belongs to the outside branch
        Active(4, 11, 0, true, 3);
        Active(5, -11, 0, true, 0);
        Active(6, 10, 0, false, 6);
        Active(7, 0, 0, true, 1);
        Active(8, 0, 0, false, 6); Record(8).flags = 0;
        Active(9, 0, 0, false, 6); Record(9).state = 2;
        Active(1999, 0, 0, false, 6);
        Active(2000, 0, 0, false, 6);
        unsigned char untouched[5][sizeof(SessionActorFileRecordView)];
        for (int i = 0; i < 4; ++i)
            memcpy(untouched[i], &files->records[6 + i], sizeof(untouched[i]));
        memcpy(untouched[4], &files->records[2000], sizeof(untouched[4]));
        assert(TransformSecondaryRecordsInMesh(state) == 0);
        Converted(0, true, 1, mode); Converted(1, true, 3, mode); Converted(2, true, 0, mode);
        Converted(3, false, 6, mode); Converted(4, false, 13, mode); Converted(5, false, 2, mode);
        Converted(1999, true, 1, mode);
        for (int i = 0; i < 4; ++i)
            assert(!memcmp(untouched[i], &files->records[6 + i], sizeof(untouched[i])));
        assert(!memcmp(untouched[4], &files->records[2000], sizeof(untouched[4])));
        assert(primaryCalls == 1 && bindingCalls == 7 && eventCalls == 7 && renderer->executedScripts == 7);
        assert(g_SoundManagerQueue.effects.ids[0] == 40 && g_SoundManagerQueue.effects.counts[0] == 4);
        assert(g_SoundManagerQueue.effects.pans[0][1] == static_cast<int>(3.0 * 1000 / 192));
        assert(TransformSecondaryRecordsInMesh(state) == 0);
        assert(primaryCalls == 2 && bindingCalls == 7 && eventCalls == 7);
        assert(g_SoundManagerQueue.effects.counts[0] == 4);
    }
}
void MeshRounding()
{
    ResetRecords();
    Descriptor(3).cleanupMode = Descriptor(27).cleanupMode = 0;
    // The unrounded XY sum is slightly below 100, but its float
    // publication is 100. The native outside branch includes equality.
    Active(0, 9.999999046325684f, 0.0042f, true, 1);
    Active(1, 9.999999046325684f, 0.0042f, false, 6);
    assert(TransformSecondaryRecordsInMesh(state) == 0);
    Converted(0, false, 6, 0);
    assert(Record(1).value540 == 0 && Record(1).cleanupScript == 91);
    assert(bindingCalls == 1 && eventCalls == 1);

    ResetRecords();
    // Rounding radius-minus-32 to float first would produce -32 exactly.
    // The native wide radius instead puts x=32 strictly inside.
    state->meshProgress = -0.000001f;
    Active(0, 32, 0, false, 6);
    assert(TransformSecondaryRecordsInMesh(state) == 0);
    Converted(0, true, 1, 0);
    assert(bindingCalls == 1 && eventCalls == 1);
}
void DistanceRounding()
{
    ResetRecords();
    Descriptor(3).cleanupMode = Descriptor(27).cleanupMode = 0;
    // Both wide distances are below 100; only the second rounds to 100.
    const float x = 9.999999046325684f;
    const float yInside = 0.0038f, yBoundary = 0.004f;
    const double inside = static_cast<double>(x)*x + static_cast<double>(yInside)*yInside;
    const double boundary = static_cast<double>(x)*x + static_cast<double>(yBoundary)*yBoundary;
    volatile float roundedInside = static_cast<float>(inside);
    volatile float roundedBoundary = static_cast<float>(boundary);
    assert(inside < 100 && boundary < 100 && roundedInside < 100 && roundedBoundary == 100);
    Active(0, x, yInside, true, 1);
    Active(1, x, yBoundary, true, 1);
    Active(2, x, yInside, false, 6);
    Active(3, x, yBoundary, false, 6);
    assert(TransformSecondaryRecordsInMesh(state) == 0);
    assert(Record(0).value540 == 1 && Record(3).value540 == 0);
    Converted(1, false, 6, 0);
    Converted(2, true, 1, 0);
    assert(bindingCalls == 2 && eventCalls == 2);

    // A NaN radius makes the ordered outside predicate false.
    ResetRecords();
    unsigned int nan = 0x7fc12345u;
    memcpy(&state->meshProgress, &nan, sizeof(nan));
    Active(0, 100, 0, false, 6);
    assert(TransformSecondaryRecordsInMesh(state) == 0);
    Converted(0, true, 1, 0);
}
void Motion()
{
    ResetRecords();
    state->world.position.x = 3; state->world.position.y = 4; state->world.position.z = 30;
    reference->position.z = 12;
    At<int>(state, 0x23c) = 1;
    At<float>(state, 0x24c) = 10;
    At<float>(state, 0x258) = 2;
    Active(0, 3, 4, false, 6);
    Active(1, 6, 8, false, 6); // half-radius equality does not clean up
    Active(2, 9, 4, false, 6);
    Active(3, 3, 4, true, 1); // descriptor 27 is not selected
    Active(4, 3, 4, false, 6); Record(4).state = 2;
    Active(1999, 3, 5, false, 6);
    Active(2000, 3, 5, false, 6);
    for (int i = 0; i < 3; ++i) Record(i).angle = 0.5f + i * 0.25f;
    assert(AdjustSecondaryRecordMotion(state) == 0);
    assert(reference->quantizedX == 153 && reference->quantizedY == 204);
    assert(reference->position.x == 153.0f / 128 && reference->position.y == 204.0f / 128);
    assert(reference->position.z == 12 && reference->refresh0 == 1 && reference->refresh7 == 1);
    assert(cleanupCalls == 2 && Record(0).state == 3 && Record(1999).state == 3);
    assert(Record(1).state == 1 && Record(2).state == 1 && Record(2000).state == 1);
    for (int i = 0; i < 3; ++i)
    {
        assert(Record(i).speed == -2.0f && Record(i).angle == 0.5f + i * 0.25f);
        assert(fabs(Record(i).velocity.x - (-2.0 * cos(Record(i).angle))) < 1e-5);
        assert(fabs(Record(i).velocity.y - (-2.0 * sin(Record(i).angle))) < 1e-5);
        assert(Record(i).velocity.z == 7);
    }
    assert(Record(3).speed == 4 && Record(4).speed == 4 && Record(2000).speed == 4);
    At<int>(state, 0x23c) = 0;
    reference->refresh0 = 0;
    assert(AdjustSecondaryRecordMotion(state) == 0 && !reference->refresh0);
    assert(cleanupCalls == 2);
}
}

// Controlled interpreter boundary: real reset and preserving binder execute
// before this hook; the test observes dispatch and publication order.
int __stdcall ExecuteAnimationVm(AnimationVmView *input)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(input);
    if (vm == primary)
        ++primaryCalls;
    else
    {
        AnimationVmExecutionView *execution = reinterpret_cast<AnimationVmExecutionView *>(vm);
        assert(execution->spriteSelector == SelectSessionActorRecordSprite && execution->unknown4b0);
        assert(vm->scriptId == 38 || vm->scriptId == 163);
        vm->callback = Event;
        vm->event = 77;
        ++bindingCalls;
    }
    return 0;
}

// The native cleanup worker has its own fixture; here observe the hook's
// exact selection of records and its subsequent state gate.
int __stdcall BeginSessionActorRecordCleanup(SessionActorFileRecordView *record)
{
    assert(EmissionFields(record).state == 1);
    EmissionFields(record).state = 3;
    ++cleanupCalls;
    return 1;
}

extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out, const CameraVector *in)
{
    typedef CameraVector *(WINAPI *Function)(CameraVector *, const CameraVector *);
    static HMODULE module = LoadLibraryA("d3dx9_40.dll");
    assert(module);
    static Function function = reinterpret_cast<Function>(GetProcAddress(module, "D3DXVec3Normalize"));
    assert(function);
    return function(out, in);
}

int main()
{
    files = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*files)));
    state = static_cast<SecondaryActorConstructionState *>(calloc(1, sizeof(*state)));
    reference = static_cast<SecondaryReferenceStateView *>(calloc(1, sizeof(*reference)));
    renderer = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*renderer)));
    primary = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*primary)));
    file = static_cast<SceneAnimationFileView *>(calloc(1, sizeof(*file)));
    assert(files && state && reference && renderer && primary && file);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(files);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(reference);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(renderer);
    reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->primaryVm = primary;
    file->scripts = scripts; scripts[38] = scripts[163] = &script;
    Descriptor(3).script = 38; Descriptor(3).extent = 6;
    Descriptor(27).script = 163; Descriptor(27).extent = 14;
    for (int i = 0; i < 16; ++i) g_SessionActorCleanupScripts[i] = 200 + i;
    Transform(); MeshRounding(); Motion();
    free(file); free(primary); free(renderer); free(reference); free(state); free(files);
    return 0;
}
