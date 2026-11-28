#include "SecondaryEffectDescriptors.hpp"
#include "SecondaryMotionEffect.hpp"
#include "SecondaryGreenTrailEffect.hpp"
#include "SecondaryPulseEffect.hpp"
#include "SecondaryRibbonEffect.hpp"
#include "SecondaryRibbonEmitter.hpp"
#include "SecondaryRibbonCallbacks.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneAnimationRelations.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "SessionLowerCleanup.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "VmBindings.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
void *g_SessionOwner43d4;
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];
SecondaryActorReferencesView *g_SecondaryActorReferences;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

// Preserve the compiled original initial supplier for canonical consumers.
// Other cases deliberately prepare alternate descriptor configurations.

namespace
{
unsigned char ownerBytes[0x18+sizeof(SecondaryEffectNodeView)+16];
SessionFileOwner43d4PrefixView *owner=reinterpret_cast<SessionFileOwner43d4PrefixView *>(ownerBytes);
SecondaryEffectNodeView *Head()
{ return reinterpret_cast<SecondaryEffectNodeView *>(ownerBytes+0x18); }
SceneVmRegistryView *registry;
SceneAnimationFileView file;
AnimationVmInstruction halt={2,8,0,0};
unsigned char *scripts[256];
SecondaryDamageAreasView areas;
SecondaryEffectDescriptor descriptorDefaults[SecondaryEffectDescriptorCount];

void Reset(bool canonical=false)
{
    assert(!registry->first && !registry->second);
    memset(registry,0,sizeof(*registry));memset(ownerBytes,0xa5,sizeof(ownerBytes));
    owner->file=reinterpret_cast<AnimationFileView *>(&file);g_SessionOwner43d4=owner;
    Head()->next=0;Head()->previous=0;
    file.index=7;file.unknown130=0;file.busy=0;file.scripts=scripts;
    if(canonical)memcpy(g_SecondaryEffectDescriptors,descriptorDefaults,sizeof(descriptorDefaults));
    else
    {
        memset(g_SecondaryEffectDescriptors,0,sizeof(g_SecondaryEffectDescriptors));
        SecondaryEffectDescriptor &d=g_SecondaryEffectDescriptors[1];
        d.script=0;d.initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryTrailEffect);
        d.update=UpdateSecondaryTrailEffect;
        d.draw=DrawSecondaryTrailEffect;d.release=ReleaseSecondaryTrailEffect;d.event=HandleSecondaryTrailEvent;
        SecondaryEffectDescriptor &pulse=g_SecondaryEffectDescriptors[2];
        pulse.script=0;
        pulse.initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryPulseEffect);
        pulse.update=UpdateSecondaryPulseEffect;pulse.draw=DrawSecondaryPulseEffect;
        pulse.release=ReleaseSecondaryPulseEffect;pulse.event=HandleSecondaryPulseEvent;
        SecondaryEffectDescriptor &ribbon=g_SecondaryEffectDescriptors[3];
        ribbon.script=210;
        ribbon.initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryRibbonEffect);
        ribbon.update=UpdateSecondaryRibbonEffect;ribbon.draw=DrawSecondaryRibbonEffect;
        ribbon.release=ReleaseSecondaryRibbonEffect;ribbon.event=HandleSecondaryRibbonEvent;
        SecondaryEffectDescriptor &emitter=g_SecondaryEffectDescriptors[4];
        emitter.script=0;
        emitter.initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryRibbonEmitter);
        emitter.update=UpdateSecondaryRibbonEmitter;emitter.draw=DrawSecondaryRibbonEmitter;
        emitter.release=ReleaseSecondaryRibbonEmitter;emitter.event=HandleSecondaryRibbonEmitterEvent;
    }
    memset(&areas,0,sizeof(areas));g_SecondaryActorReferences=NULL;
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    memset(g_SoundEffectEnqueueDescriptors,0,sizeof(g_SoundEffectEnqueueDescriptors));
    g_SoundEffectEnqueueDescriptors[28].enqueueValue=-317;
    for(int sound=0;sound<12;++sound)g_SoundManagerQueue.effects.ids[sound]=-1;
    g_TextRandomState.seed=0x8000;g_TextRandomState.calls=0;
    g_AnimationTimeScale=1;
    StageMeshRuntime().enabled=0;StageMeshRuntime().animationFile=&file;
}
void RemoveAll()
{
    while(registry->first)RemoveSceneAnimationVm(registry,registry->first->vm);
    assert(!registry->firstTail && !registry->second && !registry->secondTail);
}
void Trail()
{
    Reset();CameraVector position={13.25f,-8.5f,-0.0f},before=position;
    unsigned char originalOwner[sizeof(ownerBytes)];memcpy(originalOwner,ownerBytes,sizeof(ownerBytes));
    SecondaryEffectDescriptor descriptor=g_SecondaryEffectDescriptors[1];
    AnimationVmId result=CreateSecondaryRetainedEffect(1,&position);
    assert(result.value==1 && file.unknown130==1 && registry->nextId==1);
    SceneAnimationVmView *vm=registry->first->vm;
    assert(vm==registry->firstTail->vm && vm->id==1 && vm->scriptId==0 && vm->layer==13);
    assert(!memcmp(&vm->offset,&position,sizeof(position)) && vm->generatedVertices);
    assert(vm->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryTrailEffect));
    assert(vm->unknown48c==reinterpret_cast<unsigned int>(DrawSecondaryTrailEffect));
    assert(vm->releaseCallback==reinterpret_cast<SceneVmReleaseCallback>(ReleaseSecondaryTrailEffect));
    assert(vm->callback==reinterpret_cast<AnimationVmEventCallback>(HandleSecondaryTrailEvent));
    assert(g_TextRandomState.calls==2 && g_TextRandomState.seed==0xbfcf);
    SecondaryTrailEffectView *effect=static_cast<SecondaryTrailEffectView *>(vm->generatedVertices);
    assert(effect->points[0].x==position.x && effect->points[0].y==position.y);
    assert(effect->time.previous==0 && effect->time.current==1 && effect->time.fraction==1);
    int ticks=0;while(vm->updateCallback(vm)==0)assert(++ticks<=15);
    assert(ticks==15 && effect->time.current==16 && g_TextRandomState.calls==62);
    vm->callback(reinterpret_cast<AnimationEventVmView *>(vm),-7);
    assert(effect->time.current==16 && g_TextRandomState.calls==62);
    assert(!memcmp(&position,&before,sizeof(position)));
    assert(!memcmp(ownerBytes,originalOwner,sizeof(ownerBytes)));
    assert(!memcmp(&g_SecondaryEffectDescriptors[1],&descriptor,sizeof(descriptor)));
    RemoveAll(); // Invokes the actual release callback and actual VM data cleanup.
}
void NoInitializer()
{
    Reset();g_SecondaryEffectDescriptors[0].script=77;
    AnimationVmId result=CreateSecondaryRetainedEffect(0,0);
    SceneAnimationVmView *vm=registry->first->vm;
    assert(result.value==1 && vm->layer==23 && vm->scriptId==77);
    assert(vm->offset.x==0 && vm->offset.y==0 && vm->offset.z==0 && !vm->generatedVertices);
    assert(!vm->updateCallback && !vm->unknown48c && !vm->releaseCallback && !vm->callback);
    RemoveAll();
    Reset();g_SecondaryEffectDescriptors[0].script=-2;g_SessionOwner43d4=0;
    assert(CreateSecondaryRetainedEffect(0,0).value==0 && !registry->first && !file.unknown130);
    g_SessionOwner43d4=owner;
}
void Mesh(bool enabled)
{
    Reset();StageMeshRuntime().enabled=enabled;
    SecondaryEffectDescriptor &d=g_SecondaryEffectDescriptors[0];d.script=-1;
    d.initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryTrailEffect);
    // This branch must not call the actual initializer.
    AnimationVmId result=CreateSecondaryRetainedEffect(0,0);
    assert(result.value==0 && !g_TextRandomState.calls);
    SecondaryEffectNodeView *node=Head()->next;
    assert(node && !node->unknown000 && !node->next && node->previous==Head());
    assert(!node->unknown00c && !node->unknown010 && !node->update && !node->draw && node->mesh);
    StageScriptMesh *mesh=node->mesh;
    if(enabled)
    {
        assert(mesh->rows==16 && mesh->columns==16 && mesh->ids && mesh->rowVms && mesh->vertices && mesh->positions);
        assert(file.unknown130==15 && registry->nextId==15);
        for(int row=0;row<15;++row)
        {
            SceneAnimationVmView *vm=mesh->rowVms[row];
            assert(mesh->ids[row]==static_cast<unsigned int>(row+1) && vm->id==mesh->ids[row]);
            assert(vm->layer==28 && vm->scriptId==81 && StageMeshVm(vm).pointCount==16);
            assert(StageMeshVm(vm).mesh==mesh && StageMeshVm(vm).callback==StageMeshVmCallback);
        }
    }
    else
    {
        assert(!mesh->rows && !mesh->columns && !mesh->ids && !mesh->rowVms && !mesh->vertices && !mesh->positions);
        assert(!registry->first && !file.unknown130);
        d.update=UpdateSecondaryTrailEffect;d.draw=DrawSecondaryTrailEffect;
        assert(CreateSecondaryRetainedEffect(0,0).value==0);
        SecondaryEffectNodeView *second=node->next;
        assert(second && second->previous==node && !second->next);
        assert(second->update==reinterpret_cast<void *>(UpdateSecondaryTrailEffect));
        assert(second->draw==reinterpret_cast<void *>(DrawSecondaryTrailEffect));
        delete second->mesh;delete second;node->next=0;
    }
    reinterpret_cast<VmBindingBlockView *>(mesh)->~VmBindingBlockView();
    delete mesh;delete node;Head()->next=0;RemoveAll();
}
void Pulse(float scale,int expectedTicks,int expectedEmissions)
{
    Reset();g_AnimationTimeScale=scale;CameraVector input={5,30,7},before=input;
    AnimationVmId result=CreateSecondaryRetainedEffect(2,&input);
    SceneAnimationVmView *vm=registry->first->vm;
    assert(result.value==1 && vm->layer==13 && file.unknown130==1);
    assert(vm->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryPulseEffect));
    assert(vm->unknown48c==reinterpret_cast<unsigned int>(DrawSecondaryPulseEffect));
    assert(vm->releaseCallback==reinterpret_cast<SceneVmReleaseCallback>(ReleaseSecondaryPulseEffect));
    assert(vm->callback==reinterpret_cast<AnimationVmEventCallback>(HandleSecondaryPulseEvent));
    SecondaryPulseEffectView *effect=static_cast<SecondaryPulseEffectView *>(vm->generatedVertices);
    assert(effect->position.x==229 && effect->position.y==46 && effect->position.z==7);
    assert(effect->radius==128 && effect->time.current==0 && effect->time.previous==-1);
    int ticks=0;
    while(vm->updateCallback(vm)==0)assert(++ticks<=expectedTicks);
    assert(ticks==expectedTicks && effect->time.current==50);
    assert(registry->nextId==static_cast<unsigned int>(1+2*expectedEmissions));
    assert(file.unknown130==registry->nextId && g_TextRandomState.calls==4u*expectedEmissions);
    assert(effect->radius==128.0-1.5*expectedTicks);
    assert(effect->center.value==0x40ff0000 && effect->edge.bytes.alpha==static_cast<unsigned char>(3*expectedTicks));
    int children=0;
    for(SceneVmNodeView *node=vm->updateNode.next;node;node=node->next)
    {
        SceneAnimationVmView *child=node->vm;
        assert(child->layer==13 && child->scriptId==0 && child->generatedVertices);
        assert(!memcmp(&child->offset,&effect->position,sizeof(child->offset)));
        SecondaryTrailEffectView *trail=static_cast<SecondaryTrailEffectView *>(child->generatedVertices);
        assert(trail->time.current==1 && trail->time.previous==0 && trail->colors[0].value==0xffff40ffu);
        assert(child->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryTrailEffect));
        ++children;
    }
    assert(children==2*expectedEmissions && !memcmp(&input,&before,sizeof(input)));
    effect->time.scale=0;SecondaryPulseEffectView snapshot=*effect;
    unsigned int calls=g_TextRandomState.calls,requests=file.unknown130;
    assert(vm->updateCallback(vm)==1 && !memcmp(effect,&snapshot,sizeof(snapshot)));
    vm->callback(reinterpret_cast<AnimationEventVmView *>(vm),-7);
    assert(!memcmp(effect,&snapshot,sizeof(snapshot)) && g_TextRandomState.calls==calls && file.unknown130==requests);
    RemoveAll();
}
void FrozenPulse()
{
    Reset();g_AnimationTimeScale=0;CameraVector position={0,0,0};
    CreateSecondaryRetainedEffect(2,&position);
    SceneAnimationVmView *vm=registry->first->vm;
    SecondaryPulseEffectView *effect=static_cast<SecondaryPulseEffectView *>(vm->generatedVertices);
    for(int tick=0;tick<86;++tick)assert(vm->updateCallback(vm)==0);
    assert(effect->time.current==0 && effect->time.previous==0 && effect->time.fraction==0);
    assert(effect->radius==-1 && effect->edge.value==0x02ff00ff);
    assert(registry->nextId==3 && file.unknown130==3 && g_TextRandomState.calls==4);
    effect->time.current=50;effect->time.scale=0;SecondaryPulseEffectView snapshot=*effect;
    assert(vm->updateCallback(vm)==1 && !memcmp(effect,&snapshot,sizeof(snapshot)));
    assert(file.unknown130==3 && g_TextRandomState.calls==4);RemoveAll();
}
SceneAnimationVmView *ById(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id)));
}
void CheckRibbon(unsigned int id,float x,const CameraVector &reference)
{
    SceneAnimationVmView *vm=ById(id);assert(vm && vm->id==id);
    assert(vm->layer==23 && vm->scriptId==210 && vm->generatedVertices);
    assert(vm->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryRibbonEffect));
    assert(vm->unknown48c==reinterpret_cast<unsigned int>(DrawSecondaryRibbonEffect));
    assert(vm->releaseCallback==reinterpret_cast<SceneVmReleaseCallback>(ReleaseSecondaryRibbonEffect));
    assert(vm->callback==reinterpret_cast<AnimationVmEventCallback>(HandleSecondaryRibbonEvent));
    SecondaryRibbonEffectView *ribbon=static_cast<SecondaryRibbonEffectView *>(vm->generatedVertices);
    assert(ribbon->motion.position.x==x && ribbon->motion.position.y==464 && ribbon->motion.position.z==0);
    assert(ribbon->motion.angle==-1.57079637f && ribbon->motion.speed==32);
    assert(!memcmp(&ribbon->reference,&reference,sizeof(reference)));
    assert(ribbon->time.current==0 && ribbon->time.previous==-1);
    assert(!memcmp(&vm->offset,&ribbon->motion.position,sizeof(vm->offset)));
    assert(*reinterpret_cast<int *>(vm->unknown3fc)==12);
    SecondaryRibbonEffectView before=*ribbon;
    assert(reinterpret_cast<SecondaryEffectVmCallback>(vm->unknown48c)(vm)==0);
    vm->callback(reinterpret_cast<AnimationEventVmView *>(vm),-7);
    assert(!memcmp(ribbon,&before,sizeof(before)));
}
int UpdateRibbons(SceneAnimationVmView *emitter)
{
    int removed=0;
    for(SceneVmNodeView *node=emitter->updateNode.next;node;)
    {
        SceneVmNodeView *next=node->next;SceneAnimationVmView *vm=node->vm;
        assert(vm->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryRibbonEffect));
        if(vm->updateCallback(vm))
        {
            assert(!static_cast<SecondaryRibbonEffectView *>(vm->generatedVertices)->area);
            RemoveSceneAnimationVm(registry,vm);
            SceneVmPoolView *pool=reinterpret_cast<SceneVmPoolView *>(registry);
            assert(vm>=pool->vms && vm<pool->vms+4096);
            assert(!pool->used[vm-pool->vms] && !vm->generatedVertices);++removed;
        }
        node=next;
    }
    return removed;
}
void Emitter(float scale,int calls,int expectedEvents,bool withAreas)
{
    Reset(true);g_AnimationTimeScale=scale;
    g_SecondaryActorReferences=withAreas?&areas.references:NULL;
    CameraVector input={96,30,7};
    AnimationVmId result=CreateSecondaryRetainedEffect(4,&input);
    SceneAnimationVmView *vm=ById(result.value);assert(result.value==1 && vm && vm->layer==23);
    assert(vm->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryRibbonEmitter));
    assert(vm->unknown48c==reinterpret_cast<unsigned int>(DrawSecondaryRibbonEmitter));
    assert(vm->releaseCallback==reinterpret_cast<SceneVmReleaseCallback>(ReleaseSecondaryRibbonEmitter));
    assert(vm->callback==reinterpret_cast<AnimationVmEventCallback>(HandleSecondaryRibbonEmitterEvent));
    SecondaryRibbonEmitterView *effect=static_cast<SecondaryRibbonEmitterView *>(vm->generatedVertices);
    assert(!(vm->flags.value&2));
    const int beforeOffset[8]={0,18,36,18,0,-18,-36,-18};
    const int afterSpeed[8]={18,-18,-18,-18,-18,18,18,18};
    int events=0,removed=0;
    for(int tick=0;tick<calls;++tick)
    {
        int frame=effect->time.current,previous=effect->time.previous;
        bool emission=frame!=previous && frame%4==0;
        unsigned int oldId=registry->nextId;
        assert(vm->updateCallback(vm)==0);
        assert(!memcmp(&effect->position,&vm->offset,sizeof(vm->offset)));
        if(emission)
        {
            int offset=beforeOffset[events%8];
            CheckRibbon(oldId+1,input.x-offset,input);
            CheckRibbon(oldId+2,input.x+offset,input);
            assert(effect->offsets[0]==beforeOffset[(events+1)%8]);
            assert(effect->offsets[1]==-effect->offsets[0]);
            assert(effect->speeds[0]==afterSpeed[events%8] && effect->speeds[1]==-effect->speeds[0]);
            ++events;
        }
        assert(registry->nextId==oldId+(emission?2:0));
        assert(file.unknown130==registry->nextId && !g_TextRandomState.calls);
        assert(g_SoundManagerQueue.effects.ids[0]==28);
        assert(g_SoundManagerQueue.effects.counts[0]==events);
        for(int sound=1;sound<12;++sound)assert(g_SoundManagerQueue.effects.ids[sound]==-1);
        removed+=UpdateRibbons(vm);
    }
    assert(events==expectedEvents && registry->nextId==1u+2*events);
    for(int sound=0;sound<events;++sound)assert(g_SoundManagerQueue.effects.pans[0][sound]==500);
    const SoundEffectRuntimeView *sounds=reinterpret_cast<const SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
    assert(sounds[28].unknown004==static_cast<unsigned int>(-317));
    if(scale!=0)
    {
        assert(effect->time.current==300 && effect->time.fraction==300);
        effect->time.scale=NULL;SecondaryRibbonEmitterView before=*effect;
        vm->offset.x=-100;vm->offset.y=-200;vm->offset.z=-300;
        assert(vm->updateCallback(vm)==1 && !memcmp(effect,&before,sizeof(before)));
        assert(file.unknown130==1u+2*events && g_SoundManagerQueue.effects.counts[0]==events);
    }
    else assert(effect->time.current==0 && effect->time.previous==0);
    for(int tail=0;vm->updateNode.next;++tail)
    {
        assert(tail<26);removed+=UpdateRibbons(vm);
    }
    assert(removed==2*events && registry->first==registry->firstTail);
    for(int area=0;area<128;++area)assert(!(areas.records[area].flags&1));
    SecondaryRibbonEmitterView before=*effect;
    assert(reinterpret_cast<SecondaryEffectVmCallback>(vm->unknown48c)(vm)==0);
    vm->callback(reinterpret_cast<AnimationEventVmView *>(vm),0x12345678);
    assert(!memcmp(effect,&before,sizeof(before)));
    RemoveAll();
    assert(!reinterpret_cast<SceneVmPoolView *>(registry)->used[0]);
}
void EmitterBounce(bool crossCheck)
{
    Reset(true);CameraVector input={96,30,7};
    CreateSecondaryRetainedEffect(4,&input);SceneAnimationVmView *vm=registry->first->vm;
    SecondaryRibbonEmitterView *effect=static_cast<SecondaryRibbonEmitterView *>(vm->generatedVertices);
    effect->offsets[0]=crossCheck?0.0f:100.0f;effect->speeds[0]=7;
    effect->offsets[1]=crossCheck?24.0f:0.0f;effect->speeds[1]=0;
    assert(vm->updateCallback(vm)==0);
    assert(effect->offsets[0]==(crossCheck?7.0f:107.0f));
    assert(effect->speeds[0]==(crossCheck?-7.0f:7.0f));
    CheckRibbon(2,crossCheck?120.0f:96.0f,input);
    CheckRibbon(3,crossCheck?96.0f:196.0f,input);
    RemoveAll();
}
void EmitterFrame(int frame,int previous,bool emission)
{
    Reset(true);CameraVector input={0,0,0};
    CreateSecondaryRetainedEffect(4,&input);SceneAnimationVmView *vm=registry->first->vm;
    SecondaryRibbonEmitterView *effect=static_cast<SecondaryRibbonEmitterView *>(vm->generatedVertices);
    effect->time.current=frame;effect->time.previous=previous;effect->time.fraction=static_cast<float>(frame);
    vm->offset.x=48;vm->offset.y=-9;vm->offset.z=5;
    assert(vm->updateCallback(vm)==0);
    assert(!memcmp(&effect->position,&vm->offset,sizeof(vm->offset)));
    assert(registry->nextId==(emission?3u:1u));
    assert(g_SoundManagerQueue.effects.counts[0]==(emission?1:0));
    assert(effect->time.current==frame+1 && effect->time.previous==frame);
    if(emission){CheckRibbon(2,48,vm->offset);CheckRibbon(3,48,vm->offset);}
    else assert(effect->offsets[0]==0 && effect->offsets[1]==0);
    RemoveAll();
}
void CanonicalDefaults()
{
    Reset(true);
    SecondaryMotionView input;memset(&input,0,sizeof(input));
    input.position.x=3.5f;input.position.y=-2;input.position.z=7;
    input.velocity.x=11;input.velocity.y=12;input.velocity.z=13;
    input.speed=4;input.angle=0.25f;input.radius=9;input.radialVelocity=-0.5f;
    input.tilt=-1;input.ellipseRatio=2;input.flags=0x12345678;
    AnimationVmId motion=CreateSecondaryRetainedEffect(0,&input);
    SceneAnimationVmView *vm=ById(motion.value);
    assert(motion.value==1 && vm && vm->scriptId==77 && vm->layer==23);
    assert(vm->generatedVertices && !memcmp(vm->generatedVertices,&input,sizeof(input)));
    assert(!memcmp(&vm->offset,&input.position,sizeof(vm->offset)));
    assert(!vm->updateCallback && !vm->unknown48c && !vm->releaseCallback && !vm->callback);
    CameraVector position={5,9,7};
    AnimationVmId green=CreateSecondaryRetainedEffect(5,&position);
    SceneAnimationVmView *trail=ById(green.value);
    assert(green.value==2 && trail && trail->scriptId==0 && trail->layer==13);
    SecondaryTrailEffectView *data=static_cast<SecondaryTrailEffectView *>(trail->generatedVertices);
    assert(data->colors[0].value==0xff40ffff && data->colors[8].value==0xff40ff00);
    assert(data->colors[15].value==0x8f40ff00 && g_TextRandomState.calls==2);
    assert(trail->updateCallback==reinterpret_cast<SceneVmUpdateCallback>(UpdateSecondaryTrailEffect));
    assert(trail->unknown48c==reinterpret_cast<unsigned int>(DrawSecondaryTrailEffect));
    assert(trail->releaseCallback==reinterpret_cast<SceneVmReleaseCallback>(ReleaseSecondaryTrailEffect));
    assert(trail->callback==reinterpret_cast<AnimationVmEventCallback>(HandleSecondaryTrailEvent));
    int ticks=0;while(trail->updateCallback(trail)==0)assert(++ticks<=15);
    assert(ticks==15 && g_TextRandomState.calls==62 && file.unknown130==2);
    // Type6 has a real initializer address, but the native -1 mesh branch must
    // leave it unused. A null input therefore remains unaccessed here.
    assert(g_SecondaryEffectDescriptors[6].initialize==g_SecondaryEffectDescriptors[0].initialize);
    assert(CreateSecondaryRetainedEffect(6,NULL).value==0);
    SecondaryEffectNodeView *node=Head()->next;
    assert(node && node->mesh && !node->update && !node->draw && !node->next);
    assert(node->mesh->rows==0 && node->mesh->columns==0 && !node->mesh->ids);
    assert(file.unknown130==2 && registry->nextId==2 && g_TextRandomState.calls==62);
    reinterpret_cast<VmBindingBlockView *>(node->mesh)->~VmBindingBlockView();
    delete node->mesh;delete node;Head()->next=NULL;
    assert(!memcmp(g_SecondaryEffectDescriptors,descriptorDefaults,sizeof(descriptorDefaults)));
    RemoveAll();
}
}
int main()
{
    memcpy(descriptorDefaults,g_SecondaryEffectDescriptors,sizeof(descriptorDefaults));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));assert(registry);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    for(int i=0;i<256;++i)scripts[i]=reinterpret_cast<unsigned char *>(&halt);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;
        Trail();NoInitializer();Mesh(false);Mesh(true);
        Pulse(1.0f,50,50);Pulse(0.5f,100,50);Pulse(2.0f,25,25);FrozenPulse();
        CanonicalDefaults();
        Emitter(1,300,75,true);Emitter(0.5f,600,75,true);Emitter(2,150,75,true);
        Emitter(3,100,25,true);Emitter(0,86,1,true);Emitter(1,300,75,false);
        EmitterBounce(false);EmitterBounce(true);
        EmitterFrame(-4,-5,true);EmitterFrame(-3,-4,false);EmitterFrame(0,0,false);
        assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(registry);return 0;
}
