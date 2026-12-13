#include "SecondaryActorRecordTransforms.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
__forceinline void AttachRecordSelector(SessionActorRecordEmissionFields &fields,
    SessionActorFileRecordView *record)
{
    AnimationVmExecutionView &vm =
        *reinterpret_cast<AnimationVmExecutionView *>(&fields.vm);
    vm.spriteSelector = SelectSessionActorRecordSprite;
    vm.unknown4b0 = reinterpret_cast<unsigned int>(record);
}
}

int __stdcall TransformSecondaryRecordsInMesh(SecondaryActorConstructionState *state)
{
    SessionActorFileRecordView *record =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles)->records;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(
        reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->primaryVm));
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(record);
        if (!(fields.flags & 1) || fields.state != 1)
            continue;

        double dy = static_cast<double>(fields.position.y) - state->world.position.y;
        double dx = static_cast<double>(fields.position.x) - state->world.position.x;
        float radius = static_cast<float>(state->meshProgress - 32.0);
        float extent;
        if (dx * dx + dy * dy >= radius * radius)
        {
            if (!fields.value540)
                continue;
            fields.value540 = 0;
            fields.vm.Reset();
            AttachRecordSelector(fields, record);
            fields.descriptor = 3;
            fields.variant = fields.variant == 1 ? 6 : fields.variant == 3 ? 13 : 2;
            fields.flags &= ~0x10u;
            fields.width = fields.height = EmissionDescriptor(3).extent;
            BindSceneAnimationScriptPreservingVm(
                reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file),
                &fields.vm, EmissionDescriptor(3).script);
            switch (EmissionDescriptor(fields.descriptor).cleanupMode)
            {
            case 0: goto variantCleanup;
            case 1: goto tableCleanup;
            case 2: fields.flags |= 0x10u; fields.cleanupScript = -1; break;
            case 3: goto fixedCleanup16;
            case 4: goto fixedCleanup6;
            }
        }
        else
        {
            if (fields.value540)
                continue;
            QueuePositionedSound(40, fields.position.x);
            fields.value540 = 1;
            fields.vm.Reset();
            AttachRecordSelector(fields, record);
            fields.descriptor = 27;
            fields.variant = fields.variant == 6 ? 1 : fields.variant == 13 ? 3 : 0;
            extent = static_cast<float>(EmissionDescriptor(27).extent * 1.2000000476837158);
            fields.width = fields.height = extent;
            BindSceneAnimationScriptPreservingVm(
                reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file),
                &fields.vm, EmissionDescriptor(27).script);
            fields.flags &= ~0x10u;
            switch (EmissionDescriptor(fields.descriptor).cleanupMode)
            {
            case 0:
            variantCleanup:
                fields.cleanupScript = fields.variant * 2 + 4;
                break;
            case 1:
            tableCleanup:
                fields.cleanupScript = g_SessionActorCleanupScripts[fields.variant];
                break;
            case 2: fields.cleanupScript = -1; fields.flags |= 0x10u; break;
            case 3:
            fixedCleanup16:
                fields.cleanupScript = 16;
                break;
            case 4:
            fixedCleanup6:
                fields.cleanupScript = 6;
                break;
            }
        }
        AnimationVmEventCallback callback = fields.vm.callback;
        if (callback)
            callback(reinterpret_cast<AnimationEventVmView *>(&fields.vm), 2);
        fields.vm.event = 2;
    }
    return 0;
}
