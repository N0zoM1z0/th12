#include "SecondaryActorRecordTransforms.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
// The native scan advances a record cursor together with the VM tail that
// contains its callback, sprite selector and adjacent motion fields.
struct MeshRecordCursor
{
    AnimationVmEventCallback callback;
    unsigned char unknown004[0x14];
    AnimationVmSpriteSelector spriteSelector;
    unsigned int recordContext;
    CameraVector position, velocity;
    float speed, angle, width, height;
    SceneVmTimer firstTime, secondTime;
    int value50c;
    unsigned char unknown074[0x10];
    int protection, cleanupScript;
    unsigned int controlFlags, initialControlFlags;
    short unknown094;
    unsigned short state;
    unsigned char unknown098[0xc];
    int converted;
    unsigned char unknown0a8[0x558 - 0xa8];
    short descriptor, variant;

    __forceinline SceneAnimationVmView *Vm()
    {
        return reinterpret_cast<SceneAnimationVmView *>(
            reinterpret_cast<unsigned char *>(this) - offsetof(SceneAnimationVmView, callback));
    }
};
typedef char MeshRecordCursorLayout[(
    offsetof(MeshRecordCursor, spriteSelector) == 0x18 &&
    offsetof(MeshRecordCursor, position) == 0x20 &&
    offsetof(MeshRecordCursor, cleanupScript) == 0x88 &&
    offsetof(MeshRecordCursor, state) == 0x96 &&
    offsetof(MeshRecordCursor, converted) == 0xa4 &&
    offsetof(MeshRecordCursor, descriptor) == 0x558 &&
    sizeof(MeshRecordCursor) + 0x49c == sizeof(SessionActorFileRecordView)) ? 1 : -1];
}

int __stdcall TransformSecondaryRecordsInMesh(SecondaryActorConstructionState *state)
{
    SessionActorFileRecordView *record =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles)->records;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(
        reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->primaryVm));
    MeshRecordCursor *cursor = reinterpret_cast<MeshRecordCursor *>(&record->vm.callback);
    int remaining = 2000;
    for (; remaining; ++record,
        cursor = reinterpret_cast<MeshRecordCursor *>(
            reinterpret_cast<unsigned char *>(cursor) + sizeof(SessionActorFileRecordView)), --remaining)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(record);
        if (!(fields.flags & 1) || cursor->state != 1)
            continue;

        // The native comparison rounds the complete squared distance, not
        // the individual deltas or the radius-minus-margin expression.
        float scalar = static_cast<float>(
            (cursor->position.y - state->world.position.y) *
            (cursor->position.y - state->world.position.y) +
            (cursor->position.x - state->world.position.x) *
            (cursor->position.x - state->world.position.x));

        SceneAnimationVmView *vm;
        if (scalar >= (state->meshProgress - 32.0) * (state->meshProgress - 32.0))
        {
            if (!cursor->converted)
                continue;
            cursor->converted = 0;
            vm = cursor->Vm();
            vm->Reset();
            cursor->spriteSelector = SelectSessionActorRecordSprite;
            cursor->recordContext = reinterpret_cast<unsigned int>(record);
            cursor->descriptor = 3;
            cursor->variant = cursor->variant == 1 ? 6 : cursor->variant == 3 ? 13 : 2;
            fields.flags &= ~0x10u;
            scalar = EmissionDescriptor(3).extent;
            cursor->height = scalar;
            cursor->width = scalar;
            BindSceneAnimationScriptPreservingVm(
                reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file),
                vm, EmissionDescriptor(3).script);
            switch (EmissionDescriptor(cursor->descriptor).cleanupMode)
            {
            case 0: goto variantCleanup;
            case 1:
            tableCleanup:
                cursor->cleanupScript = g_SessionActorCleanupScripts[cursor->variant];
                break;
            case 2: fields.flags |= 0x10u; cursor->cleanupScript = -1; break;
            case 3: goto fixedCleanup16;
            case 4: goto fixedCleanup6;
            }
        }
        else
        {
            if (cursor->converted)
                continue;
            QueuePositionedSound(40, cursor->position.x);
            cursor->converted = 1;
            vm = cursor->Vm();
            vm->Reset();
            cursor->spriteSelector = SelectSessionActorRecordSprite;
            cursor->recordContext = reinterpret_cast<unsigned int>(record);
            cursor->descriptor = 27;
            cursor->variant = cursor->variant == 6 ? 1 : cursor->variant == 13 ? 3 : 0;
            scalar = static_cast<float>(EmissionDescriptor(27).extent * 1.2000000476837158);
            cursor->height = scalar;
            cursor->width = scalar;
            BindSceneAnimationScriptPreservingVm(
                reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file),
                vm, EmissionDescriptor(27).script);
            int cleanupMode = EmissionDescriptor(cursor->descriptor).cleanupMode;
            fields.flags &= ~0x10u;
            unsigned int flags = fields.flags;
            switch (cleanupMode)
            {
            case 0:
            variantCleanup:
                cursor->cleanupScript = cursor->variant * 2 + 4;
                break;
            case 1: goto tableCleanup;
            case 2: cursor->cleanupScript = -1; fields.flags = flags | 0x10u; break;
            case 3:
            fixedCleanup16:
                cursor->cleanupScript = 16;
                break;
            case 4:
            fixedCleanup6:
                cursor->cleanupScript = 6;
                break;
            }
        }
        AnimationVmEventCallback callback = cursor->callback;
        if (callback)
            callback(reinterpret_cast<AnimationEventVmView *>(vm), 2);
        vm->event = 2;
    }
    return 0;
}
