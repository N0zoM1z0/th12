#include "ActorPopupCreation.hpp"
#include "ActorPopupInitialization.hpp"
#include "SessionLowerCleanup.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

void *g_SessionOwner4524;
float g_AnimationTimeScale = 1;
namespace
{
unsigned char *storage;
void *allocation;
int allocations, initializations, destructions, deletions;
bool failInitialization, trackAllocations;

void CheckRedzones()
{
    for (int i = 0; i < 16; ++i)
        assert(storage[i] == 0xa5 && storage[16 + 0x80c + i] == 0xa5);
}
void Example(bool fail)
{
    storage = 0; allocation = 0;
    allocations = initializations = destructions = deletions = 0;
    failInitialization = fail;
    g_SessionOwner4524 = reinterpret_cast<void *>(0x1234);
    trackAllocations = true;
    ActorPopupDrawingOwner *owner = CreateActorInstructionPopups();
    trackAllocations = false;
    assert(allocations == 1 && initializations == 1);
    if (fail)
        assert(!owner && !g_SessionOwner4524 && destructions == 1 && deletions == 1);
    else
    {
        assert(owner == allocation && g_SessionOwner4524 == owner);
        assert(!destructions && !deletions);
        // The caller owns the successful allocation. The popup array has no
        // destruction work; this fixture closes the existing lifetime prefix.
        reinterpret_cast<SessionVmOwner4524PrefixView *>(owner)->~SessionVmOwner4524PrefixView();
        ::operator delete(owner);
        assert(!g_SessionOwner4524 && destructions == 1 && deletions == 1);
    }
    CheckRedzones(); free(storage); storage = 0; allocation = 0;
}
}

// Explicit initializer boundary, not part of the native comparison graph.
// The production initializer remains its exact source returning zero.
int InitializeActorInstructionPopups(ActorPopupDrawingOwner *owner)
{
    assert(owner == allocation && g_SessionOwner4524 == owner);
    ++initializations;
    assert(*reinterpret_cast<unsigned int *>(owner) == 2);
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(owner);
    for (unsigned int i = 4; i < 0x80c; ++i) assert(!bytes[i]);
    // The enclosing clear must overwrite even the real VM constructor's -1
    // sprite ID, and all thirteen timers, before singleton publication.
    assert(owner->vm.spriteId == 0 && owner->popups[12].time.flags == 0);
    CheckRedzones();
    if (failInitialization)
    {
        owner->vm.generatedVertices = malloc(32);
        assert(owner->vm.generatedVertices);
        return -7;
    }
    return 0;
}

// Parent cleanup boundary. The real VM member destructor from its maintained
// header still runs automatically and clears/frees generatedVertices once.
SessionVmOwner4524PrefixView::~SessionVmOwner4524PrefixView()
{
    assert(this == allocation && g_SessionOwner4524 == this);
    assert(!updateChain && !drawChain);
    ++destructions; g_SessionOwner4524 = 0;
}

void *__cdecl operator new(size_t bytes)
{
    if (!trackAllocations)
    {
        void *result = malloc(bytes); assert(result); return result;
    }
    assert(bytes == 0x80c && !allocations);
    storage = static_cast<unsigned char *>(malloc(bytes + 32));
    assert(storage); memset(storage, 0xa5, bytes + 32);
    allocation = storage + 16; ++allocations;
    return allocation;
}
void __cdecl operator delete(void *pointer)
{
    if (!pointer || pointer != allocation) { free(pointer); return; }
    assert(!g_SessionOwner4524 && destructions == 1 && !deletions);
    SessionVmOwner4524PrefixView *owner = static_cast<SessionVmOwner4524PrefixView *>(pointer);
    assert(!owner->vm.generatedVertices);
    ++deletions; CheckRedzones();
    // Retain the raw allocation until its redzones have been inspected.
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    Example(false); Example(true);
    puts("Actor popup creation source examples passed");
    return 0;
}
