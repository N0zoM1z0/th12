#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

namespace
{
__forceinline AnimationVmId Identify(SceneVmRegistryView *registry, SceneAnimationVmView *vm)
{
    ++registry->nextId;
    if (!registry->nextId) ++registry->nextId;
    vm->id = registry->nextId;
    return AnimationVmId(registry->nextId);
}
}
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm; node->next = node->previous = NULL;
    if (!registry->first) registry->first = node;
    else registry->firstTail->InsertAfter(node);
    registry->firstTail = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmPrimaryFront(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm; node->next = node->previous = NULL;
    if (!registry->first) registry->firstTail = node;
    else node->InsertAfter(registry->first);
    registry->first = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmSecondaryBack(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm; node->next = node->previous = NULL;
    if (!registry->second) registry->second = node;
    else registry->secondTail->InsertAfter(node);
    registry->secondTail = node;
    return Identify(registry, vm);
}
AnimationVmId __stdcall PublishSceneVmSecondaryFront(SceneAnimationVmView *vm)
{
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmNodeView *node = &vm->updateNode;
    node->vm = vm; node->next = node->previous = NULL;
    if (!registry->second) registry->secondTail = node;
    else node->InsertAfter(registry->second);
    registry->second = node;
    return Identify(registry, vm);
}
