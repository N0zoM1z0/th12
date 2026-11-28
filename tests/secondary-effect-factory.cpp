#include "SecondaryEffectFactory.hpp"
#include "SecondaryPulseEffect.hpp"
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

// Prepared writable descriptor inputs, not a reconstruction of the original
// seven-row initial table. Rows 1/2 use the actual original type 1/2 callbacks.
SecondaryEffectDescriptor g_SecondaryEffectDescriptors[3];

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

void Reset()
{
    assert(!registry->first && !registry->second);
    memset(registry,0,sizeof(*registry));memset(ownerBytes,0xa5,sizeof(ownerBytes));
    owner->file=reinterpret_cast<AnimationFileView *>(&file);g_SessionOwner43d4=owner;
    Head()->next=0;Head()->previous=0;
    file.index=7;file.unknown130=0;file.busy=0;file.scripts=scripts;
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
}
int main()
{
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
        assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(registry);return 0;
}
