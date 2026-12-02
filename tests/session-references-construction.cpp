#include "SessionReferencesLifetime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef free
#undef memset
extern "C" void __cdecl free(void *);
extern "C" void *__cdecl memset(void *, int, size_t);

SecondaryActorReferencesView *g_SecondaryActorReferences;
float g_AnimationTimeScale = 1;
namespace
{
SessionReferencesLifetimePrefixView *owner;
unsigned char *storage;
unsigned int seededWord;
unsigned char seed;
int clears, destructions, frees;
void *vmStorage[2];
SecondaryActorReferencesView *oldOwner = reinterpret_cast<SecondaryActorReferencesView *>(0x1234);
SecondaryActorReferencesView *republished = reinterpret_cast<SecondaryActorReferencesView *>(0x5678);

void Redzones()
{
    for (int i = 0; i < 16; ++i)
        assert(storage[i] == seed && storage[16 + 0xc59c + i] == seed);
}
void CheckMembers()
{
    assert(owner->primaryVm.spriteId == -1 && owner->secondaryVm.spriteId == -1);
    assert(owner->contactTime.flags == (seededWord & ~1u));
    assert(owner->secondaryTime.flags == (seededWord & ~1u));
    for (int i = 0; i < 256; ++i) assert(owner->shots[i].time.flags == (seededWord & ~1u));
    for (int i = 0; i < 129; ++i) assert(owner->areas[i].time.flags == (seededWord & ~1u));
    for (int i = 0; i < 8; ++i)
    {
        assert(owner->emitters[i].time.flags == (seededWord & ~1u));
        for (int j = 0; j < 7; ++j)
        {
            // Both actual no-op pair constructors leave their values alone.
            const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&owner->emitters[i].vectors[j]);
            for (int k = 0; k < 8; ++k) assert(bytes[k] == seed);
            bytes = reinterpret_cast<const unsigned char *>(&owner->emitters[i].quantizedVectors[j]);
            for (int k = 0; k < 8; ++k) assert(bytes[k] == seed);
        }
    }
    assert(owner->graceTime.flags == (seededWord & ~1u));
    assert(owner->timeC420.flags == (seededWord & ~1u));
}
void Example(unsigned char fill)
{
    seed = fill; seededWord = static_cast<unsigned int>(fill) * 0x01010101u;
    storage = static_cast<unsigned char *>(malloc(0xc59c + 32)); assert(storage);
    memset(storage, fill, 0xc59c + 32);
    owner = reinterpret_cast<SessionReferencesLifetimePrefixView *>(storage + 16);
    clears = destructions = frees = 0; g_SecondaryActorReferences = oldOwner;
    SessionReferencesLifetimePrefixView *result = new (owner) SessionReferencesLifetimePrefixView;
    assert(result == owner && clears == 3 && !destructions && !frees);
    assert(g_SecondaryActorReferences == reinterpret_cast<SecondaryActorReferencesView *>(owner));
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(owner);
    for (unsigned int i = 0; i < sizeof(*owner); ++i) assert(!bytes[i]);
    Redzones();
    vmStorage[0] = owner->primaryVm.generatedVertices = malloc(16);
    vmStorage[1] = owner->secondaryVm.generatedVertices = malloc(16);
    assert(vmStorage[0] && vmStorage[1]);
    owner->~SessionReferencesLifetimePrefixView();
    assert(destructions == 1 && frees == 2 && g_SecondaryActorReferences == republished);
    assert(!owner->primaryVm.generatedVertices && !owner->secondaryVm.generatedVertices);
    Redzones(); free(storage); storage = 0; owner = 0;
}
}

extern "C" void *__cdecl FixtureMemset(void *destination, int value, size_t bytes)
{
    assert(g_SecondaryActorReferences == oldOwner && value == 0 && clears < 3);
    if (clears == 0) assert(destination == &owner->primaryVm && bytes == sizeof(SceneAnimationVmView));
    else if (clears == 1) assert(destination == &owner->secondaryVm && bytes == sizeof(SceneAnimationVmView));
    else
    {
        assert(destination == owner && bytes == 0xc59c);
        CheckMembers(); Redzones();
    }
    ++clears;
    return memset(destination, value, bytes);
}
// Explicit parent-body boundary; the two actual inline VM destructors still
// run automatically in reverse member order after this body, exactly once.
SessionReferencesLifetimePrefixView::~SessionReferencesLifetimePrefixView()
{
    assert(this == owner && !destructions);
    ++destructions; g_SecondaryActorReferences = 0;
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    assert(destructions == 1 && frees < 2);
    assert(pointer == vmStorage[1 - frees]);
    if (!frees)
    {
        assert(!g_SecondaryActorReferences);
        g_SecondaryActorReferences = republished;
    }
    else assert(g_SecondaryActorReferences == republished);
    ++frees; free(pointer);
}
int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    Example(0xa5); Example(0x5a);
    puts("session references construction source examples passed");
    return 0;
}
