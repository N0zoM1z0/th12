#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "MainRuntime.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SessionActorEmissionFields.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
SecondaryHostFilesView *g_SecondaryActorFiles;
StageDistortionGateView *g_StageDistortionGate;
namespace
{
SceneVmRegistryView *registry,*replacement;
SceneVmPoolView *pool;
SceneAnimationFileView file;
unsigned char scriptData;
unsigned char *scripts[4]={0,&scriptData,&scriptData,&scriptData};
int executions,hook,expectedDepth;
SessionActorFileRecordView *cleanupRecord;
unsigned short callbackState;
int cleanupEvents;

void __fastcall OnCleanup(AnimationEventVmView *vm, int event)
{
    assert(vm == reinterpret_cast<AnimationEventVmView *>(&cleanupRecord->vm));
    assert(event == 1 && cleanupRecord->vm.event == 9 && cleanupRecord->state532 == callbackState);
    ++cleanupEvents;
}

void ClearRegistry()
{
    registry->first=registry->firstTail=registry->second=registry->secondTail=0;
    registry->nextId=registry->executedScripts=0;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
}
void CheckReset(const SceneAnimationVmView &vm)
{
    assert(vm.scaleX==1 && vm.scaleY==1 && vm.scale050==1 && vm.scale054==1);
    assert(vm.flags.value==7 && vm.flags2==0 && vm.color==0xffffffff);
    assert(vm.time.previous==-999999 && vm.time.current==0 && vm.time.fraction==0 && !vm.time.flags && !vm.time.scale);
    assert(vm.updateNode.vm==&vm && !vm.updateNode.next && !vm.updateNode.previous);
    assert(vm.drawNode.vm==&vm && !vm.drawNode.next && !vm.drawNode.previous);
    const float *m=&vm.transform._11;
    for(int i=0;i<16;++i)assert(m[i]==(i%5?0.0f:1.0f));
    assert(!vm.tween0.duration && !vm.tween1.duration && !vm.tween2.duration && !vm.tween3.duration && !vm.tween4.duration);
    assert(!vm.tween5.duration && !vm.tween6.duration && !vm.tween7.duration && !vm.tween8.duration && !vm.tween9.duration);
}

void CheckRecordCleanup()
{
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*g_SecondaryActorFiles)));
    cleanupRecord = static_cast<SessionActorFileRecordView *>(calloc(1, sizeof(*cleanupRecord)));
    assert(g_SecondaryActorFiles && cleanupRecord);
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(&file);
    SessionActorRecordEmissionFields &record = EmissionFields(cleanupRecord);
    record.vm.callback = OnCleanup;
    record.position.x = 3.5f;
    record.position.y = 200.0f;
    record.position.z = -2.0f;
    record.cleanupScript = 2;
    record.flags = 0x100u;
    for (int locked = 0; locked != 2; ++locked)
    {
        record.state = 2;
        record.vm.event = 9;
        record.firstTime.current = 41;
        expectedDepth = locked;
        callbackState = 3;
        g_MainRuntime.flags = locked ? 0x8000u : 0;
        const int priorExecutions = executions;
        const unsigned int refs = file.unknown130;
        assert(BeginSessionActorRecordCleanup(cleanupRecord) == 1);
        assert(executions == priorExecutions + 1 && cleanupEvents == locked + 1);
        assert(record.state == 3 && record.vm.event == 1 && record.flags == 0x100u);
        assert(record.firstTime.previous == -1 && record.firstTime.current == 0 &&
            record.firstTime.fraction == 0.0f && record.firstTime.scale == &g_AnimationTimeScale);
        SceneAnimationVmView *vm = registry->firstTail->vm;
        assert(vm->file == &file && vm->layer == 23 && vm->scriptId == 2 && file.unknown130 == refs + 1);
        assert(vm->offset.x == 227.5f && vm->offset.y == 216.0f && vm->offset.z == -2.0f);
        assert(!g_MainRuntime.criticalDepth[9]);
    }
    record.state = 1;
    record.vm.event = 9;
    record.position.x = 200.0f; // The inner edge of the margin is exactly 192.
    record.firstTime.current = 41;
    callbackState = 1;
    const int priorExecutions = executions;
    assert(BeginSessionActorRecordCleanup(cleanupRecord) == 1);
    assert(cleanupEvents == 3 && executions == priorExecutions);
    assert(record.state == 3 && record.vm.event == 1 && record.flags == 0x108u && record.firstTime.current == 41);
    assert(BeginSessionActorRecordCleanup(cleanupRecord) == 0 && cleanupEvents == 3);
    g_MainRuntime.flags = 0;
    free(cleanupRecord);
    free(g_SecondaryActorFiles);
    g_SecondaryActorFiles = 0;
}
}
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(raw);
    ++executions;
    assert(!vm->id && vm->flags.value==6 && vm->flags2==0 && vm->file==&file);
    assert(vm->fileId==0x5678 && vm->scriptStart==&scriptData && vm->instruction==&scriptData);
    assert(vm->time.previous==-1 && !vm->time.current && vm->time.fraction==0 && vm->time.flags==1 && vm->time.scale==&g_AnimationTimeScale);
    assert(g_MainRuntime.criticalDepth[9]==expectedDepth);
    if(hook==1){g_RenderBatch=reinterpret_cast<RenderBatchView *>(replacement);hook=0;}
    if(hook==2){g_MainRuntime.flags&=~0x8000u;hook=0;}
    return -123; // Binding ignores the interpreter result.
}
int main()
{
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    replacement=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*replacement)));
    assert(registry && replacement);pool=reinterpret_cast<SceneVmPoolView *>(registry);
    for(int i=0;i<4096;++i)new(&pool->vms[i]) SceneAnimationVmView;
    memset(&file,0,sizeof(file));file.index=0x12345678;file.scripts=scripts;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);ClearRegistry();
    unsigned char storage[sizeof(SceneAnimationVmView)];memset(storage,0xa5,sizeof(storage));
    SceneAnimationVmView *vm=new(storage) SceneAnimationVmView;
    unsigned char expected[sizeof(storage)]={0};expected[0x3e4]=expected[0x3e5]=0xff;
    assert(memcmp(vm,expected,sizeof(expected))==0);
    memset(vm,0xa5,sizeof(*vm));vm->layer=-9;
    unsigned int offsetBits[3]={0x80000000,0x7fc12345,0x3f800000};memcpy(&vm->offset,offsetBits,sizeof(offsetBits));
    vm->Reset();CheckReset(*vm);assert(vm->layer==-9 && memcmp(&vm->offset,offsetBits,sizeof(offsetBits))==0);
    // First free slot is returned as-is. Only the second candidate is reset.
    pool->cursor=4095;pool->vms[4095].event=123;
    assert(AllocateSceneAnimationVm()==&pool->vms[4095] && pool->cursor==0 && pool->used[4095] && pool->vms[4095].event==123);
    pool->cursor=4095;pool->vms[0].layer=13;pool->vms[0].offset.x=9;
    assert(AllocateSceneAnimationVm()==&pool->vms[0] && pool->cursor==1 && pool->used[0]);
    CheckReset(pool->vms[0]);assert(pool->vms[0].layer==13 && pool->vms[0].offset.x==9);
    pool->cursor=4095;pool->used[1]=0;SceneAnimationVmView *heap=AllocateSceneAnimationVm();
    assert(heap!=&pool->vms[1] && heap!=&pool->vms[4095] && heap!=&pool->vms[0] && pool->cursor==1 && !pool->used[1]);
    CheckReset(*heap);delete heap;
    // Both directions on both lists, unsigned ID wrap, and saved successor repair.
    SceneAnimationVmView a,b,c,d;ClearRegistry();registry->nextId=0xfffffffe;
    assert(PublishSceneVmPrimaryBack(&a).value==0xffffffff);
    assert(PublishSceneVmPrimaryFront(&b).value==1 && registry->first==&b.updateNode && registry->firstTail==&a.updateNode);
    assert(b.updateNode.next==&a.updateNode && a.updateNode.previous==&b.updateNode);
    assert(PublishSceneVmSecondaryFront(&c).value==2 && registry->second==&c.updateNode && registry->secondTail==&c.updateNode);
    assert(PublishSceneVmSecondaryBack(&d).value==3 && c.updateNode.next==&d.updateNode && d.updateNode.previous==&c.updateNode);
    SceneAnimationVmView successor,inserted;registry->firstTail=&a.updateNode;a.updateNode.next=&successor.updateNode;
    PublishSceneVmPrimaryBack(&inserted);
    assert(inserted.updateNode.next==&successor.updateNode && successor.updateNode.previous==&inserted.updateNode);
    ClearRegistry();PublishSceneVmPrimaryFront(&a);PublishSceneVmSecondaryBack(&b);
    assert(registry->first==registry->firstTail && registry->second==registry->secondTail);
    for (int secondary = 0; secondary != 2; ++secondary)
    {
        ClearRegistry();
        registry->nextId = 0xffffffffu;
        a.updateNode.vm = &b;
        a.updateNode.next = &b.updateNode;
        a.updateNode.previous = &c.updateNode;
        AnimationVmId id = secondary ? PublishSceneVmSecondaryBack(&a) : PublishSceneVmPrimaryBack(&a);
        assert(id.value == 1 && a.id == 1 && registry->nextId == 1);
        assert(a.updateNode.vm == &a && !a.updateNode.next && !a.updateNode.previous);
        if (secondary)
            assert(!registry->first && registry->second == &a.updateNode && registry->secondTail == &a.updateNode);
        else
            assert(!registry->second && registry->first == &a.updateNode && registry->firstTail == &a.updateNode);

        b.updateNode.vm = &c;
        b.updateNode.next = &c.updateNode;
        b.updateNode.previous = &d.updateNode;
        id = secondary ? PublishSceneVmSecondaryFront(&b) : PublishSceneVmPrimaryFront(&b);
        assert(id.value == 2 && b.id == 2 && registry->nextId == 2);
        assert(b.updateNode.vm == &b && b.updateNode.next == &a.updateNode && !b.updateNode.previous);
        assert(!a.updateNode.next && a.updateNode.previous == &b.updateNode);
        if (secondary)
            assert(!registry->first && registry->second == &b.updateNode && registry->secondTail == &a.updateNode);
        else
            assert(!registry->second && registry->first == &b.updateNode && registry->firstTail == &a.updateNode);
    }
    // Missing/busy script clears the entire object, including preserved fields.
    memset(vm,0xa5,sizeof(*vm));file.BindScript(vm,0);memset(expected,0,sizeof(expected));assert(memcmp(vm,expected,sizeof(expected))==0);
    file.busy=1;memset(vm,0xa5,sizeof(*vm));file.BindScriptAtPosition(vm,1,0);assert(memcmp(vm,expected,sizeof(expected))==0);file.busy=0;
    vm->layer=12;vm->offset.x=17;executions=0;hook=1;
    file.BindScript(vm,1);assert(executions==1 && vm->layer==12 && vm->offset.x==17 && registry->executedScripts==0 && replacement->executedScripts==1);
    ClearRegistry();CameraVector position={0.576f,-0.0f,5};
    file.BindScriptAtPosition(vm,2,&position);assert(memcmp(&vm->position,&position,sizeof(position))==0 && registry->executedScripts==1);
    // Dynamic factory flags exercise every publication route and both binding paths.
    ClearRegistry();memset(pool->used,0,sizeof(pool->used));pool->cursor=0;
    for(unsigned flags=0;flags<16;++flags)
    {
        unsigned int before=file.unknown130;pool->vms[pool->cursor].layer=91;
        const CameraVector *input=flags?&position:0;expectedDepth=(flags&1)?1:0;
        g_MainRuntime.flags=expectedDepth?0x8000:0;
        AnimationVmId id=CreateSceneAnimationVmId(&file,3,flags==0?-1:23,input,flags);
        SceneAnimationVmView *created=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
        assert(created && created->id==id.value && created->scriptId==3 && file.unknown130==before+1 && !g_MainRuntime.criticalDepth[9]);
        assert(created->layer==(flags?23:91) && !created->flags2);
        assert(created->offset.x==(flags&1?static_cast<float>(position.x+32.0+192.0):input?position.x:0));
        assert(created->offset.y==(flags&1?static_cast<float>(position.y+16.0):input?position.y:0));
        assert(created->offset.z==(input?position.z:0));
        assert(created->position.x==(flags&8?position.x:0) && created->position.z==(flags&8?position.z:0));
        SceneVmNodeView *node=flags&4?(flags&2?registry->second:registry->secondTail):(flags&2?registry->first:registry->firstTail);
        assert(node==&created->updateNode);
    }
    // The flag is reloaded after execution. Clearing it skips native unlock.
    expectedDepth=1;g_MainRuntime.flags=0x8000;hook=2;
    CreateSceneAnimationVmId(&file,1,0,0,0);assert(!g_MainRuntime.flags && g_MainRuntime.criticalDepth[9]==1);
    LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);g_MainRuntime.criticalDepth[9]=0;expectedDepth=0;
    unsigned int before=file.unknown130;AnimationVmId invalid=CreateSceneAnimationVmId(&file,0,23,&position,1);
    vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,invalid));
    assert(vm && !vm->file && vm->layer==0 && vm->offset.x==0 && vm->id==invalid.value && file.unknown130==before+1);
    CheckRecordCleanup();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(replacement);free(registry);return 0;
}
