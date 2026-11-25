#include "SecondaryMasterScheduling.hpp"
#include <assert.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
float g_AnimationTimeScale = 1.0f;
SecondaryActorDeleteView::~SecondaryActorDeleteView() {}

static int updates, deletions, outcome;
static SecondaryMasterActorNodeView *activeNode;
static SecondaryActorDeleteView *replacement;
static bool clearNode;

// Explicit actor-update service fixture; the original 4773-byte actor tick is
// not supplied by this test. Mutation checks the scheduler's live-node reload.
int __stdcall UpdateSecondaryActorState(SecondaryActorStateView *state)
{
    ++updates;
    assert(state == &static_cast<SecondaryMasterTickActorView *>(activeNode->actor)->state);
    if (replacement)
        activeNode->actor = replacement;
    if (clearNode)
        activeNode->actor = 0;
    return outcome;
}

struct ActorFixture : SecondaryMasterTickActorView
{
    explicit ActorFixture(SecondaryMasterActorNodeView *n) : node(n)
    { state.flags = 0; }
    virtual ~ActorFixture()
    {
        ++deletions;
        // Deletion can invalidate the current node's linkage.
        node->actor = 0;
        node->next = 0;
    }
    virtual void UnknownSlotZero() { assert(false); }
    virtual int ReadGlobalInt(int) { assert(false); return 0; }
    virtual int *GlobalIntPointer(int) { assert(false); return 0; }
    virtual float ReadGlobalFloat(int) { assert(false); return 0; }
    virtual float *GlobalFloatPointer(int) { assert(false); return 0; }
    SecondaryMasterActorNodeView *node;
};

static void Reset(SecondaryMasterView &master)
{
    memset(&master, 0, sizeof(master));
    master.time.scale = &g_AnimationTimeScale;
    updates = deletions = outcome = 0;
    replacement = 0;
    clearNode = false;
}

int main()
{
    SecondaryMasterView master;
    Reset(master);
    assert(SecondaryMasterUpdateCallback(&master) == 1);
    assert(master.time.current == 1 && master.time.previous == 0);
    assert(SecondaryMasterDrawCallback(0) == 1);

    SecondaryMasterActorNodeView first = { 0, 0 }, second = { 0, 0 };
    Reset(master);
    ActorFixture *skipped = new ActorFixture(&first);
    ActorFixture *failed = new ActorFixture(&second);
    skipped->state.flags = 0x01000000;
    first.actor = skipped; first.next = &second;
    second.actor = failed; second.next = 0;
    master.first = &first;
    activeNode = &second;
    outcome = 1;
    assert(UpdateSecondaryMasterActors(&master) == 1);
    assert(updates == 1 && deletions == 2 && master.time.current == 1);

    Reset(master);
    ActorFixture original(&first), changed(&first);
    original.state.flags = changed.state.flags = 0x00020025;
    first.actor = &original; first.next = 0;
    master.first = &first;
    activeNode = &first;
    replacement = &changed;
    assert(UpdateSecondaryMasterActors(&master) == 1);
    assert(updates == 1 && deletions == 0);
    assert(original.state.flags == 0x00020025 && changed.state.flags == 0x25);

    Reset(master);
    ActorFixture unlinked(&first);
    first.actor = &unlinked; first.next = 0;
    master.first = &first;
    activeNode = &first;
    clearNode = true;
    outcome = 1;
    assert(UpdateSecondaryMasterActors(&master) == 1);
    assert(updates == 1 && deletions == 0 && first.actor == 0);

    g_SecondaryMaster = &master;
    master.first = &first;
    assert(ReadSecondaryHost068() == &first);
    StoreSecondaryHostSlot01C(&unlinked, 0);
    assert(master.slot01c == &unlinked);
    StoreSecondaryHostSlot040(reinterpret_cast<AnimationFileView *>(&changed), 0);
    assert(master.actorFile == reinterpret_cast<AnimationFileView *>(&changed));
    return 0;
}
