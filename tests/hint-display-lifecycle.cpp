#include "HintDisplayLifecycle.hpp"
#include "HintDataSaving.hpp"
#include "SecondaryEffectList.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationFactory.hpp"
#include "SpriteText.hpp"
#include "GameplaySceneLoading.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "SecondaryReferenceState.hpp"
#include "SharedFile.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <new>

MainRuntimeView g_MainRuntime;
ArchiveStateView g_GameArchive;
HANDLE g_SharedFile = INVALID_HANDLE_VALUE;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
HintDisplayOwnerView *g_HintDisplayOwner;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SessionSettingsPrefixView g_SessionSettings;
unsigned int g_StageVariant = 2;
float g_AnimationTimeScale = 1.0f;

namespace
{
SceneVmRegistryView *registry;
SceneVmPoolView *pool;
SceneAnimationFileView file;
AnimationSpriteView sprite;
AnimationDocumentTextureView texture;
unsigned char scriptByte;
unsigned char *scripts[24];
ChainManagerView chains;
SecondaryReferenceStateView references;
int renders, executions;
struct RenderObservation { int height, x; std::string text; } rendered[16];
const char autoFile[] = "hint/hint_auto.txt", userFile[] = "hint/hint_user.txt";
unsigned char &Mode() { return reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1ea]; }
void WriteInput(const char *path, const std::string &input)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    DWORD length = static_cast<DWORD>(input.size() + 1), written = 0;
    assert(WriteFile(file, input.c_str(), length, &written, 0) && written == length);
    assert(CloseHandle(file));
}
std::string ReadOutput(const char *path)
{
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    DWORD length = GetFileSize(file, 0), got = 0;
    std::string result(length, '\0');
    assert(ReadFile(file, &result[0], length, &got, 0) && got == length);
    assert(CloseHandle(file));
    return result;
}
int Occurrences(const std::string &s, const char *needle)
{
    int count = 0;
    for (size_t i = 0; (i = s.find(needle, i)) != std::string::npos; i += strlen(needle)) ++count;
    return count;
}
HintDataView *AddHint(HintListLink &head, const char *text, int count, int base,
    float scale, int align, int remain)
{
    HintDataView *hint = new HintDataView;
    strcpy(hint->text, text);
    hint->x = 12.75f; hint->y = -5.75f; hint->z = 3.0f;
    hint->count = count; hint->base = base; hint->align = align;
    hint->remain = remain; hint->scale = scale; hint->textWidth = 40;
    hint->time = 60; hint->color = 0xc80c2238;
    AppendSecondaryEffectNode(reinterpret_cast<SecondaryEffectNodeView *>(&head),
        reinterpret_cast<SecondaryEffectNodeView *>(&hint->link));
    return hint;
}
SceneAnimationVmView *Lookup(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
unsigned char Alpha(SceneAnimationVmView *vm) { return static_cast<unsigned char>(vm->color >> 24); }
void PositionReference(float x, float y)
{
    references.position.x = x - 224; references.position.y = y - 16;
}
void AssertLocks()
{
    for (int i = 0; i < 12; ++i) assert(g_MainRuntime.criticalDepth[i] == 0);
}
}

// Only these observation boundaries are substituted: archive path is outside
// the fixture, logging is ignored, interpreter supplies the test sprite, and
// the lower adapter records actual formatter output rather than invoking GDI.
unsigned char *__stdcall ReadArchivedFile(ArchiveStateView *, const char *, unsigned char *)
{ assert(false); return 0; }
void __cdecl InputAcquireHook(const char *, ...) {}
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(raw);
    assert(g_MainRuntime.criticalDepth[9] == 1 && vm->file == &file);
    assert(vm->scriptId >= 4 && vm->scriptId <= 23 && vm->layer == 23);
    vm->sprite = &sprite; vm->height = 40; vm->scaleY = 1;
    ++executions;
    return 0;
}
void __stdcall RenderSpriteText(int height, const char *text, int font,
    IDirect3DTexture9 *actualTexture, const AnimationSpriteView *actualSprite,
    int x, COLORREF foreground, COLORREF shadow, int solid, unsigned int spacing)
{
    assert(renders < 16 && actualSprite == &sprite && actualTexture == texture.texture);
    assert(font == 0 && foreground == 0xffffff && !shadow && !solid && !spacing);
    rendered[renders].height = height; rendered[renders].x = x;
    rendered[renders].text = text; ++renders;
}

int main()
{
    // A dedicated ignored test directory; never write a user/game hint file.
    assert(SetCurrentDirectoryA("build/tests/hint-display-lifecycle"));
    CreateDirectoryA("hint", 0);
    DeleteFileA(autoFile); DeleteFileA(userFile);
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    memset(&chains, 0, sizeof(chains));
    chains.updateHead.link.element = &chains.updateHead;
    chains.drawHead.link.element = &chains.drawHead;
    g_ChainManager = &chains;
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    assert(registry);
    pool = reinterpret_cast<SceneVmPoolView *>(registry);
    for (int i = 0; i < 4096; ++i) new (&pool->vms[i]) SceneAnimationVmView;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&references);
    memset(&references, 0, sizeof(references));
    memset(&file, 0, sizeof(file));
    memset(&sprite, 0, sizeof(sprite)); memset(&texture, 0, sizeof(texture));
    for (int i = 0; i < 24; ++i) scripts[i] = &scriptByte;
    file.scripts = scripts; sprite.width = 128.75f; sprite.texture = &texture;
    reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime)->textFile = &file;
    reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings)->value = 7;

    // Real factory, registration and pause; no files loaded in mode zero.
    Mode() = 0;
    HintDisplayOwnerView *owner = CreateHintDisplayOwner();
    assert(owner == g_HintDisplayOwner && owner->flags == 2 && !owner->elapsed);
    assert(owner->primary[0].data == reinterpret_cast<HintDataView *>(owner));
    assert(owner->secondary[7].data == reinterpret_cast<HintDataView *>(owner));
    assert(chains.updateHead.link.next == &owner->updateChain->link);
    assert(chains.drawHead.link.next == &owner->drawChain->link);
    assert(owner->updateChain->priority == 26 && owner->drawChain->priority == 53);
    assert(owner->updateChain->context == owner && owner->drawChain->context == owner);
    assert(owner->updateChain->callback == HintDisplayUpdateCallback && owner->drawChain->callback == HintDisplayDrawCallback);
    assert(owner->drawChain->callback(owner) == 1);
    PauseHintDisplay(owner);
    assert((owner->updateChain->flags & 3) == 3 && (owner->drawChain->flags & 3) == 3);
    AssertLocks();

    // Exercise three real text formatting, publication and scale-tween arms.
    HintDataView *waiting = AddHint(owner->primary[2], "wait", 4, 8, 1, 0, -1);
    AddHint(owner->primary[2], "small", 1, 0, 1, 0, -1);
    AddHint(owner->primary[2], "medium", 1, 7, 1.5f, 1, -1);
    AddHint(owner->primary[2], "large", 0, 8, 3, 2, -1);
    SceneAnimationVmView old, child;
    old.flags.value = 5; child.flags.value = 8;
    old.drawNode.next = &child.drawNode; old.drawNode.previous = 0;
    child.drawNode.vm = &child; child.drawNode.next = 0;
    AnimationVmId oldId = PublishSceneVmSecondaryBack(&old);
    owner->ids[0] = oldId.value;
    assert(PublishReadyHints(owner->primary[2].next, owner) == 0);
    assert(waiting->count == 4 && owner->primary[2].next == &waiting->link && !waiting->link.next);
    assert(owner->cursor == 3 && renders == 3 && executions == 3 && file.unknown130 == 3);
    assert(old.flags.value == 0x10000005 && child.flags.value == 0x10000008);
    const int expectedSize[] = {15,22,30}, expectedScript[] = {4,15,16};
    const float expectedScale[] = {1,.75f,1.5f};
    const int expectedX[] = {64-17,0,56}; // byte lengths and actual native formatter advances
    for (int i = 0; i < 3; ++i)
    {
        SceneAnimationVmView *vm = Lookup(owner->ids[i]);
        assert(vm && vm->scriptId == expectedScript[i] && vm->layer == 23);
        assert(vm->unknown498[4] == expectedSize[i] && vm->unknown498[5] == expectedSize[i]);
        assert(rendered[i].height == expectedSize[i] && rendered[i].x == expectedX[i]);
        assert(vm->offset.x == 236.75f && vm->offset.z == 3 && owner->widths[i] == 40);
        assert(vm->offset.y == -5.75f + 8.0f * (i == 0 ? 1 : i == 1 ? 1.5f : 3) + 16);
        assert(owner->positions[i].x == vm->offset.x + (i == 0 ? 0 : i == 1 ? 20 : -20));
        AnimationVmExecutionView *ex = reinterpret_cast<AnimationVmExecutionView *>(vm);
        assert(ex->scaleTween.duration == 8 && ex->scaleTween.mode == 4);
        assert(ex->scaleTween.initial.x == expectedScale[i] && ex->scaleTween.initial.y == expectedScale[i]);
        assert(ex->scaleTween.target.x == expectedScale[i] * 1.5f && ex->scaleTween.target.y == 0);
        assert(ex->integers[0] == 60 && ex->integers[1] == 200 && vm->color == 0x000c2238);
        assert((vm->flags.value & 0x180000) == (i == 0 ? 0 : i == 1 ? 0x80000 : 0x100000));
    }
    assert(rendered[0].text == "small" && rendered[1].text == "medium" && rendered[2].text == "large");
    // Distinct full opacity regions, missing ID and active-alpha-tween gate.
    SceneAnimationVmView *vm = Lookup(owner->ids[0]);
    AnimationVmExecutionView *ex = reinterpret_cast<AnimationVmExecutionView *>(vm);
    owner->ids[8] = 0xfedcba98; owner->previousBase = 6; owner->baseElapsed = 99;
    const float delta[][2] = {{0,0},{36,0},{0,36},{80,0},{20,20}};
    const int alpha[] = {50,125,125,200,200};
    for (int i = 0; i < 5; ++i)
    {
        PositionReference(owner->positions[0].x + delta[i][0], owner->positions[0].y + delta[i][1]);
        assert(owner->updateChain->callback(owner) == 1 && Alpha(vm) == alpha[i]);
        assert(owner->elapsed == i + 1 && owner->baseElapsed == 1 && !owner->ids[8]);
    }
    ex->alphaTween.duration = 5; vm->color = 0x7b0c2238;
    PositionReference(owner->positions[0].x, owner->positions[0].y);
    assert(UpdateHintDisplay(owner) == 1 && Alpha(vm) == 123);
    ex->alphaTween.duration = 0;
    owner->previousBase = 7; owner->baseElapsed = 40;
    assert(UpdateHintDisplay(owner) == 1 && Alpha(vm) == 50 && owner->baseElapsed == 41);
    AssertLocks();
    // Ring wrap and destruction must mark both lists and clear the singleton.
    owner->cursor = 9;
    AddHint(owner->primary[2], "wrap", 1, 7, 1, 0, -1);
    assert(PublishReadyHints(owner->primary[2].next, owner) == 0 && owner->cursor == 0 && owner->ids[9]);
    SceneAnimationVmView *wrapped = Lookup(owner->ids[9]);
    DestroyHintDisplayOwner(owner);
    assert(!g_HintDisplayOwner && !chains.updateHead.link.next && !chains.drawHead.link.next);
    assert((vm->flags.value & 0x10000000) && (wrapped->flags.value & 0x10000000));
    for (int i = 0; i < 10; ++i) assert(!owner->ids[i]);
    operator delete(owner);
    DeleteHintDisplayOwner(0); AssertLocks();

    // Mode 2 loads auto (both banks) and user (primary only), then saves the
    // retained secondary bank with the real shared-file writer on deletion.
    WriteInput(autoFile, "Version:0.0\nStage:2\nTips\nText: \"automatic\"\nRemain: 4\nEnd\n");
    WriteInput(userFile, "Stage:2\nTips\nText: \"user-only\"\nEnd\n");
    Mode() = 2; owner = CreateHintDisplayOwner();
    assert(!strcmp(owner->primary[2].next->data->text, "automatic"));
    assert(!strcmp(owner->primary[2].next->next->data->text, "user-only"));
    assert(!owner->secondary[2].next->next);
    AddHint(owner->secondary[2], "negative", 17, 53, 1.5f, 2, -1);
    AddHint(owner->secondary[2], "skip-zero", 1, 0, 1, 0, 0);
    for (int i = 0; i < 260; ++i) AddHint(owner->secondary[3], "cap", 3, 1, 1, 1, 1);
    DeleteHintDisplayOwner(owner);
    AssertLocks(); assert(!g_HintDisplayOwner && !chains.updateHead.link.next && !chains.drawHead.link.next);
    const std::string saved = ReadOutput(autoFile);
    assert(saved.find("Version = 0.0\r\n\r\n") != std::string::npos && saved.find("Time-stamp: <") != std::string::npos);
    assert(saved.find("Stage : 2\r\n\r\nTips\r\n\tRemain\t: 4\r\n\tText\t: \"automatic\"\r\n") != std::string::npos);
    assert(saved.find("Tips\r\nTips\r\n\tText\t: \"negative\"\r\n\tPos\t\t: 12, -5\r\n") != std::string::npos);
    assert(saved.find("\tBase\t: boss_card_12\r\n\tAlign\t: right\r\n\tTime\t: 60\r\n\tAlpha\t: 200\r\n\tColor\t: 12, 34, 56\r\n\tScale\t: 1.5\r\n") != std::string::npos);
    assert(saved.find("user-only") == std::string::npos && saved.find("skip-zero") == std::string::npos);
    assert(Occurrences(saved, "\tText\t: \"cap\"") == 255 && Occurrences(saved, "StageEnd\r\n") == 2);
    assert(saved.find('\0') == std::string::npos);
    // Closed native handle remains stored. Reset only in this test fixture.
    assert(g_SharedFile != INVALID_HANDLE_VALUE); g_SharedFile = INVALID_HANDLE_VALUE;
    assert(DeleteFileA(autoFile) && DeleteFileA(userFile));
    assert(RemoveDirectoryA("hint"));
    free(registry);
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    return 0;
}
