#include "SceneAnimationRelations.hpp"
#include "StageSceneStorage.hpp"
#include "AnimationVmBindings.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
namespace
{
SceneVmRegistryView *registry;
SceneVmPoolView *pool;
SceneAnimationFileView file;
unsigned char scriptData;
unsigned char *scripts[2]={0,&scriptData};
SceneAnimationVmView *watched,*callbackRemove,*executeRemove,*mutateSource;
SceneAnimationVmView *executed[32],*updated[32],*released[32];
int executions,updates,releases,releaseAction,updateAction,bindMode,expectedLayer;
SceneVmNodeView redirectNext,redirectPrevious;
int stageInitResult,stageInitCount,stageDestroyCount;
const char *expectedFilename;
void Clear()
{
    assert(!g_MainRuntime.criticalDepth[9]);g_MainRuntime.flags=0;
    registry->first=registry->firstTail=registry->second=registry->secondTail=0;
    registry->processedVms=registry->executedScripts=registry->nextId=0;
    memset(pool->used,0,sizeof(pool->used));pool->cursor=0;
    for(int i=0;i<32;++i){assert(!pool->vms[i].generatedVertices);pool->vms[i].Reset();registry->layers[i].nextInDrawLayer=0;}
    executions=updates=releases=releaseAction=updateAction=bindMode=0;
    watched=callbackRemove=executeRemove=mutateSource=0;
}
struct VmCallbacks
{
    void Release()
    {
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(this);
        assert(releases<32);released[releases++]=vm;
        if(releaseAction)
        {
            assert(vm==watched && !registry->first && !registry->firstTail);
            assert(pool->used[vm-pool->vms]==1 && vm->generatedVertices);
            vm->updateNode.next=&redirectNext;vm->updateNode.previous=&redirectPrevious;
        }
    }
    int Update()
    {
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(this);
        assert(updates<32);updated[updates++]=vm;
        if(updateAction==1)vm->updateNode.next=0;
        if(updateAction==2){assert(g_MainRuntime.criticalDepth[9]==1);g_MainRuntime.flags&=~0x8000u;}
        return vm==callbackRemove;
    }
};
// Real member entries supply the observed ECX receiver without an extra argument.
SceneVmReleaseCallback ReleaseEntry()
{
    union Entry {void(VmCallbacks::*member)();SceneVmReleaseCallback callback;} entry;
    typedef char EntrySize[(sizeof(entry)==4)?1:-1];
    entry.member=&VmCallbacks::Release;return entry.callback;
}
SceneVmUpdateCallback UpdateEntry()
{
    union Entry {int(VmCallbacks::*member)();SceneVmUpdateCallback callback;} entry;
    typedef char EntrySize[(sizeof(entry)==4)?1:-1];
    entry.member=&VmCallbacks::Update;return entry.callback;
}
SceneAnimationVmView *Seed(int layer,bool secondary)
{
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();vm->Reset();vm->layer=layer;
    vm->releaseCallback=ReleaseEntry();
    if(secondary)PublishSceneVmSecondaryBack(vm);else PublishSceneVmPrimaryBack(vm);
    return vm;
}
SceneAnimationVmView *Find(AnimationVmId id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
}
void RemovalExamples()
{
    Clear();watched=Seed(17,false);SceneAnimationVmView *root=watched;
    SceneAnimationVmView *a=AllocateSceneAnimationVm(),*b=AllocateSceneAnimationVm();a->Reset();b->Reset();
    root->drawNode.InsertAfter(&a->drawNode);a->drawNode.InsertAfter(&b->drawNode);
    a->parent=b->parent=root;root->color=0x12345678;root->event=73;
    root->generatedVertices=malloc(32);assert(root->generatedVertices);unsigned int savedId=root->id;
    memset(&redirectNext,0,sizeof(redirectNext));memset(&redirectPrevious,0,sizeof(redirectPrevious));releaseAction=1;
    assert(RemoveSceneAnimationVm(registry,root)==0 && releases==1);
    assert(redirectNext.previous==&redirectPrevious && redirectPrevious.next==&redirectNext);
    assert(!root->updateNode.next && !root->updateNode.previous && !root->drawNode.next);
    assert(!a->parent && !b->parent && (a->flags.value&0x10000000) && (b->flags.value&0x10000000));
    assert(!a->drawNode.previous && a->drawNode.next==&b->drawNode && b->drawNode.previous==&a->drawNode);
    assert(!pool->used[root-pool->vms] && pool->used[a-pool->vms] && pool->used[b-pool->vms]);
    assert(!root->generatedVertices && root->id==savedId && root->color==0x12345678 && root->event==73 && root->releaseCallback);
    // An attached draw node is unlinked without marking its following nodes.
    Clear();SceneAnimationVmView *parent=Seed(1,false),*child=Seed(2,false),*following=Seed(3,false);
    parent->drawNode.InsertAfter(&child->drawNode);child->drawNode.InsertAfter(&following->drawNode);
    following->parent=child;unsigned int savedFlags=following->flags.value;
    RemoveSceneAnimationVm(registry,child);
    assert(parent->drawNode.next==&following->drawNode && following->drawNode.previous==&parent->drawNode);
    assert(following->parent==child && following->flags.value==savedFlags);
    Clear();SceneAnimationVmView *heap=new SceneAnimationVmView;heap->Reset();heap->releaseCallback=ReleaseEntry();
    heap->generatedVertices=malloc(64);assert(heap->generatedVertices);PublishSceneVmPrimaryBack(heap);
    assert(RemoveSceneAnimationVm(registry,heap)==0 && releases==1 && released[0]==heap && !registry->first && !registry->firstTail);
}
void UpdateExamples()
{
    Clear();SceneAnimationVmView *a=Seed(2,false),*b=Seed(4,false),*c=Seed(3,false),*d=Seed(7,false),*e=Seed(7,false);
    a->updateCallback=UpdateEntry();d->updateCallback=UpdateEntry();callbackRemove=a;executeRemove=c;b->flags.value|=0x10000000;
    registry->processedVms=17;assert(SceneAnimationPrimaryUpdateCallback(registry)==1 && registry->processedVms==22);
    assert(releases==3 && released[0]==a && released[1]==b && released[2]==c);
    assert(updates==2 && updated[0]==a && updated[1]==d && executions==3 && executed[0]==c && executed[1]==d && executed[2]==e);
    assert(registry->first==&d->updateNode && registry->firstTail==&e->updateNode);
    assert(registry->layers[7].nextInDrawLayer==d && d->nextInDrawLayer==e && !e->nextInDrawLayer);
    for(int i=0;i<30;++i)if(i!=7)assert(!registry->layers[i].nextInDrawLayer);
    // Changing the live next link does not replace the saved iteration cursor.
    Clear();a=Seed(0,false);b=Seed(0,false);c=Seed(0,false);a->updateCallback=UpdateEntry();updateAction=1;
    SceneAnimationPrimaryUpdateCallback(registry);assert(executions==3 && executed[0]==a && executed[1]==b && executed[2]==c && !a->updateNode.next);
    Clear();a=Seed(7,true);b=Seed(31,true);c=Seed(30,true);d=Seed(31,true);e=Seed(-2,true);
    a->updateCallback=UpdateEntry();callbackRemove=a;executeRemove=b;c->flags.value|=0x10000000;
    registry->layers[0].nextInDrawLayer=a;registry->processedVms=99;
    assert(SceneAnimationSecondaryUpdateCallback(registry)==1 && registry->processedVms==5 && updates==1);
    assert(executions==4 && executed[0]==a && executed[1]==b && executed[2]==d && executed[3]==e);
    assert(releases==2 && released[0]==b && released[1]==c && a->layer==30 && e->layer==30 && d->layer==31);
    assert(registry->layers[30].nextInDrawLayer==a && a->nextInDrawLayer==e && !e->nextInDrawLayer);
    assert(registry->layers[31].nextInDrawLayer==d && !d->nextInDrawLayer && registry->layers[0].nextInDrawLayer==a);
    Clear();a=Seed(0,false);a->updateCallback=UpdateEntry();updateAction=2;g_MainRuntime.flags=0x8000;
    SceneAnimationPrimaryUpdateCallback(registry);assert(!g_MainRuntime.flags && g_MainRuntime.criticalDepth[9]==1);
    LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);g_MainRuntime.criticalDepth[9]=0;
    Clear();g_MainRuntime.flags=0x8000;registry->processedVms=42;
    SceneAnimationPrimaryUpdateCallback(registry);assert(registry->processedVms==42 && !g_MainRuntime.criticalDepth[9]);
    SceneAnimationSecondaryUpdateCallback(registry);assert(!registry->processedVms && !g_MainRuntime.criticalDepth[9]);
}
void CreationExamples()
{
    Clear();bindMode=1;SceneAnimationVmView parent;parent.Reset();parent.layer=17;expectedLayer=17;
    SceneAnimationVmView *children[8];unsigned int before=file.unknown130;
    for(unsigned int flags=0;flags<8;++flags)
    {
        children[flags]=Find(CreateRelatedSceneAnimationVmId(&file,1,&parent,flags));SceneAnimationVmView *child=children[flags];
        assert(child && child->parent==&parent && child->layer==17 && !child->offset.x && !child->offset.y && !child->offset.z);
        assert(parent.drawNode.next==&child->drawNode && child->drawNode.previous==&parent.drawNode);
        if(flags)assert(child->drawNode.next==&children[flags-1]->drawNode && children[flags-1]->drawNode.previous==&child->drawNode);
        SceneVmNodeView *published=flags&4?(flags&2?registry->second:registry->secondTail):(flags&2?registry->first:registry->firstTail);
        assert(published==&child->updateNode);
    }
    assert(file.unknown130==before+8 && registry->executedScripts==8);
    file.busy=1;SceneAnimationVmView *invalid=Find(CreateRelatedSceneAnimationVmId(&file,1,&parent,0));file.busy=0;
    assert(invalid && invalid->parent==&parent && !invalid->file && !invalid->drawNode.vm && !invalid->layer);
    Clear();bindMode=2;parent.Reset();parent.layer=-3;expectedLayer=-3;
    CameraVector offset={1,2,3},rotation={4,5,6},position={7,8,9};parent.offset=offset;parent.rotation=rotation;parent.position=position;
    mutateSource=&parent;SceneAnimationVmView *inherited=Find(CreateInheritedSceneAnimationVmId(&file,1,&parent));
    assert(inherited && inherited->layer==-3 && memcmp(&inherited->offset,&offset,sizeof(offset))==0);
    assert(inherited->rotation.x==13 && inherited->rotation.y==14 && inherited->rotation.z==15);
    assert(inherited->extraOffset.x==16 && inherited->extraOffset.y==17 && inherited->extraOffset.z==18);
    assert(!inherited->position.x && !inherited->position.y && !inherited->position.z && !inherited->parent && !parent.drawNode.next);
    file.busy=1;invalid=Find(CreateInheritedSceneAnimationVmId(&file,1,&parent));file.busy=0;
    assert(invalid && !invalid->file && !invalid->layer && !invalid->offset.x && invalid->rotation.x==13 && invalid->extraOffset.x==16);
}
void StageExamples()
{
    unsigned char storage[sizeof(StageSceneStorageView)];memset(storage,0xa5,sizeof(storage));
    StageSceneStorageView *stage=new(storage) StageSceneStorageView;
    unsigned char expected[sizeof(storage)]={2};assert(memcmp(stage,expected,sizeof(expected))==0);
    stage->scriptVms[7].generatedVertices=malloc(16);stage->auxiliaryVms[2].generatedVertices=malloc(16);
    stage->~StageSceneStorageView();assert(stageDestroyCount==1);
    expectedFilename="synthetic-stage.std";stageInitResult=0;
    stage=CreateStageSceneStorage(expectedFilename);assert(stage && stageInitCount==1);delete stage;
    assert(stageDestroyCount==2);stageInitResult=1;
    assert(!CreateStageSceneStorage(expectedFilename) && stageInitCount==2 && stageDestroyCount==3);
}
}
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(raw);
    if(bindMode)
    {
        assert(!vm->id && !vm->parent && vm->layer==expectedLayer && vm->file==&file && vm->fileId==0x1234 && !vm->flags2);
        if(mutateSource)
        {
            mutateSource->layer=99;CameraVector a={10,11,12},b={13,14,15},c={16,17,18};
            mutateSource->offset=a;mutateSource->rotation=b;mutateSource->position=c;
        }
        return 1; // Binding ignores this result.
    }
    assert(executions<32);executed[executions++]=vm;return vm==executeRemove;
}
// Stage loading and the full Stage destructor remain explicit service fixtures.
int __stdcall InitializeStageSceneStorage(StageSceneStorageView *stage,const char *filename)
{
    assert(stage && filename==expectedFilename && stage->flags==2 && !stage->scriptVms[0].spriteId);
    ++stageInitCount;return stageInitResult;
}
StageSceneStorageView::~StageSceneStorageView(){++stageDestroyCount;}
int main()
{
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));assert(registry);
    pool=reinterpret_cast<SceneVmPoolView *>(registry);g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    for(int i=0;i<4096;++i)new(&pool->vms[i]) SceneAnimationVmView;
    for(int i=0;i<32;++i)new(&registry->layers[i]) SceneAnimationVmView;
    memset(&file,0,sizeof(file));file.scripts=scripts;file.index=0xabcd1234;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    RemovalExamples();UpdateExamples();CreationExamples();StageExamples();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(registry);return 0;
}
