#include "SecondaryActorLifetime.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryActorRecordReplacement.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryActorEnding.hpp"
#include "SecondaryMasterScheduling.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>

SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
LaserAnimationDescriptorView g_LaserAnimationDescriptors[2];
float g_AnimationTimeScale = 1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SessionSettingsPrefixView g_SessionSettings;

static SecondaryMasterView *factoryMaster, *replacementMaster;
static const SecondaryActorCreationParameters *factoryParameters;
static SecondaryMasterActorNodeView *firstBeforeUpdate;
static int factoryUpdates;
static SecondaryActorConstructionState *replacementSource;
static const SecondaryActorCreationParameters *replacementParameters;
static SecondaryInstruction *replacementInstruction;
static int replacements;

// A test-only update callback sees the actual prepared actor before publication.
int __stdcall UpdateSecondaryActorState(SecondaryActorStateView *view)
{
    SecondaryActorConstructionState &state = *reinterpret_cast<SecondaryActorConstructionState *>(view);
    assert(!replacementSource || replacements < 2);
    const SecondaryActorCreationParameters &p = replacementSource
        ? replacementParameters[replacements] : *factoryParameters;
    assert(g_SecondaryMaster == factoryMaster);
    if (replacementSource)
    {
        assert(state.owner->current->instruction == replacementInstruction);
        assert(factoryMaster->count == replacements);
    }
    else
    {
        assert(factoryMaster->first == firstBeforeUpdate && factoryMaster->last == firstBeforeUpdate);
        assert(factoryMaster->count == (firstBeforeUpdate ? 1 : 0));
    }
    assert(state.owner->main.difficulty == 4 && state.node.actor == state.owner);
    assert(memcmp(&state.local.position, &p.position, sizeof(CameraVector)) == 0);
    assert(state.unknown1604 == p.value1604 && state.effect.id == p.primaryDrop);
    assert(state.counter.value == p.counterValue && state.counter.unknown004 == p.counterValue);
    assert(memcmp(state.unknown23c, p.values, sizeof(p.values)) == 0);
    assert(state.timer1690.current == 2 && state.timer1690.fraction == 2.0f && state.timer1690.previous == 1);
    assert(state.timer1690.flags == 1 && state.timer1690.scale == &g_AnimationTimeScale);
    const unsigned int expected = ((p.flag18 & 1) << 18) | ((p.flag25 & 1) << 25) |
        (p.counterValue >= 1000 ? 0x20000000u : 0);
    assert(state.flags == expected);
    if (!replacementSource && firstBeforeUpdate)
    {
        const int animation[] = {0, 1, 55};
        memcpy(state.unknown220, animation, sizeof(animation));
    }
    if (replacementSource)
    {
        ++replacements;
        replacementSource->unknown23c[0] = 0x5a;
        g_SecondaryActorFiles = 0;
    }
    ++factoryUpdates;
    g_SecondaryMaster = replacementSource ? factoryMaster : replacementMaster;
    return -1; // The creator must still publish this actor.
}

// Explicit game-global service fixtures; construction must not call them.
int SecondaryActorConstructionView::ExecuteInstruction() { abort(); return 0; }
int SecondaryActorConstructionView::ReadGlobalInt(int) { abort(); return 0; }
int *SecondaryActorConstructionView::GlobalIntPointer(int) { abort(); return 0; }
float SecondaryActorConstructionView::ReadGlobalFloat(int) { abort(); return 0; }
float *SecondaryActorConstructionView::GlobalFloatPointer(int) { abort(); return 0; }

static void StateExample()
{
    union Storage { double alignment; unsigned char bytes[0x1774]; } storage;
    unsigned char expected[0x1774];
    memset(storage.bytes, 0xa5, sizeof(storage.bytes));
    memset(expected, 0xa5, sizeof(expected));
    const int flagOffsets[] = { 0x27c, 0x2cc, 0x318, 0x354, 0x390, 0x3cc,
        0x408, 0x444, 0x480, 0x16a0, 0x16b4 };
    for (int i = 0; i < 11; ++i) expected[flagOffsets[i]] = 0xa4;
    for (int i = 0; i < 8; ++i)
    {
        memset(expected + 0x48c + i * 0x214, 0, 0x214);
        memset(expected + 0x48c + i * 0x214 + 0x208, 0xff, 4);
    }
    new (storage.bytes) SecondaryActorConstructionState;
    assert(memcmp(storage.bytes, expected, sizeof(expected)) == 0);
}

static void ActorExample(const char *name, SecondaryInstruction *instruction)
{
    union Storage { double alignment; unsigned char bytes[0x27b8]; } storage;
    memset(storage.bytes, 0xa5, sizeof(storage.bytes));
    SecondaryActorConstructionView *actor = new (storage.bytes) SecondaryActorConstructionView(name);
    assert(actor->unknown103c == 0 && actor->unknown27b4 == 0xa5a5a5a5);
    assert(actor->program == g_SecondaryMaster->program);
    assert(actor->current == &actor->main && actor->main.instruction == instruction);
    assert(actor->main.owner == actor && actor->main.id == -1 && actor->main.unknown1018 == 0);
    assert(actor->main.time == 0 && actor->main.flags == 0xa5a5a5a4);
    assert(actor->main.difficulty == 0xa5 && actor->main.stack.data[0] == 0xa5);
    assert(actor->main.stack.top == 0 && actor->main.stack.frame == 0);
    assert(actor->threads.vm == &actor->main && actor->threads.next == 0 && actor->threads.previous == 0);
    SecondaryActorConstructionState &s = actor->state;
    assert(s.owner == actor && s.node.actor == actor && s.node.next == 0 && s.node.previous == 0);
    assert(s.enabled == 1 && s.unknown168c == -1 && s.index == -1);
    assert(s.extentX == 24 && s.extentY == 24 && s.extentZ == 24 && s.unknown0dc == 24);
    assert(s.effect.width == 32 && s.effect.height == 32 && s.effect.id == 0);
    assert(s.frame.previous == -1 && s.frame.current == 0 && s.frame.fraction == 0);
    assert(s.frame.flags == 1 && s.frame.scale == &g_AnimationTimeScale);
    assert(s.timer1690.previous == -1 && s.timer1690.flags == 1);
    assert(s.timer16a4.previous == -1 && s.timer16a4.flags == 1);
    assert(s.localTween.time.flags == 0 && s.offsetTween.time.scale == 0);
    for (int i = 0; i < 6; ++i) assert(s.pairTweens[i].time.flags == 0);
    for (int i = 0; i < 8; ++i)
    {
        assert(s.records[i].sentinel == 0); // The later full clear erased -1.
        assert(s.slots[i].lifeThreshold == -1 && s.slots[i].frameLimit == -1);
        assert(s.slots[i].lifeScript == 0 && s.slots[i].frameScript == 0);
    }
    for (int i = 0; i < 16; ++i)
        assert(s.animationIds[i] == 0 && s.values1e0[i] == 0xffffffff);
    assert(s.counter.value == 0 && s.counter.flags == 0 && s.flags == 0);
    g_SecondaryMaster->first = reinterpret_cast<SecondaryMasterActorNodeView *>(&s.node);
    g_SecondaryMaster->last = g_SecondaryMaster->first;
    g_SecondaryMaster->count = 1;
    actor->~SecondaryActorConstructionView();
    assert(g_SecondaryMaster->count == 0 && g_SecondaryMaster->first == 0 && g_SecondaryMaster->last == 0);
    for (int i = 0; i < 16; ++i)
    {
        unsigned int word;
        memcpy(&word, storage.bytes + 0x1120 + i * 4, 4); assert(word == 0);
        memcpy(&word, storage.bytes + 0x1220 + i * 4, 4); assert(word == 0xffffffff);
    }
}

static void FactoryExample(SecondaryMasterView &master)
{
    SecondaryMasterView replacement;
    SecondaryActorCreationParameters parameters;
    memset(&parameters, 0, sizeof(parameters));
    parameters.position.x = 17.0f;
    parameters.position.y = -12.5f;
    parameters.position.z = 4.0f;
    parameters.value1604 = 0x6162;
    parameters.primaryDrop = -9;
    parameters.counterValue = 1000;
    parameters.flag18 = 3;
    parameters.flag25 = 0xffffffffu;
    for (int i = 0; i < 12; ++i) parameters.values[i] = 0x32100000u + i;
    const unsigned int difficulty = 2;
    memcpy(g_SessionSettings.unknown000 + 0x68, &difficulty, sizeof(difficulty));
    factoryMaster = &master;
    replacementMaster = &replacement;
    factoryParameters = &parameters;
    firstBeforeUpdate = 0;
    g_SecondaryMaster = &master;
    master.unknown074 = 0xffffffffu;
    SecondaryActorConstructionView *first = CreateSecondaryActor("Entry", &parameters);
    assert(g_SecondaryMaster == &replacement && replacement.count == 0);
    assert(master.count == 1 && master.first == master.last);
    assert(master.first == reinterpret_cast<SecondaryMasterActorNodeView *>(&first->state.node));
    assert(first->unknown27b4 == 0xffffffffu && master.unknown078 == 0xffffffffu && master.unknown074 == 1);
    const SecondaryActorEndingSettings *ending = reinterpret_cast<const SecondaryActorEndingSettings *>(first->state.unknown1678);
    assert(ending->sound == 4 && ending->script == 84 && ending->fileIndex == 0);

    firstBeforeUpdate = master.first;
    parameters.counterValue = 999;
    parameters.flag18 = 2;
    parameters.flag25 = 0;
    g_SecondaryMaster = &master;
    SecondaryActorConstructionView *second = CreateSecondaryActor("Entry", &parameters);
    assert(g_SecondaryMaster == &replacement && replacement.first == 0 && replacement.count == 0);
    assert(master.count == 2 && master.first == firstBeforeUpdate);
    assert(master.last == reinterpret_cast<SecondaryMasterActorNodeView *>(&second->state.node));
    assert(first->state.node.next == &second->state.node && second->state.node.previous == &first->state.node);
    assert(second->unknown27b4 == 1 && master.unknown078 == 1 && master.unknown074 == 2);
    ending = reinterpret_cast<const SecondaryActorEndingSettings *>(second->state.unknown1678);
    assert(ending->sound == 4 && ending->script == 81 && ending->fileIndex == 0 && factoryUpdates == 2);
    g_SecondaryMaster = &master;
    delete second;
    delete first;
    assert(master.count == 0 && !master.first && !master.last);
}

static void RecordReplacements(SecondaryMasterView &master, SecondaryInstruction *instruction)
{
    SessionActorFilesStorageView *files = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*files)));
    assert(files);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(files);
    g_LaserAnimationDescriptors[0].script = 71;
    g_LaserAnimationDescriptors[1].script = 70;
    const CameraVector first = {3.0f, -4.0f, 7.0f}, last = {100.0f, 17.0f, -22.0f};
    const int indices[] = {0, 3, 4, 5, 1999, 2000};
    for (int i = 0; i < 6; ++i)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(&files->records[indices[i]]);
        fields.flags = i == 1 ? 0 : 3;
        fields.state = i == 2 ? 2 : 1;
        fields.descriptor = i == 3 ? 1 : 0;
        fields.position = i == 4 ? last : first;
    }
    SecondaryActorConstructionState source;
    SecondaryActorCreationParameters requests[2];
    memset(requests, 0, sizeof(requests));
    for (int i = 0; i < 2; ++i)
    {
        requests[i].position = i ? last : first;
        requests[i].counterValue = requests[i].value1604 = 10;
        requests[i].primaryDrop = -2;
        for (int word = 0; word < 12; ++word) requests[i].values[word] = 0x12340000u + word;
    }
    memcpy(source.unknown23c, requests[0].values, sizeof(requests[0].values));
    replacementSource = &source;
    replacementParameters = requests;
    replacementInstruction = instruction;
    replacements = 0;
    g_SecondaryMaster = factoryMaster = &master;
    assert(SpawnSecondaryRecordReplacements(&source) == 0);
    assert(replacements == 2 && master.count == 2 && !g_SecondaryActorFiles);
    assert(source.unknown23c[0] == 0x5a);
    delete reinterpret_cast<SecondaryActorConstructionView *>(master.last->actor);
    delete reinterpret_cast<SecondaryActorConstructionView *>(master.first->actor);
    assert(!master.count);
    replacementSource = 0;
    free(files);
}

int main()
{
    StateExample();
    SecondaryProgramView program;
    unsigned char body[64] = { 0 };
    program.subroutines = static_cast<SecondarySubroutine *>(malloc(2 * sizeof(SecondarySubroutine)));
    assert(program.subroutines != 0);
    program.subroutineCount = 2;
    program.subroutines[0].name = "Entry";
    program.subroutines[0].body = body;
    program.subroutines[1].name = g_SecondaryRecordReplacementScript;
    program.subroutines[1].body = body + 32;
    SecondaryMasterView master;
    master.program = &program;
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists != 0);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    ActorExample("Entry", reinterpret_cast<SecondaryInstruction *>(body + 16));
    ActorExample("Missing", 0);
    FactoryExample(master);
    RecordReplacements(master, reinterpret_cast<SecondaryInstruction *>(body + 48));
    assert(master.program == &program);
    free(lists);
    return 0;
}
