#include "SessionDistortionFrame.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostState.hpp"
#include "AsciiSceneLifetime.hpp"
#include "StageSceneStorage.hpp"
#include "StageTween.hpp"

int __stdcall UpdateSessionDistortion(SessionDistortionFields *self)
{
    if (self->flags & 1)
    {
        ++self->state090;
        if (self->time.current >= 60)
            reinterpret_cast<StageSceneStorageView *>(g_StagePrimary)->scriptFlags &= ~1u;
        if (self->time.current >= 300 && !(self->flags & 8))
        {
            int limit = self->limitedScore;
            self->rawScore -= (limit - limit / 4) / (self->duration - 300);
            self->rawScore -= self->rawScore % 10;
        }
        AdvanceStageTimer(&self->time);
        if (self->time.current >= 120)
        {
            if (!(self->flags & 4))
            {
                if (reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position.y < 96.0f)
                {
                    for (int i = 0; i < 3; ++i)
                        SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[i]), 3);
                    self->flags |= 4;
                }
            }
            else if (reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position.y > 128.0f)
            {
                for (int i = 0; i < 3; ++i)
                    SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[i]), 2);
                self->flags &= ~4u;
            }
        }
        SecondaryActorConstructionView *actor = reinterpret_cast<SecondaryActorConstructionView *>(g_SecondaryMaster->slot01c);
        const CameraVector &position = actor->state.world.position;
        CameraVector difference = {position.x - self->origin.x, position.y - self->origin.y, position.z - self->origin.z};
        CameraVector step = {static_cast<float>(difference.x * static_cast<double>(0.05f)),
            static_cast<float>(difference.y * static_cast<double>(0.05f)),
            static_cast<float>(difference.z * static_cast<double>(0.05f))};
        RenderBatchView *renderer = g_RenderBatch;
        self->origin.x += step.x;
        self->origin.y += step.y;
        self->origin.z += step.z;
        SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer, AnimationVmId(self->positionId)));
        if (vm)
        {
            const volatile float &publishedX = self->origin.x;
            vm->offset.x = static_cast<float>(publishedX + 32.0 + 192.0);
            vm->offset.y = static_cast<float>(self->origin.y + 16.0);
            vm->offset.z = self->origin.z;
        }
        if ((self->flags & 0x20) && !static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
            self->flags &= ~0x20u;
    }
    return 1;
}

int __stdcall DrawSessionDistortion(SessionDistortionFields *self)
{
    if (!(self->flags & 1)) return 1;
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(self->animationIds[2])));
    if (!vm)
    {
        self->animationIds[2] = 0;
        return 1;
    }
    AsciiSceneView *ascii = g_AsciiScene;
    unsigned int *options = reinterpret_cast<unsigned int *>(ascii->unknown18f94);
    options[1] = 2;
    options[2] = 1;
    reinterpret_cast<unsigned char *>(&ascii->selectedIndex)[3] = static_cast<unsigned char>(vm->color >> 24);
    CameraVector position;
    if (self->flags & 2)
    {
        position.x = 261.0f; position.y = 51.0f; position.z = 0.0f;
        ascii->QueueTextFormat(&position, "%8d", self->rawScore);
    }
    else
    {
        position.x = 275.0f; position.y = 51.0f; position.z = 0.0f;
        ascii->QueueTextFormat(&position, "$");
    }
    position.x = 356.0f;
    int index = self->index;
    position.y = 51.0f; position.z = 0.0f;
    // The selected record bank is addressed from the workspace base.
    struct RecordSlotView
    {
        unsigned char prefix[0x66c];
        SessionDistortionRecord record;
    };
    int primary = g_SessionHostPrimarySelection;
    int secondary = g_SessionHostSecondarySelection;
    unsigned char *workspace = reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace);
    const RecordSlotView *bank = reinterpret_cast<const RecordSlotView *>(workspace +
        (primary * 2 + secondary) * 0x45f4);
    const RecordSlotView *slot = reinterpret_cast<const RecordSlotView *>(reinterpret_cast<const unsigned char *>(bank) + index * 0x90);
    g_AsciiScene->QueueTextFormat(&position, "%.2d/%.2d", slot->record.clears, slot->record.attempts);
    ascii = g_AsciiScene;
    options = reinterpret_cast<unsigned int *>(ascii->unknown18f94);
    options[2] = 0;
    options[1] = 0;
    reinterpret_cast<unsigned char *>(&ascii->selectedIndex)[3] = 0xff;
    return 1;
}

int __fastcall SessionDistortionUpdateCallback(void *context)
{
    return UpdateSessionDistortion(static_cast<SessionDistortionFields *>(context));
}
int __fastcall SessionDistortionDrawCallback(void *context)
{
    return DrawSessionDistortion(static_cast<SessionDistortionFields *>(context));
}
