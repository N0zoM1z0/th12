#include "SceneAnimationRelations.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include "AnimationVmBindings.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime = {0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};
CameraVector g_AnimationExternalVector = {1.0f, 2.0f, 3.0f};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];

// Only unexercised SDK math entrypoints are fixtures. Unexpected drawing fails
// immediately; the interpreter and every owned provider use maintained source.
static __declspec(noreturn) void UnexpectedSdkMath() { abort(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *, const CameraVector *,
    const D3DVIEWPORT9 *, const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *, const CameraVector *, const D3DMATRIX *) { UnexpectedSdkMath(); }

namespace
{
SceneVmRegistryView *registry;
SceneVmPoolView *pool;
SceneAnimationFileView file;
AnimationVmInstruction waiting = {0, sizeof(AnimationVmInstruction), 32767, 0};
AnimationVmInstruction terminated = {2, sizeof(AnimationVmInstruction), 0, 0};
unsigned char *scripts[3];
SceneAnimationVmView *watched,*callbackRemove,*executeRemove;
SceneAnimationVmView *executed[32],*updated[32],*released[32];
int executions,updates,releases,releaseAction,updateAction;
SceneVmNodeView redirectNext,redirectPrevious;
void Clear()
{
    assert(!g_MainRuntime.criticalDepth[9]);g_MainRuntime.flags=0;
    registry->first=registry->firstTail=registry->second=registry->secondTail=0;
    registry->processedVms=registry->executedScripts=registry->nextId=0;
    memset(pool->used,0,sizeof(pool->used));pool->cursor=0;
    for(int i=0;i<32;++i){assert(!pool->vms[i].generatedVertices);pool->vms[i].Reset();registry->layers[i].nextInDrawLayer=0;}
    executions=updates=releases=releaseAction=updateAction=0;
    watched=callbackRemove=executeRemove=0;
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
    int Execute()
    {
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(this);
        assert(executions<32);executed[executions++]=vm;
        return vm==executeRemove;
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
AnimationVmExecutionHook ExecuteEntry()
{
    union Entry {int(VmCallbacks::*member)();AnimationVmExecutionHook callback;} entry;
    typedef char EntrySize[(sizeof(entry)==4)?1:-1];
    entry.member=&VmCallbacks::Execute;return entry.callback;
}
SceneAnimationVmView *Seed(int layer,bool secondary)
{
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();vm->Reset();vm->layer=layer;
    vm->releaseCallback=ReleaseEntry();
    AnimationVmExecutionView *full=reinterpret_cast<AnimationVmExecutionView *>(vm);
    full->scriptStart=reinterpret_cast<unsigned char *>(&waiting);
    full->instruction=&waiting;
    SetStageTimer(&full->time,0);
    full->executionHook=ExecuteEntry();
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
    // An actual terminal instruction returns before the execution observer.
    Clear();a=Seed(6,false);b=Seed(31,true);
    reinterpret_cast<AnimationVmExecutionView *>(a)->instruction=&terminated;
    reinterpret_cast<AnimationVmExecutionView *>(b)->instruction=&terminated;
    assert(SceneAnimationPrimaryUpdateCallback(registry)==1 && releases==1 && released[0]==a);
    assert(SceneAnimationSecondaryUpdateCallback(registry)==1 && releases==2 && released[1]==b);
    assert(!executions && !registry->first && !registry->second);
    assert(!a->instruction && !b->instruction && !pool->used[a-pool->vms] && !pool->used[b-pool->vms]);
}
struct Command
{
    AnimationVmInstruction header;
    AnimationVmOperand args[3];
};
Command creation[2], transformed[4];
void SetCommand(Command &command,int opcode,int time=0,unsigned short references=0)
{
    memset(&command,0,sizeof(command));command.header.opcode=static_cast<short>(opcode);
    command.header.byteSize=sizeof(command);command.header.time=static_cast<short>(time);
    command.header.references=references;
}
void CreationExamples()
{
    Clear();SceneAnimationVmView parent;parent.Reset();parent.layer=17;
    SceneAnimationVmView *children[8];unsigned int before=file.unknown130;
    for(unsigned int flags=0;flags<8;++flags)
    {
        children[flags]=Find(CreateRelatedSceneAnimationVmId(&file,1,&parent,flags));SceneAnimationVmView *child=children[flags];
        AnimationVmExecutionView *full=reinterpret_cast<AnimationVmExecutionView *>(child);
        assert(child && child->parent==&parent && child->layer==17 && !child->offset.x && !child->offset.y && !child->offset.z);
        assert(full->integers[0]==77 && full->time.current==1 && full->instruction==&creation[1].header);
        assert(child->file==&file && child->fileId==0x1234 && child->scriptId==1 && !child->flags2);
        assert(parent.drawNode.next==&child->drawNode && child->drawNode.previous==&parent.drawNode);
        if(flags)assert(child->drawNode.next==&children[flags-1]->drawNode && children[flags-1]->drawNode.previous==&child->drawNode);
        SceneVmNodeView *published=flags&4?(flags&2?registry->second:registry->secondTail):(flags&2?registry->first:registry->firstTail);
        assert(published==&child->updateNode);
    }
    assert(file.unknown130==before+8 && registry->executedScripts==8);
    file.busy=1;SceneAnimationVmView *invalid=Find(CreateRelatedSceneAnimationVmId(&file,1,&parent,0));file.busy=0;
    assert(invalid && invalid->parent==&parent && !invalid->file && !invalid->drawNode.vm && !invalid->layer);

    Clear();parent.Reset();parent.layer=-3;
    CameraVector offset={1,2,3},rotation={4,5,6},position={10,11,12};
    parent.offset=offset;parent.rotation=rotation;parent.position=position;
    SceneAnimationVmView *inherited=Find(CreateInheritedSceneAnimationVmId(&file,2,&parent));
    assert(inherited && inherited->layer==-3 && memcmp(&inherited->offset,&offset,sizeof(offset))==0);
    // Script sets child rotation to 90/91/92. The real factory overwrites it
    // after actual binding/execution with the source's 4/5/6 rotation.
    assert(memcmp(&inherited->rotation,&rotation,sizeof(rotation))==0);
    assert(memcmp(&inherited->extraOffset,&position,sizeof(position))==0);
    assert(inherited->position.x==7 && inherited->position.y==8 && inherited->position.z==9);
    assert(reinterpret_cast<AnimationVmExecutionView *>(inherited)->integers[0]==77);
    assert(!inherited->parent && !parent.drawNode.next && registry->executedScripts==1);

    Clear();CameraVector supplied={1,2,3};
    SceneAnimationVmView *outer=Find(CreateSceneAnimationVmId(&file,1,23,0,0));
    assert(outer && outer->layer==23 && !outer->offset.x && registry->executedScripts==1);
    assert(reinterpret_cast<AnimationVmExecutionView *>(outer)->integers[0]==77);
    SceneAnimationVmView *shifted=Find(CreateSceneAnimationVmId(&file,1,23,&supplied,1));
    assert(shifted->offset.x==225 && shifted->offset.y==18 && shifted->offset.z==3);
    SceneAnimationVmView *atPosition=Find(CreateSceneAnimationVmId(&file,1,23,&supplied,8));
    assert(memcmp(&atPosition->position,&supplied,sizeof(supplied))==0);
    assert(memcmp(&atPosition->offset,&supplied,sizeof(supplied))==0);
    assert(registry->executedScripts==3);
}
}
int main()
{
    SetCommand(creation[0],6,0,1);creation[0].args[0].integer=10000;creation[0].args[1].integer=77;
    SetCommand(creation[1],0,32767);
    SetCommand(transformed[0],49);transformed[0].args[0].real=90;transformed[0].args[1].real=91;transformed[0].args[2].real=92;
    SetCommand(transformed[1],48);transformed[1].args[0].real=7;transformed[1].args[1].real=8;transformed[1].args[2].real=9;
    transformed[2]=creation[0];transformed[3]=creation[1];
    scripts[0]=0;scripts[1]=reinterpret_cast<unsigned char *>(creation);scripts[2]=reinterpret_cast<unsigned char *>(transformed);
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));assert(registry);
    pool=reinterpret_cast<SceneVmPoolView *>(registry);g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    for(int i=0;i<4096;++i)new(&pool->vms[i]) SceneAnimationVmView;
    for(int i=0;i<32;++i)new(&registry->layers[i]) SceneAnimationVmView;
    memset(&file,0,sizeof(file));file.scripts=scripts;file.index=0xabcd1234;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    RemovalExamples();UpdateExamples();CreationExamples();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(registry);return 0;
}
