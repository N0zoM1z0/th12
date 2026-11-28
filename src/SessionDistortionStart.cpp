#include "SessionDistortion.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <string.h>

namespace
{
struct DistortionMainRuntimeFields
{
    unsigned char unknown000[0x588];
    void *textFile;
};
struct DistortionSettingsFields
{
    unsigned char unknown000[0x78];
    int selection;
};
typedef char DistortionStartLayout[(
    offsetof(DistortionMainRuntimeFields, textFile) == 0x588 &&
    offsetof(DistortionSettingsFields, selection) == 0x78 &&
    offsetof(SceneAnimationVmView, drawNode) == 0x10 &&
    offsetof(AnimationVmExecutionView, integers) + 8 == 0x404) ? 1 : -1];

__forceinline SceneAnimationVmView *FindPositionVm(RenderBatchView *renderer,
    unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline AnimationVmExecutionView *FindDrawScript(SceneAnimationVmView *vm,
    short script)
{
    for (SceneVmNodeView *node = &vm->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return reinterpret_cast<AnimationVmExecutionView *>(node->vm);
    return NULL;
}
__forceinline void *MasterFile(int slot)
{
    return reinterpret_cast<void **>(&g_SecondaryMaster->actorFile)[slot];
}
}

void __stdcall StartSessionDistortion(int index, const char *name, int duration)
{
    SessionDistortionFields *self = reinterpret_cast<SessionDistortionFields *>(g_StageDistortionGate);
    self->time.SetFrame(-1);
    self->index = index;
    strcpy(self->name, name);
    self->flags = (self->flags & ~0x18u) | 3;
    if (*reinterpret_cast<int *>(g_ReplaySession->unknown010) != 1)
    {
        unsigned char *records = reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace);
        int offset = index * 0x90;
        SessionDistortionRecord *selected = reinterpret_cast<SessionDistortionRecord *>(records +
            (g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2) * 0x45f4 + offset + 0x66c);
        strcpy(selected->name, name);
        selected = reinterpret_cast<SessionDistortionRecord *>(records +
            (g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2) * 0x45f4 + offset + 0x66c);
        if (selected->attempts < 99999) ++selected->attempts;
        SessionDistortionRecord *combined = reinterpret_cast<SessionDistortionRecord *>(records + offset + 0x1aa24);
        strcpy(combined->name, name);
        if (combined->attempts < 99999) ++combined->attempts;
    }
    self->flags &= ~0x20u;
    if (static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
        self->flags |= 0x20;
    self->flags &= ~0x40u;
    self->state090 = 1;
    self->animationIds[0] = CreateSceneAnimationVmId(g_AsciiScene->transitionFile, 1, 23, NULL, 0).value;
    self->animationIds[1] = CreateSceneAnimationVmId(
        reinterpret_cast<DistortionMainRuntimeFields *>(&g_MainRuntime)->textFile, 0x4a, 23, NULL, 0).value;
    self->animationIds[2] = CreateSceneAnimationVmId(g_AsciiScene->transitionFile, 2, 23, NULL, 0).value;
    SceneAnimationVmView *textVm = FindPositionVm(g_RenderBatch, self->animationIds[1]);
    textVm->FormatRightAlignedText(0xffffff, 0, 0, 0, name);
    QueueMenuSound(0x22);
    self->positionId = CreateSceneAnimationVmId(g_SecondaryActorFiles->file, 0x7f, 23, NULL, 0).value;
    RenderBatchView *renderer = g_RenderBatch;
    self->origin = SecondarySelectedActor()->state.world.position;
    SceneAnimationVmView *positionVm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(self->positionId)));
    if (positionVm)
    {
        positionVm->offset.x = static_cast<float>(self->origin.x + 32.0 + 192.0);
        positionVm->offset.y = static_cast<float>(self->origin.y + 16.0);
        positionVm->offset.z = self->origin.z;
    }
    FindDrawScript(FindPositionVm(renderer, self->positionId), 0x7d)->integers[2] = duration;
    FindDrawScript(FindPositionVm(renderer, self->positionId), 0x7e)->integers[2] = duration;
    self->duration = duration;
    int score = static_cast<int>((static_cast<unsigned int>(SecondaryGlobalSettings().difficulty) +
        g_StageVariant) * 2000000u);
    self->rawScore = score;
    self->limitedScore = score;
    if (score > 99999999) self->limitedScore = 99999999;
    CreateSceneAnimationVmId(g_SecondaryActorFiles->file, 0x89, 23, NULL, 0);
    int second;
    int slot = 2;
    switch (g_StageVariant)
    {
    case 1:
        self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 14, 23, NULL, 0).value;
        second = 21;
        break;
    case 2:
        self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 17, 23, NULL, 0).value;
        second = 25;
        break;
    case 3:
        self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 11, 23, NULL, 0).value;
        second = 18;
        break;
    case 4:
        self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 20, 23, NULL, 0).value;
        second = 27;
        break;
    case 5:
        if (reinterpret_cast<DistortionSettingsFields *>(&g_SessionSettings)->selection < 24)
        {
            self->primaryId = CreateSceneAnimationVmId(MasterFile(3), 11, 23, NULL, 0).value;
            slot = 3; second = 14;
        }
        else
        {
            self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 11, 23, NULL, 0).value;
            second = 18;
        }
        break;
    case 6:
        self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 13, 23, NULL, 0).value;
        second = 20;
        break;
    case 7:
        if (reinterpret_cast<DistortionSettingsFields *>(&g_SessionSettings)->selection < 24)
        {
            self->primaryId = CreateSceneAnimationVmId(MasterFile(3), 14, 23, NULL, 0).value;
            slot = 3; second = 18;
        }
        else
        {
            self->primaryId = CreateSceneAnimationVmId(MasterFile(2), 12, 23, NULL, 0).value;
            second = 20;
        }
        break;
    default:
        return;
    }
    CreateSceneAnimationVmId(MasterFile(slot), second, 23, NULL, 0);
}
