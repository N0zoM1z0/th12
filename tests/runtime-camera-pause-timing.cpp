#include "RuntimeSceneStartup.hpp"
#include "StageSceneDrawing.hpp"
#include "PauseRecordTimingLifetime.hpp"
#include "PauseRecordFrameTiming.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
PauseRecordTimingView *g_PauseRecordTiming;
AsciiSceneView *g_AsciiScene;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
namespace
{
double clockSample;
void StoreWord(unsigned char *bytes, unsigned int offset, unsigned int value)
{
    memcpy(bytes + offset, &value, sizeof(value));
}
void StoreFloat(unsigned char *bytes, unsigned int offset, float value)
{
    memcpy(bytes + offset, &value, sizeof(value));
}
void ExpectedCamera(unsigned char *bytes, int index, bool restricted)
{
    // Independent physical expectations, including every untouched byte.
    StoreFloat(bytes, 0x00, 0); StoreFloat(bytes, 0x04, 0);
    StoreFloat(bytes, 0x08, index == 1 ? 0.0f : 1000.0f);
    for (unsigned int i = 0x0c; i < 0x24; i += 4)
        StoreFloat(bytes, i, i == 0x1c ? 1.0f : 0.0f);
    for (unsigned int i = 0x3c; i < 0x48; i += 4) StoreFloat(bytes, i, 0);
    StoreFloat(bytes, 0x48, 0.5235987901687622f);
    unsigned int x = 0, y = 0, width = 640, height = 480;
    if (index == 0 && restricted) { x = 32; y = 16; width = 384; height = 448; }
    if (index == 2)
    {
        if (restricted) { x = 13; width = 422; }
        else { width = 512; height = 512; }
    }
    StoreWord(bytes, 0xcc, x); StoreWord(bytes, 0xd0, y);
    StoreWord(bytes, 0xd4, width); StoreWord(bytes, 0xd8, height);
    StoreFloat(bytes, 0xdc, 0); StoreFloat(bytes, 0xe0, 1);
    StoreWord(bytes, 0xe4, index == 1 ? 1 : 0);
}
void CheckCamera(bool restricted)
{
    MainRuntimeView receiver;
    memset(&receiver, 0x6b, sizeof(receiver));
    receiver.flags = restricted ? 0x4000 : 0;
    MainRuntimeView original = receiver;
    memset(&g_MainRuntime, 0xa5, sizeof(g_MainRuntime));
    // Deliberately disagree with the receiver's flag.
    g_MainRuntime.flags = restricted ? 0 : 0x4000;
    MainRuntimeView expected = g_MainRuntime;
    for (int i = 0; i < 3; ++i)
        ExpectedCamera(reinterpret_cast<unsigned char *>(&expected) + 0x204 + i * 0x118, i, restricted);
    InitializeRuntimeCameras(&receiver);
    assert(!memcmp(&receiver, &original, sizeof(receiver)));
    assert(!memcmp(&g_MainRuntime, &expected, sizeof(expected)));
}
void CheckDraw(PauseRecordTimingView *owner, float rate, unsigned int color, const char *text)
{
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    int index = queue->count;
    owner->rate = rate;
    assert(owner->drawChain->callback(owner) == 1 && queue->count == index + 1);
    AsciiQueuedText &request = queue->requests[index];
    assert(!strcmp(request.text, text));
    assert(request.color == color && request.font == 1);
    assert(request.position.x == 588 && request.position.y == 470 && request.position.z == 0);
    assert(g_AsciiScene->selectedIndex == -1);
}
void AssertLocks()
{
    for (int i = 0; i < 12; ++i) assert(g_MainRuntime.criticalDepth[i] == 0);
}
}

// Deterministic clock boundary, not a substitute production provider.
double __cdecl GetFrameClockSeconds() { return clockSample; }

int main()
{
    CheckCamera(false); CheckCamera(true);
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    ChainManagerView chain;
    memset(&chain, 0, sizeof(chain));
    chain.updateHead.link.element = &chain.updateHead;
    chain.drawHead.link.element = &chain.drawHead;
    g_ChainManager = &chain;
    PauseRecordTimingView *owner = CreatePauseRecordTiming();
    assert(owner && g_PauseRecordTiming == owner && owner->flags == 2);
    assert(!owner->updateChain && owner->drawChain && owner->drawChain->priority == 62);
    assert(owner->drawChain->flags == 3 && owner->drawChain->context == owner);
    assert(owner->drawChain->callback == PauseRecordTimingDrawCallback);
    assert(chain.drawHead.link.next == &owner->drawChain->link);
    assert(!owner->frames && !owner->last && !owner->elapsed && !owner->limit);
    AssertLocks();
    assert(owner->drawChain->callback(owner) == 1); // absent ASCII scene
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(g_AsciiScene);
    g_AsciiScene->scaleX = g_AsciiScene->scaleY = 1;
    int &mode = reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode;
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    mode = 15; assert(owner->drawChain->callback(owner) == 1 && !queue->count);
    mode = 4; assert(owner->drawChain->callback(owner) == 1 && !queue->count);
    mode = 3;
    CheckDraw(owner, 25.25f, 0xff5050ffu, "25.3fps");
    CheckDraw(owner, 35.25f, 0xffa0a0ffu, "35.3fps");
    CheckDraw(owner, 45.25f, 0xffffffffu, "45.3fps");
    CheckDraw(owner, 30.0f, 0xffa0a0ffu, "30.1fps");
    // The actual VC9 CRT rounds the binary double 40.0+0.05 down here.
    CheckDraw(owner, 40.0f, 0xffffffffu, "40.0fps");
    // Real timing arithmetic with a deterministic source-only clock.
    SecondaryDialogueSessionView dialogue;
    memset(&dialogue, 0, sizeof(dialogue)); g_SecondaryDialogueSession = &dialogue;
    unsigned int &dialogueFlags = *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&dialogue) + 0x60);
    dialogueFlags = 0x80;
    owner->frames = 70; clockSample = 1;
    assert(UpdatePauseRecordFrameTiming() == 1);
    assert(owner->last == 1 && owner->rate == 70 && owner->overRateCount == 1);
    assert(owner->elapsed == 60 && owner->limit == 60 && owner->frames == 1 && !dialogueFlags);
    owner->frames = 30; clockSample = 2;
    assert(UpdatePauseRecordFrameTiming() == 1);
    assert(owner->rate == 30 && !owner->overRateCount && owner->elapsed == 90 && owner->limit == 120);
    dialogueFlags = 0x94; owner->frames = 60; clockSample = 3;
    assert(UpdatePauseRecordFrameTiming() == 1);
    assert(owner->elapsed == 90 && owner->limit == 120 && dialogueFlags == 0x14);
    clockSample = 2.5; assert(UpdatePauseRecordFrameTiming() == 1 && owner->last == 2.5 && owner->frames == 2);
    DeleteGlobalPauseRecordTiming();
    assert(!g_PauseRecordTiming && !chain.drawHead.link.next);
    DeleteGlobalPauseRecordTiming(); AssertLocks();
    owner = CreatePauseRecordTiming(); assert(owner);
    assert(DestroyAndFreePauseRecordTiming(owner) == owner);
    assert(!g_PauseRecordTiming && !chain.drawHead.link.next); AssertLocks();
    free(g_AsciiScene);
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    return 0;
}
