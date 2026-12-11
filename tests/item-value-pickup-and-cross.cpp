#include "SecondaryItemValuePickup.hpp"
#include "SecondaryGraze.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SessionValueQueue.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "SecondaryInstructionUi.hpp"
#include "CameraCross431780.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// Full reviewed settings projection, not a too-short prefix allocation.
extern "C" { SecondaryGrazeSettingsView FixtureSettingsStorage; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_FixtureSettingsStorage")
SecondaryHostFilesView *g_SecondaryActorFiles;
void *g_SessionOwner43e4;
RenderBatchView *g_RenderBatch;
CameraVector g_AnimationExternalVector = {7.0f, 8.0f, 9.0f};
float g_AnimationTimeScale = 1.0f;

namespace
{
SecondaryItemView *item;
SessionHostStorageView *host;
SceneAnimationVmView *effect;
AnimationVmExecutionView *pickup;
int creates, popups, executed, expectedSelector, expectedIndex;
struct Event { SceneAnimationVmView *vm; short value; };
Event observed[16];
SessionValueQueueView &Queue()
{
    return *reinterpret_cast<SessionValueQueueView *>(reinterpret_cast<unsigned char *>(&FixtureSettingsStorage) + 0xc);
}
void Reset()
{
    assert(reinterpret_cast<void *>(&g_SessionSettings) == &FixtureSettingsStorage);
    memset(&FixtureSettingsStorage, 0, sizeof(FixtureSettingsStorage));
    memset(item, 0, sizeof(*item));
    memset(pickup, 0, sizeof(*pickup));
    memset(effect, 0, sizeof(*effect));
    memset(host, 0, sizeof(*host));
    pickup->id = 10; effect->id = 11;
    host->attachedFile = reinterpret_cast<AnimationDocumentView *>(effect);
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(pickup);
    item->position.x = 5; item->position.y = 6; item->position.z = 7;
    item->primaryVm.position.x = 229; item->primaryVm.position.y = 22; item->primaryVm.position.z = 7;
    item->primaryVm.flags.value = 0x25; item->secondaryVm.flags.value = 0x49;
    creates = popups = executed = 0;
}
void CheckVector(const CameraVector &v, float x, float y, float z)
{
    assert(v.x == x && v.y == y && v.z == z);
}
void CheckTween(int index)
{
    const StageVectorTween &t = pickup->positionTween;
    assert(t.duration == 15 && t.mode == 4);
    CheckVector(t.initial, 229, 22, 7);
    CheckVector(t.target, static_cast<float>(52 + 21 * index), 440, 0);
    CheckVector(t.control1, 7, 8, 9); CheckVector(t.control2, 7, 8, 9);
    assert(t.time.scale == &g_AnimationTimeScale && t.time.previous == -1 && t.time.current == 0);
}
void Expect(int n, SceneAnimationVmView *vm, short event)
{
    assert(n < executed && observed[n].vm == vm && observed[n].value == event);
}
void TestCross()
{
    CameraVector left = {2,3,5}, right = {7,11,13}, output;
    assert(CameraCross431780(&output,&left,&right) == &output);
    CheckVector(output,-16,9,1);
    assert(CameraCross431780(&left,&left,&right) == &left);
    CheckVector(left,-16,9,1); CheckVector(right,7,11,13);
    left.x=2;left.y=3;left.z=5;
    assert(CameraCross431780(&right,&left,&right) == &right);
    CheckVector(right,-16,9,1); CheckVector(left,2,3,5);
    assert(CameraCross431780(&left,&left,&left)==&left);
    CheckVector(left,0,0,0);
}
}

// These three test-only observation boundaries do not enter comparison recipes.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(!position && !flags && layer == 23 && !popups);
    if (creates++ == 0)
    {
        assert(file == g_SecondaryActorFiles->file && script == expectedSelector + 201);
        assert(item->primaryVm.flags.value == 0x24 && item->secondaryVm.flags.value == 0x48);
        assert(executed == 0);
        return AnimationVmId(pickup->id);
    }
    assert(creates == 2 && file == host->attachedFile && script == 81);
    CheckTween(expectedIndex);
    return AnimationVmId(effect->id);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(executed < 16);
    SceneAnimationVmView *scene = reinterpret_cast<SceneAnimationVmView *>(vm);
    Event e = {scene, scene->event}; observed[executed++] = e;
    return -1;
}
void __stdcall PublishActorInstructionPopup(int value, const CameraVector *position, unsigned int color)
{
    assert(!creates && !executed && value == 1000 && color == 0xff80ff80u);
    assert(position == &item->position);
    ++popups;
}

int main()
{
    TestCross();
    item = static_cast<SecondaryItemView *>(calloc(1,sizeof(SecondaryItemView)));
    host = static_cast<SessionHostStorageView *>(calloc(1,sizeof(SessionHostStorageView)));
    pickup = static_cast<AnimationVmExecutionView *>(calloc(1,sizeof(AnimationVmExecutionView)));
    effect = static_cast<SceneAnimationVmView *>(calloc(1,sizeof(SceneAnimationVmView)));
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(calloc(1,sizeof(AnimationBindingListsView)));
    assert(item && host && pickup && effect && g_SecondaryActorFiles && lists);
    g_SessionOwner43e4 = host; g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    AnimationBindingNodeView a = {reinterpret_cast<AnimationBindingVmView *>(pickup),0};
    AnimationBindingNodeView b = {reinterpret_cast<AnimationBindingVmView *>(effect),0};
    a.next = &b; lists->first = &a;

    Reset(); Queue().count=3; Queue().values[0]=1; Queue().values[1]=2; Queue().values[2]=3;
    SessionValueQueueView saved = Queue(); FixtureSettingsStorage.value=50; FixtureSettingsStorage.limit=1000000;
    assert(ApplySecondaryItemValuePickup(item,2)==0 && popups==1);
    assert(FixtureSettingsStorage.value==100050 && !memcmp(&Queue(),&saved,sizeof(saved)));
    assert(item->primaryVm.flags.value==0x25 && item->secondaryVm.flags.value==0x49);
    FixtureSettingsStorage.limit=120000;
    assert(ApplySecondaryItemValuePickup(item,2)==0 && popups==2 && FixtureSettingsStorage.value==120000);
    assert(!creates && !executed);

    Reset(); expectedSelector=0; expectedIndex=0;
    assert(ApplySecondaryItemValuePickup(item,0)==0);
    assert(creates==2 && !popups && executed==6 && Queue().count==1 && Queue().phase==1 && Queue().values[0]==1);
    CheckTween(0);
    Expect(0,&host->auxiliaryVms[1],11); Expect(1,&host->auxiliaryVms[1],17);
    Expect(2,&host->auxiliaryVms[2],10); Expect(3,&host->auxiliaryVms[3],10);
    Expect(4,effect,7); Expect(5,effect,11);
    assert(host->unknown6788==0);

    Reset(); Queue().count=2; Queue().phase=2; Queue().values[0]=1; Queue().values[1]=2;
    expectedSelector=1; expectedIndex=1;
    assert(ApplySecondaryItemValuePickup(item,1)==0);
    assert(creates==2 && !popups && executed==9 && Queue().count==2 && Queue().phase==4);
    assert(Queue().values[0]==2 && Queue().values[1]==2 && Queue().values[2]==0 && host->unknown6788==1);
    CheckTween(1);
    Expect(0,&host->auxiliaryVms[1],9); Expect(1,&host->auxiliaryVms[2],7); Expect(2,&host->auxiliaryVms[3],8);
    Expect(3,&host->auxiliaryVms[2],12); Expect(4,&host->auxiliaryVms[3],12); Expect(5,&host->auxiliaryVms[3],17);
    Expect(6,&host->auxiliaryVms[1],10); Expect(7,effect,8); Expect(8,effect,12);
    free(lists); free(g_SecondaryActorFiles); free(effect); free(pickup); free(host); free(item);
    return 0;
}
