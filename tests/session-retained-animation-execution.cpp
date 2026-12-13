#include "SessionRetainedAnimationExecution.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SessionRetainedAnimationTick.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "ReplayStartup.hpp"
#include "RuntimeSessionStart.hpp"
#include "SceneAnimationFactory.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SessionHostState.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionScore.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

// Fixture selectors are independent test data, not a retained-resource dump.
int g_RetainedCharacterScripts[3] = {31, 30, 27};
int g_RetainedStageScripts[8] = {0, 11, 12, 13, 14, 15, 16, 17};
int g_RetainedCharacterChildScripts[3][3] = {{100, 101, 102}};
int g_RetainedCharacterSpriteBases[3][3] = {{10, 20, 30}};
int g_RetainedStageChildScripts[8][3] = {{0}, {0}, {200, 201, 202}, {210, 211, 212}};
int g_RetainedStageSpriteBases[8][3] = {{0}, {0}, {40, -1, 50}, {-1, 60, 70}};
int g_RetainedStage5ChildScripts[3] = {300, 301, 302}, g_RetainedStage5SpriteBases[3] = {60, -1, 70};
int g_RetainedStage7ChildScripts[3] = {400, 401, 402}, g_RetainedStage7SpriteBases[3] = {80, 90, -1};

InputStateView g_InputState;
MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
SecondaryMasterView *g_SecondaryMaster;
SessionSettingsPrefixView g_SessionSettings;
void *g_SessionOwner43e4;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
int g_SecondaryActorDifficulty;
unsigned int g_StageResourceFlags, g_StageVariant;
const char **g_SessionHostAssetTable;
float g_AnimationTimeScale = 1.0f;
char g_EndingDecodedText[256];

namespace
{
template<class T> struct Storage
{
    __declspec(align(8)) unsigned char bytes[sizeof(T)];
    T &get() { return *reinterpret_cast<T *>(bytes); }
};
Storage<SessionRetainedAnimationStorageView> childStorage;
Storage<SessionHostStorageView> hostStorage;
Storage<SessionReferencesLifetimePrefixView> referenceStorage;
Storage<SecondaryMasterView> masterStorage;
Storage<ScoreRecordingWorkspaceView> scoreStorage;
Storage<SceneAnimationVmView[8]> vmStorage;
Storage<ReplayStartupPayloadView> payloadStorage;
Storage<ReplaySessionView> replayStorage;
SessionRetainedAnimationStorageView &child = childStorage.get();
SessionHostStorageView &host = hostStorage.get();
RuntimeSessionStartView dialogue;
const char *assets[16];
const unsigned char *redirect;
int eventCount, events[32], cleared, drawCount, created, createdScripts[20];
void *createdFiles[20];
int menuSound, musicIndex, musicMode, results, replayMenu, releases, refreshes, stageAdvances;
int lookupCount, lookupScripts[12], bindingCount, boundSprites[12];
int advanceStageAtBind;
unsigned int lookedUp[12];
unsigned int rendererMarkers[3];
RenderBatchView *layoutRenderers[4];
int layoutLookups[4];
bool observeLayout;
const unsigned char *heightRecord;
unsigned char *liveHeightOperand;
const int heightValues[4] = {-16777217, 16777217, -5, 7};
int heightLookups;
float fades[4];
int fadeCount;

struct DrawCall
{
    int slot, font, x;
    unsigned int color, spacing;
    char text[32];
} draws[16];

struct Script
{
    unsigned char bytes[512];
    size_t size;
    Script() : size(0) {}
    const unsigned char *Add(unsigned short frame, unsigned char opcode,
        unsigned char length = 0, const void *data = 0)
    {
        assert(size + 4 + length <= sizeof(bytes));
        unsigned char *record = bytes + size;
        memcpy(record, &frame, 2);
        record[2] = opcode;
        record[3] = length;
        if (length) memcpy(record + 4, data, length);
        size += 4 + length;
        return record;
    }
    void Integer(unsigned short frame, unsigned char opcode, int value) { Add(frame, opcode, 4, &value); }
    void Text(unsigned short frame, unsigned char opcode, const char *text)
    {
        unsigned char data[64], key = 0x77, step = 7;
        const size_t length = strlen(text) + 1;
        assert(length <= sizeof(data));
        for (size_t i = 0; i < length; ++i)
        {
            data[i] = text[i] ^ key;
            key += step;
            step += 0x10;
        }
        Add(frame, opcode, static_cast<unsigned char>(length), data);
    }
};

SceneAnimationVmView &Vm(int index) { return vmStorage.get()[index]; }
RenderBatchView *RendererMarker(int index)
{ return reinterpret_cast<RenderBatchView *>(&rendererMarkers[index]); }
ReplayInputRepeatView &Input() { return *reinterpret_cast<ReplayInputRepeatView *>(&g_InputState); }
ActorInstructionSettingsView &InstructionSettings()
{ return *reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings); }
RuntimeSessionStartSettingsView &Settings()
{ return *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings); }
void Start(const Script &script)
{
    memset(childStorage.bytes, 0, sizeof(childStorage.bytes));
    child.entry = script.bytes;
    child.secondTime.scale = &g_AnimationTimeScale;
    child.secondTime.flags = 1;
    child.thirdTime.scale = &g_AnimationTimeScale;
    child.thirdTime.flags = 1;
    for (int i = 0; i < 8; ++i) child.animationIds[i] = 2000 + i;
    for (int i = 0; i < 3; ++i) child.colors[i] = 0x123456 + i;
    Input().current = Input().pressed = 0;
    eventCount = cleared = drawCount = created = lookupCount = bindingCount = fadeCount = 0;
    advanceStageAtBind = -1;
    menuSound = musicIndex = musicMode = results = replayMenu = releases = refreshes = stageAdvances = 0;
    redirect = 0;
}
}

AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id)
{
    if (id.value < 2000 || id.value >= 2008) return 0;
    const int slot = id.value - 2000;
    if (liveHeightOperand && child.entry == heightRecord)
    {
        assert(heightLookups < 4 && slot == 3 + heightLookups);
        memcpy(liveHeightOperand, &heightValues[heightLookups], sizeof(int));
        ++heightLookups;
    }
    if (observeLayout)
    {
        assert(slot >= 3 && slot <= 6);
        // The first lookup is in the offset-copy service; observe the second.
        int &calls = layoutLookups[slot - 3];
        assert(++calls <= 2);
        if (calls == 2)
        {
            layoutRenderers[slot - 3] = renderer;
            if (slot == 3) g_RenderBatch = RendererMarker(1);
            if (slot == 5) g_RenderBatch = RendererMarker(2);
            if (slot == 6) assert(Vm(5).extraOffset.y == 0.0f);
        }
    }
    return reinterpret_cast<AnimationVmView *>(&Vm(slot));
}
AnimationVmView *__stdcall ClearMissingAnimationId(unsigned int *id)
{
    ++cleared;
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (!vm) *id = 0;
    return vm;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert(eventCount < 32);
    events[eventCount++] = static_cast<int>(id.value * 10 + event);
    if (redirect)
    {
        child.entry = redirect;
        redirect = 0;
    }
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags && file && created < 20);
    createdFiles[created] = file;
    createdScripts[created++] = script;
    return AnimationVmId(2000);
}
AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *id, int script)
{
    assert(id == &child.animationIds[0] || id == &child.animationIds[1]);
    lookupScripts[lookupCount] = script;
    lookedUp[lookupCount++] = *id;
    return AnimationVmId(2007);
}
int AnimationDocumentView::BindSprite(AnimationVmView *vm, int sprite)
{
    assert(vm == reinterpret_cast<AnimationVmView *>(&Vm(7)));
    boundSprites[bindingCount++] = sprite;
    if (bindingCount == advanceStageAtBind) ++g_StageVariant;
    return 0;
}
void __cdecl SceneAnimationVmView::FormatPositionedText(int font, COLORREF foreground,
    COLORREF shadow, int x, unsigned int spacing, const char *text, ...)
{
    assert(!shadow && drawCount < 16 && strlen(text) < sizeof(draws[0].text));
    DrawCall &draw = draws[drawCount++];
    draw.slot = static_cast<int>(this - &Vm(0));
    draw.font = font;
    draw.x = x;
    draw.color = foreground;
    draw.spacing = spacing;
    strcpy(draw.text, text);
}
void __fastcall QueueMenuSound(int, int sound) { assert(sound == 0); ++menuSound; }
int __stdcall PlaySessionMusic(int track, int index) { musicMode = track; musicIndex = index; return 0; }
int __stdcall QueueSessionMusicFade(float seconds) { fades[fadeCount++] = seconds; return 0; }
void __cdecl OpenCompletedReplayResultMenu() { ++results; }
void __cdecl ShowReplayEndMenu() { ++replayMenu; }
void __cdecl ReleaseSecondaryOptions() { ++releases; }
void __cdecl UpdateSessionOwner43c4Selection() { assert(releases == 1); ++refreshes; }
void __cdecl AdvanceSessionStageVariant() { ++stageAdvances; ++g_StageVariant; }

int main()
{
    g_SessionOwner43e4 = &host;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(referenceStorage.bytes);
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(&dialogue);
    g_SecondaryMaster = &masterStorage.get();
    g_ReplayRecordingWorkspace = &scoreStorage.get();
    g_ReplaySession = &replayStorage.get();
    g_ReplaySession->payload = &payloadStorage.get();
    host.attachedFile = reinterpret_cast<AnimationDocumentView *>(&host);
    host.retainedFile = reinterpret_cast<AnimationFileView *>(&child);
    referenceStorage.get().file = reinterpret_cast<AnimationFileView *>(referenceStorage.bytes);
    AnimationDocumentView **masterFiles = reinterpret_cast<AnimationDocumentView **>(masterStorage.bytes + 0x48);
    masterFiles[0] = reinterpret_cast<AnimationDocumentView *>(masterStorage.bytes);
    masterFiles[1] = reinterpret_cast<AnimationDocumentView *>(scoreStorage.bytes);
    g_SessionHostAssetTable = assets;
    assets[14] = reinterpret_cast<const char *>(15);
    Vm(7).file = host.attachedFile;

    Script creation;
    creation.Add(0, 1); creation.Add(0, 2); creation.Add(0, 3); creation.Add(0, 19);
    creation.Add(0, 20); creation.Add(0, 22);
    const float seconds = 4.5f;
    creation.Add(0, 27, 4, &seconds);
    const unsigned char *future = creation.Add(150, 0);
    Start(creation);
    child.index = 2;
    g_StageVariant = 5;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    assert(created == 5 && createdScripts[0] == 31 && createdScripts[1] == 10 && createdScripts[2] == 52);
    assert(createdScripts[3] == 2 && createdScripts[4] == 14);
    assert(createdFiles[1] == masterFiles[1] && createdFiles[4] == masterFiles[0]);
    assert(musicMode == 1 && musicIndex == 15 && fadeCount == 2 && fades[0] == 2.0f && fades[1] == 4.5f);

    Script text;
    text.Add(0, 9); text.Text(0, 15, "header"); text.Text(0, 16, "suffix");
    text.Text(0, 17, "|-3,7,style"); text.Text(0, 17, "first");
    text.Text(0, 17, "|9,11,tail"); text.Text(0, 17, "second");
    text.Integer(0, 25, -42); text.Add(0, 18);
    future = text.Add(120, 0);
    Start(text);
    child.vectors[2].x = 76.0f;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    assert(child.unknown09c == 2 && child.unknown090 == 2);
    assert(events[0] == 20018 && events[1] == 20008 && events[2] == 20028);
    assert(drawCount == 10 && cleared == 8 && draws[0].slot == 3 && draws[1].slot == 4);
    assert(draws[0].font == 1 && draws[0].color == 0x123458 && !strcmp(draws[0].text, "header"));
    assert(draws[4].spacing == 1 && draws[5].spacing == 1);
    assert(draws[6].slot == 5 && draws[6].font == 2 && draws[6].x == -3 && draws[6].spacing == 7);
    assert(draws[8].slot == 6 && draws[8].x == 9 && !strcmp(draws[8].text, "tail"));
    assert(!child.unknown094 && !child.unknown098);
    for (int i = 3; i < 7; ++i) assert(Vm(i).offset.x == 76.0f && Vm(i).extraOffset.y == -42.0f);

    for (int layout = 0; layout < 3; ++layout)
    {
        Script geometry;
        geometry.Add(0, static_cast<unsigned char>(7 + layout));
        future = geometry.Add(10, 0);
        Start(geometry);
        child.vectors[layout].x = 20.0f + layout;
        child.unknown094 = child.unknown098 = 1;
        child.unknown090 = 2;
        for (int slot = 3; slot < 7; ++slot) Vm(slot).extraOffset.y = 30.0f + slot;
        memset(layoutRenderers, 0, sizeof(layoutRenderers));
        memset(layoutLookups, 0, sizeof(layoutLookups));
        g_RenderBatch = RendererMarker(0);
        observeLayout = true;
        assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
        observeLayout = false;
        g_RenderBatch = 0;
        assert(layoutRenderers[0] == RendererMarker(0));
        assert(layoutRenderers[1] == RendererMarker(layout == 1 ? 1 : 0));
        assert(layoutRenderers[2] == RendererMarker(1) && layoutRenderers[3] == RendererMarker(2));
        assert(child.unknown09c == layout && !child.unknown094 && !child.unknown098);
        assert(child.unknown090 == (layout == 2 ? 2u : 0u));
        for (int slot = 3; slot < 7; ++slot)
        {
            assert(layoutLookups[slot - 3] == 2);
            assert(Vm(slot).offset.x == 20.0f + layout && Vm(slot).extraOffset.y == 0.0f);
        }
    }

    Script height;
    height.Text(0, 15, "ab"); // Seven bytes, so the following operand is unaligned.
    int originalHeight = 42;
    heightRecord = height.Add(0, 25, sizeof(originalHeight), &originalHeight);
    future = height.Add(10, 0);
    Start(height);
    liveHeightOperand = height.bytes + (heightRecord - height.bytes) + 4;
    assert((reinterpret_cast<size_t>(liveHeightOperand) & 3u) != 0);
    heightLookups = 0;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    liveHeightOperand = 0;
    heightRecord = 0;
    assert(heightLookups == 4);
    assert(Vm(3).extraOffset.y == -16777216.0f && Vm(4).extraOffset.y == 16777216.0f);
    assert(Vm(5).extraOffset.y == -5.0f && Vm(6).extraOffset.y == 7.0f);

    Script binding;
    binding.Integer(0, 13, 2); binding.Integer(0, 14, 3); binding.Add(1, 0);
    Start(binding);
    g_StageVariant = 2;
    assert(!ExecuteSessionRetainedAnimation(&child));
    assert(lookupCount == 5 && bindingCount == 5 && lookedUp[0] == 2000 && lookedUp[3] == 2001);
    assert(lookupScripts[3] == 200 && lookupScripts[4] == 202 && boundSprites[3] == 43 && boundSprites[4] == 53);
    Start(binding);
    advanceStageAtBind = 4;
    assert(!ExecuteSessionRetainedAnimation(&child));
    assert(g_StageVariant == 3 && bindingCount == 6 && lookupCount == 6);
    assert(lookupScripts[3] == 200 && lookupScripts[4] == 211 && lookupScripts[5] == 212);
    assert(boundSprites[3] == 43 && boundSprites[4] == 63 && boundSprites[5] == 73);
    Start(binding);
    child.index = 2;
    g_StageVariant = 5;
    assert(!ExecuteSessionRetainedAnimation(&child));
    assert(lookupCount == 5 && bindingCount == 5 && lookupScripts[3] == 300 && lookupScripts[4] == 302);
    assert(boundSprites[3] == 63 && boundSprites[4] == 73);

    Script wait;
    wait.Integer(0, 11, 4);
    future = wait.Add(9, 12);
    wait.Add(40, 0);
    Start(wait);
    child.value08c = 3;
    const unsigned char *waiting = child.entry;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == waiting && child.value08c == 2);
    assert(child.thirdTime.current == 3 && child.secondTime.current == 0 && !menuSound);
    Input().pressed = 1;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    assert(!child.thirdTime.current && child.secondTime.current == 1 && menuSound == 1);
    child.unknown090 = 1;
    Input().pressed = 0;
    Input().current = 0x200;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.value08c == 1);
    assert(child.secondTime.previous == 9 && child.secondTime.current == 10);
    Start(wait);
    child.unknown090 = 1;
    Input().current = 0x200;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future && !menuSound);

    Script live;
    live.Add(0, 23); live.Add(0, 24);
    const unsigned char *skip = live.Add(0, 6);
    future = live.Add(70, 0);
    Start(live);
    redirect = skip;
    g_AnimationTimeScale = 0.5f;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    assert(eventCount == 1 && events[0] == 20007 && child.secondTime.fraction == 0.5f && !child.secondTime.current);
    g_AnimationTimeScale = 1.0f;
    child.secondTime.current = 70;
    InstructionSettings().value = 2;
    InstructionSettings().progress = 123;
    assert(ExecuteSessionRetainedAnimation(&child) == -1 && child.entry == future);
    assert(!InstructionSettings().value && !InstructionSettings().progress && child.secondTime.current == 70);

    Start(wait);
    child.firstTime.scale = &g_AnimationTimeScale;
    assert(TickStandaloneRetainedAnimation(&child) == 0);
    assert(child.firstTime.current == 1 && !child.secondTime.current && child.entry == wait.bytes);
    child.entry = future;
    child.secondTime.current = 70;
    assert(TickStandaloneRetainedAnimation(&child) == 1);
    assert(child.firstTime.current == 1 && child.secondTime.current == 70 && child.entry == future);

    Script complete;
    complete.Add(0, 21);
    future = complete.Add(9, 0);
    Start(complete);
    g_SecondaryActorDifficulty = 1;
    g_StageVariant = 6;
    Settings().lives = 2; Settings().bombs = 3; Settings().power = 57; Settings().value38 = 12000;
    assert(!ExecuteSessionRetainedAnimation(&child) && child.entry == future);
    assert(releases == 1 && refreshes == 1 && !results && !replayMenu);
    assert(Settings().score == 1008200 && (host.flags & 0x230) == 0x230);
    assert(*reinterpret_cast<unsigned int *>(hostStorage.bytes + 0x6d48) == 10082000);
    assert(scoreStorage.get().records[0].stages[1][5].available == 1);
    assert(scoreStorage.get().records[0].stages[1][5].unknown004 == 1);
    assert(scoreStorage.get().records[0].difficultyCounts[1] == 1);

    Start(complete);
    g_StageVariant = 3;
    assert(!ExecuteSessionRetainedAnimation(&child) && stageAdvances == 1 && g_StageVariant == 4);
    assert(reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode == 12);
    Start(complete);
    g_StageVariant = 7;
    g_SecondaryActorDifficulty = 4;
    Settings().score = 0;
    *reinterpret_cast<int *>(replayStorage.bytes + 0x10) = 1;
    assert(!ExecuteSessionRetainedAnimation(&child) && replayMenu == 1 && !results);
    assert(Settings().score == 1808200 && scoreStorage.get().records[0].difficultyCounts[4] == 0);
    Start(complete);
    g_StageResourceFlags = 0x10;
    assert(!ExecuteSessionRetainedAnimation(&child) && results == 1 && !stageAdvances && !replayMenu);
    puts("retained interpreter: clocks, live cursor, text, child sprites and completion");
}
