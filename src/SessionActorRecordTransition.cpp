#include "SessionActorRecordCleanup.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "StageSceneObjects.hpp"
#include "SceneAnimationFactory.hpp"

namespace
{
struct RecordCleanupFields
{
    unsigned int flags;
    int unknown004;
    unsigned char unknown008[0x4bc - 8];
    CameraVector position;
    unsigned char unknown4c8[0x524 - 0x4c8];
    int script;
};
struct RecordCleanupGate
{
    unsigned char unknown000[0x78];
    int value078;
    unsigned int flags;
};
typedef char RecordCleanupLayout[(
    offsetof(RecordCleanupFields, position) == offsetof(SessionActorFileRecordView, unknown4bc) &&
    offsetof(RecordCleanupFields, script) == 0x524 &&
    offsetof(RecordCleanupGate, flags) == 0x7c) ? 1 : -1];
}

int __stdcall BeginSessionActorRecordCleanup(SessionActorFileRecordView *record)
{
    if (record->state532 != 2 && record->state532 != 1) return 0;
    RecordCleanupFields &fields = *reinterpret_cast<RecordCleanupFields *>(record);
    if (!IsSessionActorPositionOutside(&fields.position, 8.0f, 8.0f))
    {
        record->state532 = 3;
        AnimationVmEventCallback callback = record->vm.callback;
        if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&record->vm), 1);
        record->vm.event = 1;
        int script = fields.script;
        if (script >= 0)
            CreateSceneAnimationVmId(g_SecondaryActorFiles->file, script,
                23, &fields.position, 1);
        record->firstTime.SetFrame(-1);
    }
    else
    {
        AnimationVmEventCallback callback = record->vm.callback;
        if (callback) callback(reinterpret_cast<AnimationEventVmView *>(&record->vm), 1);
        record->vm.event = 1;
        fields.flags |= 8;
        record->state532 = 3;
    }
    return 1;
}

void __stdcall SweepSessionActorRecords(int filter)
{
    RecordCleanupGate *gate = reinterpret_cast<RecordCleanupGate *>(g_StageDistortionGate);
    SessionActorFilesStorageView *host =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    SessionActorFileRecordView *record = host->records;
    if ((gate->flags & 1) && gate->value078 >= 96 && gate->value078 <= 99) return;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        if (record->state532 && record->state532 != 3 &&
            (!filter || !reinterpret_cast<RecordCleanupFields *>(record)->unknown004))
            BeginSessionActorRecordCleanup(record);
    }
}
