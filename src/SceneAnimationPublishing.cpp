#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

namespace
{
// Front insertion examines the live successor even after clearing the node.
__forceinline void InsertAfterLive(SceneVmNodeView *node, SceneVmNodeView *following)
{
    SceneVmNodeView *volatile &next = node->next;
    SceneVmNodeView *successor = next;
    if (successor)
    {
        following->next = successor;
        node->next->previous = following;
    }
    node->next = following;
    following->previous = node;
}
inline void AdvanceRegistryId(unsigned int &counter)
{
    ++counter;
}
inline bool RegistryIdIsInvalid(const unsigned int &counter)
{
    return counter == 0;
}
__forceinline AnimationVmId Identify(SceneVmRegistryView *registry, SceneAnimationVmView *vm)
{
    AdvanceRegistryId(registry->nextId);
    if (RegistryIdIsInvalid(registry->nextId)) AdvanceRegistryId(registry->nextId);
    vm->id = registry->nextId;
    return AnimationVmId(registry->nextId);
}
}
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm;
    node->next = NULL;
    node->previous = NULL;
    if (!registry->first) registry->first = node;
    else registry->firstTail->InsertAfter(node);
    registry->firstTail = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmPrimaryFront(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm;
    node->next = NULL;
    node->previous = NULL;
    if (!registry->first) registry->firstTail = node;
    else InsertAfterLive(node, registry->first);
    registry->first = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmSecondaryBack(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm;
    node->next = NULL;
    node->previous = NULL;
    if (!registry->second) registry->second = node;
    else registry->secondTail->InsertAfter(node);
    registry->secondTail = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmSecondaryFront(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm;
    node->next = NULL;
    node->previous = NULL;
    if (!registry->second) registry->secondTail = node;
    else InsertAfterLive(node, registry->second);
    registry->second = node;
    return Identify(registry, vm);
}
