#include "ReferenceEmitterRefresh.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmEvents.hpp"
#include "SecondaryActorAnimation.hpp"
#include "SceneAnimationFactory.hpp"
#include "AngleMath.hpp"

namespace
{
__forceinline ReferenceEmitterRefreshView *Emitters(SessionReferencesLifetimePrefixView *self)
{
    return reinterpret_cast<ReferenceEmitterRefreshView *>(self->emitters);
}
// The native owner inlines this complete lookup/invalidation sequence.
__forceinline AnimationBindingVmView *FindEmitterAnimation(unsigned int id)
{
    if(!id)return 0;
    AnimationBindingListsView *lists=reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch);
    for(AnimationBindingNodeView *node=lists->first;node;node=node->next)
        if(node->vm->id==id)return node->vm;
    for(AnimationBindingNodeView *node=lists->second;node;node=node->next)
        if(node->vm->id==id)return node->vm;
    return 0;
}
__forceinline void ReleaseEmitterAnimation(unsigned int id)
{
    AnimationBindingVmView *vm=FindEmitterAnimation(id);
    if(vm)
    {
        vm->flags|=0x10000000;
        if(!vm->marker018)
            for(AnimationBindingNodeView *node=vm->related;node;node=node->next)
                node->vm->flags|=0x10000000;
    }
}
__forceinline void ConfigureEmitter(SessionReferencesLifetimePrefixView *self,
    ReferenceEmitterRefreshView *emitter,int index,int level,const int *offsets)
{
    const AnimationFloatPair *first=reinterpret_cast<const AnimationFloatPair *>(
        static_cast<const unsigned char *>(self->data)+0x28)+offsets[level-1]+index;
    emitter->offsets[0].x=static_cast<int>(first->x*128.0);
    emitter->offsets[0].y=static_cast<int>(first->y*128.0);
    const AnimationFloatPair *second=reinterpret_cast<const AnimationFloatPair *>(
        static_cast<const unsigned char *>(self->data)+0x78)+offsets[level-1]+index;
    emitter->offsets[1].x=static_cast<int>(second->x*128.0);
    emitter->offsets[1].y=static_cast<int>(second->y*128.0);
    const ReferenceEmitterOwnerTailView &fields=*reinterpret_cast<ReferenceEmitterOwnerTailView *>(self);
    const ReferenceEmitterPair *offset=fields.offsetSet?&emitter->offsets[1]:&emitter->offsets[0];
    emitter->position.x=static_cast<int>(static_cast<unsigned int>(self->quantizedX)+static_cast<unsigned int>(offset->x));
    emitter->position.y=static_cast<int>(static_cast<unsigned int>(self->quantizedY)+static_cast<unsigned int>(offset->y));
    emitter->previous=emitter->position;
}
}

void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *view)
{
    SessionReferencesLifetimePrefixView *self=reinterpret_cast<SessionReferencesLifetimePrefixView *>(view);
    SessionReferenceSettingsView &settings=*reinterpret_cast<SessionReferenceSettingsView *>(&g_SessionSettings);
    const int *offsets=g_ReferenceEmitterOffsetRows[settings.secondarySelection+2*settings.primarySelection];
    int level=settings.power/settings.step;
    if(settings.power>=settings.powerLimit)
    {
        for(int index=0;index<level;++index)
        {
            unsigned int &id=Emitters(self)[index].auxiliaryAnimationId;
            ReleaseEmitterAnimation(id);id=0;
            switch(settings.secondarySelection+2*settings.primarySelection)
            {
            case 0:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),21,12).value;break;
            case 1:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),22,12).value;break;
            case 2:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),13,12).value;break;
            case 3:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),14,12).value;break;
            case 4:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),17,12).value;break;
            case 5:id=CreateActorAnimationVmId(reinterpret_cast<SceneAnimationFileView *>(self->file),18,12).value;break;
            }
        }
    }
    else
    {
        for(int index=0;index<8;++index)
            SignalSecondaryAnimationEvent(AnimationVmId(Emitters(self)[index].auxiliaryAnimationId),1);
    }
    ReferenceEmitterOwnerTailView &fields=*reinterpret_cast<ReferenceEmitterOwnerTailView *>(self);
    if(fields.level==0)fields.angle=NormalizeAngle(0.0f);
    if(fields.level==level)return;
    AnimationVmId created[6]={AnimationVmId(0),AnimationVmId(0),AnimationVmId(0),
        AnimationVmId(0),AnimationVmId(0),AnimationVmId(0)};
    int index=0;
    for(;index<level;++index)
    {
        ReferenceEmitterRefreshView *emitter=&Emitters(self)[index];
        emitter->previous.x=self->quantizedX;emitter->previous.y=self->quantizedY;
        ReleaseEmitterAnimation(emitter->animationId);
        emitter->animationId=0;emitter->index=index;
        const int selection=settings.secondarySelection+2*settings.primarySelection;
        AnimationVmId *selected=0;
        switch(selection)
        {
        case 0:ConfigureEmitter(self,emitter,index,level,offsets);
            created[0]=CreateSceneAnimationVmId(self->file,18,12,0,0);selected=&created[0];break;
        case 1:ConfigureEmitter(self,emitter,index,level,offsets);
            created[1]=CreateSceneAnimationVmId(self->file,19,12,0,0);selected=&created[1];break;
        case 2:ConfigureEmitter(self,emitter,index,level,offsets);
            created[2]=CreateSceneAnimationVmId(self->file,11,12,0,0);selected=&created[2];break;
        case 3:ConfigureEmitter(self,emitter,index,level,offsets);
            created[3]=CreateSceneAnimationVmId(self->file,12,12,0,0);selected=&created[3];break;
        case 4:ConfigureEmitter(self,emitter,index,level,offsets);
            created[4]=CreateSceneAnimationVmId(self->file,15,12,0,0);selected=&created[4];break;
        case 5:ConfigureEmitter(self,emitter,index,level,offsets);
            created[5]=CreateSceneAnimationVmId(self->file,16,12,0,0);selected=&created[5];break;
        }
        if(selected)emitter->animationId=selected->value;
        emitter->active=2;
    }
    for(;index<8;++index)
    {
        ReferenceEmitterRefreshView *emitter=&Emitters(self)[index];
        emitter->active=0;
        SignalSecondaryAnimationEvent(AnimationVmId(emitter->animationId),1);
    }
    fields.level=level;
    Emitters(self)[0].refresh=1;Emitters(self)[1].refresh=1;Emitters(self)[2].refresh=1;Emitters(self)[3].refresh=1;
    Emitters(self)[4].refresh=1;Emitters(self)[5].refresh=1;Emitters(self)[6].refresh=1;Emitters(self)[7].refresh=1;
}
