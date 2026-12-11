#include "HintDisplayLifecycle.hpp"
#include "HintDataSaving.hpp"
#include "ChainRegistration.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationVm.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
struct HintChainElement : ChainElement
{
    HintChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0;
        link.element = this; link.next = 0; link.previous = 0;
    }
};
struct HintRuntimeModeView
{
    unsigned char unknown000[0x1ea];
    unsigned char mode;
};
__forceinline unsigned char HintMode()
{
    return reinterpret_cast<HintRuntimeModeView *>(&g_MainRuntime)->mode;
}
__forceinline void RemoveHintChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager, element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline AnimationBindingVmView *FindHintBinding(RenderBatchView *renderer, unsigned int id)
{
    if (!id) return 0;
    AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(renderer);
    for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
}

int __stdcall InitializeHintDisplayOwner(HintDisplayOwnerView *owner)
{
    ChainElement *element = new HintChainElement;
    unsigned int flags = (element->flags & ~2u) | 1u;
    element->SetCallback(HintDisplayUpdateCallback);
    element->context = owner;
    element->flags = flags;
    AddToUpdateChain(element, 26);
    owner->updateChain = element;
    element = new HintChainElement;
    element->SetCallback(HintDisplayDrawCallback);
    flags = (element->flags & ~2u) | 1u;
    element->context = owner;
    element->flags = flags;
    AddToDrawChain(element, 53);
    owner->drawChain = element;
    owner->elapsed = 0;
    if (HintMode())
    {
        LoadHintText(reinterpret_cast<HintOwnerView *>(owner), "hint/hint_auto.txt", 0);
        LoadHintText(reinterpret_cast<HintOwnerView *>(owner), "hint/hint_user.txt", 1);
    }
    return 0;
}

void __stdcall DestroyHintDisplayOwner(HintDisplayOwnerView *owner)
{
    RemoveHintChain(owner->updateChain);
    RemoveHintChain(owner->drawChain);
    RenderBatchView *renderer = g_RenderBatch;
    for (int i = 0; i < 10; ++i)
    {
        AnimationBindingVmView *vm = FindHintBinding(renderer, owner->ids[i]);
        if (vm)
        {
            vm->flags |= 0x10000000;
            if (!vm->marker018)
                for (AnimationBindingNodeView *node = vm->related; node; node = node->next)
                    node->vm->flags |= 0x10000000;
        }
        owner->ids[i] = 0;
    }
    if (HintMode() == 2)
        SaveHintText(reinterpret_cast<HintOwnerView *>(owner));
    ClearHintLists(reinterpret_cast<HintOwnerView *>(owner));
    g_HintDisplayOwner = 0;
}

HintDisplayOwnerView *__cdecl CreateHintDisplayOwner()
{
    HintDisplayOwnerView *owner = new HintDisplayOwnerView;
    if (InitializeHintDisplayOwner(owner))
    {
        if (owner)
        {
            DestroyHintDisplayOwner(owner);
            operator delete(owner);
        }
        return 0;
    }
    return owner;
}

HintDisplayOwnerView *__stdcall DestroyAndFreeHintDisplayOwner(HintDisplayOwnerView *owner)
{
    DestroyHintDisplayOwner(owner);
    operator delete(owner);
    return owner;
}

void __stdcall DeleteHintDisplayOwner(HintDisplayOwnerView *owner)
{
    if (owner)
    {
        DestroyHintDisplayOwner(owner);
        operator delete(owner);
    }
}
