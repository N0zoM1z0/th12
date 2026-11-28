#include "SessionRetainedAnimationConstruction.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SecondaryMasterCleanup.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include <new>
#include <string.h>

namespace
{
struct RetainedVmTail
{
    unsigned char unknown000[0x49c];
    unsigned char value49c, value49d;
};
struct RetainedSessionObject : SessionOwnedNodeView
{
    int transitionState;
};
struct RetainedSessionVtable
{
    void *unknown000[5];
    void (__thiscall *transition)(SessionOwnedNodeView *, int, int);
};
typedef char RetainedConstructionViews[(
    offsetof(RetainedVmTail, value49c) == 0x49c &&
    offsetof(RetainedSessionObject, transitionState) == 0xc &&
    offsetof(RetainedSessionVtable, transition) == 0x14) ? 1 : -1];

inline void InitializeRetainedVmTail(RenderBatchView *renderer, unsigned int *id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(*id)));
    if (!vm) *id = 0;
    reinterpret_cast<RetainedVmTail *>(vm)->value49c = 16;
    vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(*id)));
    if (!vm) *id = 0;
    reinterpret_cast<RetainedVmTail *>(vm)->value49d = 16;
}

inline const unsigned char *RetainedEntryAt(SessionRetainedHostPrefixView *host,
    unsigned int index)
{
    const unsigned char *data = static_cast<const unsigned char *>(host->data);
    return data + reinterpret_cast<const SessionRetainedAnimationEntry *>(data)[index].offset;
}
}

SessionRetainedAnimationStorageView::SessionRetainedAnimationStorageView(
    const unsigned char *data)
{
    memset(this, 0, sizeof(*this));
    firstTime.SetFrame(-1);
    secondTime.SetFrame(-1);
    unknown060 = 0;
    thirdTime.SetFrame(-1);
    entry = data;
    animationIds[3] = CreateSceneAnimationVmId(StageMeshRuntime().animationFile, 0, 23, 0, 0).value;
    animationIds[4] = CreateSceneAnimationVmId(StageMeshRuntime().animationFile, 1, 23, 0, 0).value;
    RenderBatchView *renderer = g_RenderBatch;
    InitializeRetainedVmTail(renderer, &animationIds[3]);
    InitializeRetainedVmTail(renderer, &animationIds[4]);
    animationIds[5] = CreateSceneAnimationVmId(StageMeshRuntime().animationFile, 2, 23, 0, 0).value;
    animationIds[6] = CreateSceneAnimationVmId(StageMeshRuntime().animationFile, 3, 23, 0, 0).value;
    renderer = g_RenderBatch;
    InitializeRetainedVmTail(renderer, &animationIds[5]);
    InitializeRetainedVmTail(renderer, &animationIds[6]);
    CameraVector initial = {8.0f, 0.0f, 0.0f};
    vectors[0] = initial;
    vectors[1] = initial;
    vectors[2] = initial;
    unknown094 = 0;
    unknown098 = 0;
    colors[0] = 0xf8f08f;
    colors[1] = 0x8088ff;
    colors[2] = 0xd8d8d8;
    unknown09c = 0;
    SweepSessionActorRecords(0);
    SessionListOwner44f4PrefixView *list =
        static_cast<SessionListOwner44f4PrefixView *>(g_SessionOwner44f4);
    for (SessionOwnedNodeView *node = list->first; node;)
    {
        SessionOwnedNodeView *next = node->next;
        if (static_cast<RetainedSessionObject *>(node)->transitionState != 1)
            reinterpret_cast<RetainedSessionVtable *>(node->vtable)->transition(node, 0, 0);
        node = next;
    }
    RequestSecondaryMasterActorCleanup();
}

void __stdcall SelectSessionRetainedAnimation(int index)
{
    SessionRetainedHostPrefixView *host =
        static_cast<SessionRetainedHostPrefixView *>(g_SessionOwner43e4);
    SessionRetentionAnimationsPrefixView *old = host->animations;
    if (old)
    {
        DestroySessionRetentionAnimations(old);
        operator delete(old);
        host->animations = 0;
    }
    SessionRetainedAnimationStorageView *animations = new SessionRetainedAnimationStorageView(
        RetainedEntryAt(host, static_cast<unsigned int>(index)));
    host->animations = reinterpret_cast<SessionRetentionAnimationsPrefixView *>(animations);
    animations->index = index;
    SetActorInstructionSetting(reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings),
        static_cast<int>(static_cast<unsigned int>(index) + 1));
}
