#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorArea.hpp"
#include "SecondaryItemFactory.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "StageSceneObjects.hpp"
#include "MainRuntime.hpp"

namespace
{
struct SessionRecordAreaGate
{
    unsigned char unknown000[0x78];
    int value078;
    unsigned int flags;
};
struct SessionRecordRectangleView
{
    unsigned char unknown000[0x44];
    CameraVector center, size;
};
typedef char SessionRecordAreaOwnerLayout[(
    offsetof(SessionRecordAreaGate, flags) == 0x7c &&
    offsetof(SessionRecordRectangleView, size) == 0x50 &&
    offsetof(SessionActorFilesStorageView, records) == 0x64) ? 1 : -1];

__forceinline bool RecordAreaDistortionActive()
{
    SessionRecordAreaGate *gate = reinterpret_cast<SessionRecordAreaGate *>(g_StageDistortionGate);
    return (gate->flags & 1) && gate->value078 >= 96 && gate->value078 <= 99;
}

// The rectangle native owner expands this actual factory protocol. Keep its
// real lower providers, optional position branch and publication/lock ordering.
__forceinline AnimationVmId CreateRecordRectangleEffect(SceneAnimationFileView *file,
    const CameraVector *position)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    if (!position)
    {
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else
    {
        vm->offset.x = position->x + 32.0 + 192.0;
        vm->offset.y = position->y + 16.0;
        vm->offset.z = position->z;
    }
    file->BindScript(vm, 0x60);
    AnimationVmId id = PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
}

int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,
    float radius, int emitItems, int filter)
{
    SessionActorFilesStorageView *host =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    SessionActorFileRecordView *record = host->records;
    if (RecordAreaDistortionActive()) radius /= 3.0;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        SessionActorRecordAreaFields &fields = *reinterpret_cast<SessionActorRecordAreaFields *>(record);
        if (!record->state532 || record->state532 == 3 || (filter && fields.filterValue)) continue;
        float dx = fields.position.x - center->x;
        float dy = fields.position.y - center->y;
        float reach = fields.width * 0.5 + radius;
        float squared = dx * dx + dy * dy;
        if (!(squared > reach * reach))
        {
            BeginSessionActorRecordCleanup(record);
            if (!IsSessionActorPositionOutside(&fields.position, 2.0f, 2.0f) && emitItems)
                CreateSecondaryItem(9, &fields.position,
                    -1.5707963705062866f, 0.6000000238418579f);
        }
    }
    DamageSecondaryActorsInCircle(center, radius, emitItems);
    return 0;
}

int __stdcall MarkSessionActorRecordsInRectangle(int emitItems)
{
    SessionActorFilesStorageView *host =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    SessionActorFileRecordView *record = host->records;
    if (RecordAreaDistortionActive()) return 0;
    SessionRecordRectangleView &query = *reinterpret_cast<SessionRecordRectangleView *>(host);
    float halfWidth = query.size.x * 0.5, halfHeight = query.size.y * 0.5;
    float left = query.center.x - halfWidth, top = query.center.y - halfHeight;
    float right = query.center.x + halfWidth, bottom = query.center.y + halfHeight;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        if (!record->state532 || record->state532 == 3) continue;
        SessionActorRecordAreaFields &fields = *reinterpret_cast<SessionActorRecordAreaFields *>(record);
        CameraVector *position = &fields.position;
        float recordLeft = position->x - fields.width * 0.5;
        float recordTop = position->y - fields.height * 0.5;
        float recordRight = position->x + fields.width * 0.5;
        float recordBottom = position->y + fields.height * 0.5;
        if (left > recordRight || right < recordLeft || top > recordBottom || bottom < recordTop) continue;
        fields.flags |= 8;
        if (emitItems)
            CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
        SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(host->file);
        AnimationVmId id = CreateRecordRectangleEffect(file, position);
        SceneAnimationVmView *created = reinterpret_cast<SceneAnimationVmView *>(
            FindAnimationVmById(g_RenderBatch, id));
        AnimationSpriteView *sprite = record->vm.sprite;
        if (sprite)
        {
            if (sprite->width <= 16.0f)
                created->color = g_SessionRecordSmallSpriteColors[fields.variant];
            else if (sprite->width <= 32.0f)
                created->color = g_SessionRecordMediumSpriteColors[fields.variant];
            else created->color = g_SessionRecordLargeSpriteColors[fields.variant];
        }
        fields.value53c = 0;
    }
    return 0;
}
