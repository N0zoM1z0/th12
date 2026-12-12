#include "SessionHostDrawing.hpp"
#include "AsciiTextQueue.hpp"
#include "RuntimeSessionStart.hpp"
#include "SceneTransitionDrawing.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionDistortionTimingCode.hpp"
#include "SessionHostEvents.hpp"
#include "SessionHostState.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

AsciiSceneView *g_AsciiScene;
RenderBatchView *g_RenderBatch;
SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
extern "C" { unsigned int HostDrawingSettings[sizeof(RuntimeSessionStartSettingsView) / 4] = {}; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_HostDrawingSettings")
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection, g_SecondaryActorDifficulty;
unsigned int g_StageResourceFlags, g_StageVariant;

namespace
{
template<class T> struct Storage
{
    __declspec(align(8)) unsigned char bytes[sizeof(T)];
    T &get() { return *reinterpret_cast<T *>(bytes); }
};
Storage<SessionHostStorageView> hostStorage;
Storage<AsciiSceneView> asciiStorage;
Storage<SecondaryMasterView> masterStorage;
Storage<SecondaryActorConstructionView> actorStorage;
Storage<ScoreRecordingWorkspaceView> scoreStorage;
Storage<SceneAnimationVmView> bonusStorage, effectStorage;
Storage<SessionDistortionTimingCodeView> distortionStorage;
SessionHostStorageView &host = hostStorage.get();
AsciiSceneView &ascii = asciiStorage.get();
AsciiTextQueueFields &queue = *reinterpret_cast<AsciiTextQueueFields *>(asciiStorage.bytes);
SceneTransitionRectangle rectangles[8];
unsigned int rectangleColors[8];
SceneAnimationVmView *animations[24];
int rectangleCount, animationCount, bonusFinds, releases;
unsigned int releasedId;
unsigned int rendererTokens[2];
RenderBatchView *bonusRenderer;
bool hasBonus, hasEffect, swapOnBonusLookup, swapOnDraw;

RenderBatchView *RendererToken(int index)
{
    return reinterpret_cast<RenderBatchView *>(&rendererTokens[index]);
}

void ClearFrame()
{
    rectangleCount = animationCount = bonusFinds = releases = 0;
    swapOnBonusLookup = swapOnDraw = false;
    queue.count = 0;
}
void AssertText(int index, const char *text, float x, float y)
{
    assert(index >= 0 && index < queue.count);
    if (strcmp(queue.requests[index].text, text))
        fprintf(stderr, "text slot %d: expected '%s', observed '%s'\n", index, text, queue.requests[index].text);
    assert(!strcmp(queue.requests[index].text, text));
    assert(queue.requests[index].position.x == x && queue.requests[index].position.y == y);
}
}

AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id)
{
    if (id.value == 42)
    {
        if (swapOnBonusLookup && !bonusFinds)
        {
            bonusRenderer = renderer;
            assert(renderer == RendererToken(0));
            g_RenderBatch = RendererToken(1);
        }
        else
            assert(renderer == (swapOnBonusLookup ? bonusRenderer : g_RenderBatch));
        ++bonusFinds;
        return hasBonus ? reinterpret_cast<AnimationVmView *>(&bonusStorage.get()) : 0;
    }
    assert(renderer == g_RenderBatch);
    if (id.value == 73 && hasEffect) return reinterpret_cast<AnimationVmView *>(&effectStorage.get());
    return 0;
}
void __stdcall ReleaseSecondaryAnimation(AnimationVmId id) { ++releases; releasedId = id.value; }
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer, SceneAnimationVmView *vm)
{
    assert(renderer == g_RenderBatch && animationCount < 24);
    if (swapOnDraw)
    {
        assert(renderer == RendererToken(0));
        g_RenderBatch = RendererToken(1);
        swapOnDraw = false;
    }
    animations[animationCount++] = vm;
    return 0;
}
void __stdcall DrawSceneTransitionRectangle(const SceneTransitionRectangle *rectangle, unsigned int color)
{
    assert(rectangleCount < 8);
    rectangles[rectangleCount] = *rectangle;
    rectangleColors[rectangleCount++] = color;
}

int main()
{
    g_AsciiScene = &ascii;
    g_RenderBatch = RendererToken(0);
    g_SecondaryMaster = &masterStorage.get();
    g_SecondaryMaster->slot01c = reinterpret_cast<SecondaryActorDeleteView *>(&actorStorage.get());
    g_ReplayRecordingWorkspace = &scoreStorage.get();
    ascii.selectedIndex = -1;
    ascii.scaleX = ascii.scaleY = 1.0f;
    ascii.mode = ascii.alignment = 1;

    CameraVector test = {9.0f, 8.0f, 7.0f};
    QueueAsciiGroupedNumber(&test, -1234);
    QueueAsciiGroupedNumber(&test, 1000);
    QueueAsciiGroupedNumber(&test, 2000030);
    QueueAsciiGroupedNumber(&test, 1000000100);
    AssertText(0, "-1234", 9.0f, 8.0f);
    AssertText(1, "1,000", 9.0f, 8.0f);
    AssertText(2, "2,000,030", 9.0f, 8.0f);
    AssertText(3, "1,000,000,100", 9.0f, 8.0f);

    swapOnDraw = true;
    assert(SessionHostDrawCallback(&host) == 1 && animationCount == 17);
    assert(g_RenderBatch == RendererToken(1));
    assert(animations[0] == &host.primaryVms[0] && animations[7] == &host.primaryVms[7]);
    assert(animations[8] == &host.secondaryVms[0] && animations[15] == &host.secondaryVms[7]);
    assert(animations[16] == &host.finalVm);
    actorStorage.get().state.flags = 0x20;
    ClearFrame();
    assert(SessionHostDrawCallback(&host) == 1 && animationCount == 16);
    actorStorage.get().state.flags = 0;

    SessionHostLoadedFieldsView &loaded = *reinterpret_cast<SessionHostLoadedFieldsView *>(&host);
    loaded.score =  54321;
    loaded.stateIndex0 = 16;
    loaded.unknown6d3c = 24;
    RuntimeSessionStartSettingsView &settings = *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings);
    settings.highScore = 123456;
    settings.continueCount = 3;
    settings.highScoreContinueCount = 1;
    settings.power = 275;
    settings.powerLimit = 400;
    settings.step = 100;
    settings.value38 = 54329;
    settings.value9c = 1501;
    host.primaryVms[0].color = 0x66ffffff;
    host.pairedVms[0].color = 0x12345678;
    *reinterpret_cast<float *>(hostStorage.bytes + 0x6ce8) = 0.5f;
    *reinterpret_cast<float *>(hostStorage.bytes + 0x6cf8) = 0.25f;
    *reinterpret_cast<unsigned int *>(hostStorage.bytes + 0x6cfc) = 0xff112233;
    *reinterpret_cast<float *>(hostStorage.bytes + 0x6d00) = 0.75f;
    *reinterpret_cast<unsigned int *>(hostStorage.bytes + 0x6d04) = 0xff445566;

    ClearFrame();
    assert(SessionHostOverlayCallback(&host) == 1);
    assert(animationCount == 6 && animations[0] == &host.auxiliaryVms[0] && animations[5] == &host.pairedVms[1]);
    assert(rectangleCount == 4 && rectangles[0].right == 206.0f && rectangles[1].right == 205.0f);
    assert(rectangleColors[0] == 0xff000000 && rectangleColors[2] == 0xff112233);
    assert(rectangles[2].right == 122.5f && rectangles[3].right == 205.0f);
    assert(queue.count == 10);
    AssertText(0, "1,234,561", 620.0f, 48.0f);
    AssertText(1, "543,213", 620.0f, 72.0f);
    AssertText(2, "2.", 540.0f, 152.0f);
    AssertText(3, "75", 560.0f, 159.0f);
    AssertText(4, "/4.", 574.0f, 152.0f);
    AssertText(5, "00", 606.0f, 159.0f);
    AssertText(6, "540", 620.0f, 176.0f);
    AssertText(7, "1,501", 620.0f, 200.0f);
    AssertText(8, ".", 394.0f, 16.0f);
    AssertText(9, "24", 402.0f, 22.0f);
    assert(queue.requests[0].color == 0x66ffffff && queue.requests[0].font == 3 && queue.requests[0].mode == 2);
    assert(queue.requests[9].color == 0x12345678 && queue.requests[9].scaleY == 0.6f);
    assert(ascii.scaleX == 1.0f && ascii.scaleY == 1.0f && ascii.selectedIndex == -1);

    ClearFrame();
    g_RenderBatch = RendererToken(0);
    swapOnBonusLookup = true;
    hasBonus = hasEffect = true;
    *reinterpret_cast<unsigned int *>(hostStorage.bytes + 0x6cac) = 42;
    *reinterpret_cast<int *>(hostStorage.bytes + 0x6d48) = 850000;
    bonusStorage.get().color = 0x55ffffff;
    effectStorage.get().color = 0x33ffffff;
    SessionHostEventFieldsView &effect = *reinterpret_cast<SessionHostEventFieldsView *>(&host);
    effect.effectId = 73;
    effect.effectActive = 1;
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&distortionStorage.get());
    *reinterpret_cast<int *>(distortionStorage.bytes + 0x94) = 60 * 1001 + 15;
    SetDistortionTimingCode(51, 33, &distortionStorage.get());
    assert(SessionHostOverlayCallback(&host) == 1 && effect.effectActive);
    assert(bonusFinds == 2 && !releases && queue.count == 15);
    AssertText(0, "850,000", 224.0f, 200.0f);
    AssertText(1, "999.", 222.0f, 192.0f);
    AssertText(2, "25s", 266.0f, 198.0f);
    AssertText(3, " 51.", 222.0f, 208.0f);
    AssertText(4, "33s", 266.0f, 214.0f);
    assert(queue.requests[0].color == 0x55ffffff && queue.requests[0].mode == 0);
    assert(queue.requests[1].color == 0x33ffffff && queue.requests[3].color == 0x33808080);

    ClearFrame();
    distortionStorage.get().encoded = 0;
    int whole = 0, hundredths = 0;
    ReadSessionDistortionBestTime(&whole, &hundredths);
    assert(whole == 999 && hundredths == 99);
    g_StageDistortionGate = 0;
    g_StageResourceFlags = 0x10;
    g_StageVariant = 2;
    scoreStorage.get().records[0].stages[0][1].value = 65000;
    hasBonus = false;
    assert(SessionHostOverlayCallback(&host) == 1);
    assert(bonusFinds == 1 && !effect.effectActive && !effect.effectId && releases == 1 && releasedId == 73);
    AssertText(0, "650,000", 620.0f, 48.0f);
    puts("host drawing: banks, styled scores, life bars and distortion time");
}
