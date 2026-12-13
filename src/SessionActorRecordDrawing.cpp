#include "SessionActorRecordDrawing.hpp"
#include "SessionActorEmissionFields.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageSceneDrawing.hpp"
#include "AngleMath.hpp"

namespace
{
struct ActorRecordDrawHeads
{
    unsigned char unknown000[0x14];
    SessionActorFileRecordView *first[6];
};
struct ActorRecordDrawLink
{
    unsigned char unknown000[0x538];
    SessionActorFileRecordView *next;
};
struct ActorRecordDrawDialogue
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
typedef char ActorRecordDrawingLayout[(
    offsetof(ActorRecordDrawHeads, first) == 0x14 &&
    offsetof(ActorRecordDrawLink, next) == 0x538 &&
    offsetof(ActorRecordDrawDialogue, flags) == 0x60 &&
    offsetof(SessionActorRecordEmissionFields, position) == 0x4bc &&
    offsetof(SessionActorRecordEmissionFields, angle) == 0x4d8 &&
    offsetof(SessionActorFileRecordView, vm) + offsetof(SceneAnimationVmView, flags) == 0x484
    ) ? 1 : -1];
}

__declspec(noinline) int __stdcall DrawSessionActorRecordLayer(int layer, SessionActorFilesStorageView *owner)
{
    SessionActorFileRecordView *record = reinterpret_cast<ActorRecordDrawHeads *>(owner)->first[layer];
    while (record)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(record);
        record->vm.position.x = static_cast<float>(fields.position.x + 32.0 + 192.0);
        record->vm.position.y = static_cast<float>(fields.position.y + 16.0);
        record->vm.position.z = fields.position.z;
        if (record->vm.flags.value & 0x20000000u)
        {
            float rotation = AddAngles(fields.angle, 1.5707963705062866f);
            record->vm.flags.value |= 4;
            record->vm.rotation.z = rotation;
        }
        DrawSceneAnimationVm(g_RenderBatch, &record->vm);
        record = reinterpret_cast<ActorRecordDrawLink *>(record)->next;
    }
    return 1;
}

__declspec(noinline) int __stdcall DrawSessionActorRecordPool(SessionActorFilesStorageView *owner)
{
    for (int layer = 0; layer < 6; ++layer)
        DrawSessionActorRecordLayer(layer, owner);
    return 1;
}

int __fastcall SessionActorFilesDrawCallback(void *context)
{
    const ActorRecordDrawDialogue *dialogue =
        reinterpret_cast<const ActorRecordDrawDialogue *>(g_SecondaryDialogueSession);
    if (!dialogue || !(dialogue->flags & 4))
    {
        SessionActorFilesStorageView *owner = static_cast<SessionActorFilesStorageView *>(context);
        for (int layer = 0; layer < 6; ++layer)
            DrawSessionActorRecordLayer(layer, owner);
    }
    return 1;
}
