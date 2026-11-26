#include "SceneRendererConstruction.hpp"

SceneRendererView::~SceneRendererView()
{
    SceneVmRegistryView *registry=reinterpret_cast<SceneVmRegistryView *>(this);
    for(SceneVmNodeView *node=first;node;)
    {
        SceneVmNodeView *next=node->next;
        RemoveSceneAnimationVm(registry,node->vm);
        node=next;
    }
    for(SceneVmNodeView *node=second;node;)
    {
        SceneVmNodeView *next=node->next;
        RemoveSceneAnimationVm(registry,node->vm);
        node=next;
    }
}
