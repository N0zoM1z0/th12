#include "ActorPopupInitialization.hpp"
#include "ActorPopupDrawingCallback.hpp"
#include "ActorPopupUpdate.hpp"
#include "AsciiSceneLifetime.hpp"
#include "AnimationSpriteBinding.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
AsciiSceneView *g_AsciiScene;
float g_AnimationTimeScale = 1;
namespace
{
ChainManagerView manager;
void *allocations[2];
int allocationCount;
bool trackAllocations;
struct ChainFields
{
    unsigned char unknown000[8];
    ChainElement *update, *draw;
};
void CheckChain(ChainElement *element, ChainCallback callback, int priority,
    ActorPopupDrawingOwner *owner, ChainElement *head)
{
    assert(element->callback == callback && element->context == owner);
    assert(element->priority == priority && element->flags == ((0xa6a6a6a6u & ~3u) | 1u));
    assert(!element->unknown0c && !element->auxiliaryCallback);
    assert(element->link.element == element && !element->link.next);
    assert(element->link.previous == &head->link && head->link.next == &element->link);
}
void Example(bool busy)
{
    unsigned char *storage = static_cast<unsigned char *>(malloc(sizeof(ActorPopupDrawingOwner) + 32));
    unsigned char *scene = static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)));
    assert(storage && scene); memset(storage, 0xa5, sizeof(ActorPopupDrawingOwner) + 32);
    memset(scene, 0xa5, sizeof(AsciiSceneView));
    ActorPopupDrawingOwner *owner = reinterpret_cast<ActorPopupDrawingOwner *>(storage + 16);
    g_AsciiScene = reinterpret_cast<AsciiSceneView *>(scene);
    AnimationDocumentView file, oldFile;
    AnimationChunkHeaderView chunk;
    AnimationSpriteView sprites[197];
    memset(&file, 0, sizeof(file)); memset(sprites, 0, sizeof(sprites));
    file.data = &chunk; file.busy = busy; file.sprites = sprites;
    AnimationSpriteView &sprite = sprites[196];
    sprite.u0 = 0.125f; sprite.u1 = 0.5f; sprite.v0 = 0.25f; sprite.v1 = 0.75f;
    sprite.width = 32; sprite.height = 16;
    sprite.textureWidth = 64; sprite.textureHeight = 32;
    sprite.scaleX = 2; sprite.scaleY = 3;
    g_AsciiScene->transitionFile = &file;
    owner->file = &oldFile; owner->nextPopup = -77;
    owner->vm.layer = 9;
    owner->vm.offset.x = 2; owner->vm.offset.y = 3; owner->vm.offset.z = 4;
    ActorInstructionPopup saved[13]; memcpy(saved, owner->popups, sizeof(saved));
    memset(&manager, 0, sizeof(manager));
    manager.updateHead.link.element = &manager.updateHead;
    manager.drawHead.link.element = &manager.drawHead;
    g_ChainManager = &manager;
    allocationCount = 0; trackAllocations = true;
    int result = InitializeActorInstructionPopups(owner);
    trackAllocations = false;
    assert(result == 0 && allocationCount == 2);
    ChainFields &chains = *reinterpret_cast<ChainFields *>(owner);
    assert(chains.update == allocations[0] && chains.draw == allocations[1]);
    CheckChain(chains.update, ActorPopupUpdateCallback, 15, owner, &manager.updateHead);
    CheckChain(chains.draw, ActorPopupDrawingCallback, 43, owner, &manager.drawHead);
    assert(owner->file == &file && owner->vm.file == &file && owner->nextPopup == -77);
    assert(!memcmp(saved, owner->popups, sizeof(saved)));
    assert(owner->vm.layer == 9 && owner->vm.offset.x == 2 && owner->vm.offset.y == 3 && owner->vm.offset.z == 4);
    assert(owner->vm.color == 0xffffffffu && owner->vm.flags.words.low == 7);
    assert(owner->vm.scaleX == 1 && owner->vm.scaleY == 1);
    if (busy)
    {
        // The real binding fails, but initialization keeps both chains and
        // returns zero rather than inventing cleanup or a fallback sprite.
        assert(!owner->vm.sprite && !owner->vm.width && !owner->vm.height);
    }
    else
    {
        assert(owner->vm.sprite == &sprite && owner->vm.spriteId == 196);
        assert(owner->vm.width == 32 && owner->vm.height == 16);
        AnimationSpriteBindingVmView *vm = reinterpret_cast<AnimationSpriteBindingVmView *>(&owner->vm);
        assert(vm->corners[0].u == 0.125f && vm->corners[2].u == 0.125f);
        assert(vm->corners[1].u == 0.5f && vm->corners[3].u == 0.5f);
        assert(vm->corners[0].v == 0.25f && vm->corners[1].v == 0.25f);
        assert(vm->corners[2].v == 0.75f && vm->corners[3].v == 0.75f);
        assert(vm->transform._11 == 0.125f && vm->transform._22 == 0.0625f);
        assert(vm->textureTransform._11 == 1 && vm->textureTransform._22 == 1.5f);
        assert(!memcmp(&vm->savedTransform, &vm->transform, sizeof(D3DMATRIX)));
    }
    for (int i = 0; i < 8; ++i) assert(reinterpret_cast<unsigned char *>(owner)[i] == 0xa5);
    for (int i = 0; i < 16; ++i)
        assert(storage[i] == 0xa5 && storage[16 + sizeof(*owner) + i] == 0xa5);
    free(allocations[0]); free(allocations[1]);
    memset(&manager, 0, sizeof(manager));
    free(scene); free(storage); g_AsciiScene = 0;
}
}

// Seed only the two raw chain allocations, making unknown-flag preservation
// observable. This is a bounded allocation fixture, not a native allocator.
void *__cdecl operator new(size_t bytes)
{
    void *result = malloc(bytes); assert(result);
    if (trackAllocations)
    {
        assert(bytes == sizeof(ChainElement) && allocationCount < 2);
        memset(result, 0xa6, bytes); allocations[allocationCount++] = result;
    }
    return result;
}
void __cdecl operator delete(void *pointer) { free(pointer); }

// Callback boundaries are explicit fixtures and must not execute during
// initialization. Real callback/update/draw sources have separate drivers.
int __fastcall ActorPopupUpdateCallback(void *) { assert(false); return 0; }
int __fastcall ActorPopupDrawingCallback(void *) { assert(false); return 0; }

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    Example(false); Example(true);
    puts("Actor popup initialization source examples passed");
    return 0;
}
