#include "SecondaryEffectFactory.hpp"
#include "SessionLowerCleanup.hpp"
#include "StageSceneMeshConstruction.hpp"

AnimationVmId __stdcall CreateSecondaryRetainedEffect(int type,const void *input)
{
    SessionFileOwner43d4PrefixView *owner=static_cast<SessionFileOwner43d4PrefixView *>(g_SessionOwner43d4);
    SecondaryEffectDescriptor *descriptor=&g_SecondaryEffectDescriptors[type];
    short script=descriptor->script;
    AnimationVmId result(0);
    if(script>=0)
    {
        result=CreateSceneAnimationVmId(owner->file,script,23,NULL,0);
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
            FindAnimationVmById(g_RenderBatch,result));
        if(!vm) result.value=0;
        if(descriptor->initialize) descriptor->initialize(vm,input);
        vm->updateCallback=reinterpret_cast<SceneVmUpdateCallback>(descriptor->update);
        vm->unknown48c=reinterpret_cast<unsigned int>(descriptor->draw);
        vm->releaseCallback=reinterpret_cast<SceneVmReleaseCallback>(descriptor->release);
        vm->callback=reinterpret_cast<AnimationVmEventCallback>(descriptor->event);
    }
    else if(script==-1)
    {
        SecondaryEffectNodeView *node=new SecondaryEffectNodeView();
        SecondaryEffectNodeView *head=reinterpret_cast<SecondaryEffectNodeView *>(
            reinterpret_cast<unsigned char *>(owner)+0x18);
        AppendSecondaryEffectNode(head,node);
        node->mesh=new StageScriptMesh(16,16);
        node->update=reinterpret_cast<void *>(descriptor->update);
        node->draw=reinterpret_cast<void *>(descriptor->draw);
    }
    return result;
}
