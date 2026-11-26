#include "SceneAnimationRelations.hpp"

int __stdcall RemoveSceneAnimationVm(SceneVmRegistryView *renderer, SceneAnimationVmView *vm)
{
    SceneVmNodeView *node = &vm->updateNode;
    if (node == renderer->firstTail) renderer->firstTail = vm->updateNode.previous;
    if (node == renderer->first) renderer->first = vm->updateNode.next;
    if (node == renderer->secondTail) renderer->secondTail = vm->updateNode.previous;
    if (node == renderer->second) renderer->second = vm->updateNode.next;
    if (vm->releaseCallback) vm->releaseCallback(vm);
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    node->next = NULL; node->previous = NULL;
    if (!vm->drawNode.previous)
    {
        for (SceneVmNodeView *child = vm->drawNode.next; child; child = child->next)
        {
            child->vm->parent = NULL;
            child->vm->flags.value |= 0x10000000u;
        }
    }
    node = &vm->drawNode;
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    node->next = NULL; node->previous = NULL;
    SceneVmPoolView *pool = reinterpret_cast<SceneVmPoolView *>(renderer);
    if (vm >= pool->vms && vm < pool->vms + 4096)
    {
        pool->used[vm - pool->vms] = 0;
        if (vm->generatedVertices) free(vm->generatedVertices);
        vm->generatedVertices = NULL;
    }
    else delete vm;
    return 0;
}
