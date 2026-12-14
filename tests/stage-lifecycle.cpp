#include "StageSceneLifecycle.hpp"
#include "StageSceneIndependentLifetime.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include "VmBindings.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
StageResourceView *g_StagePrimary,*g_StageSecondary;
unsigned int g_StageVariant,g_StageResourceFlags;
float g_AnimationTimeScale=1.0f;
char g_SecondaryProgramFilename[260];
ErrorLogBufferView g_RuntimeLog;
const char g_StageResourceLoadError[]="stage load failed\n";
const char g_StageAnimationLoadError[]="animation load failed\n";
namespace
{
ChainManagerView chains;
SceneVmRegistryView *renderer;
unsigned char blob[0xe0];
int resourceCalls,acquireCalls,resourceFailure,animationFailure,callbacks,mutateVariant;
unsigned int expectedSlot;
StageSceneStorageView *observed;
void Chains()
{
    memset(&chains,0,sizeof(chains));chains.updateHead.link.element=&chains.updateHead;
    chains.drawHead.link.element=&chains.drawHead;g_ChainManager=&chains;
}
void ClearLog()
{
    memset(&g_RuntimeLog,0,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;
}
void FixtureBlob(short objects=2)
{
    memset(blob,0,sizeof(blob));StageSceneBlobHeaderView *h=reinterpret_cast<StageSceneBlobHeaderView *>(blob);
    h->objectCount=objects;h->vmCount=2;h->instancesOffset=0xc0;h->scriptOffset=0xd0;
    strcpy(h->animationFilename,"synthetic.anm");unsigned int *offsets=reinterpret_cast<unsigned int *>(blob+0x90);
    offsets[0]=0xa0;offsets[1]=0xb0;
}
AnimationDocumentView *MakeDocument(unsigned int slot)
{
    AnimationDocumentView *d=new AnimationDocumentView;memset(d,0,sizeof(*d));
    d->data=static_cast<AnimationChunkHeaderView *>(calloc(1,sizeof(AnimationChunkHeaderView)));assert(d->data);
    reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[slot]=d;return d;
}
void CleanupDocument(unsigned int slot)
{
    AnimationDocumentView **cell=&reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[slot];
    if(*cell){DestroyAnimationDocument(*cell);::operator delete(*cell);*cell=0;}
}
void Reset()
{
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[3]);
    Chains();ClearLog();FixtureBlob();resourceCalls=acquireCalls=resourceFailure=animationFailure=callbacks=mutateVariant=0;
    g_StagePrimary=g_StageSecondary=0;g_StageVariant=0;g_StageResourceFlags=0;g_MainRuntime.flags=0;
    observed=0;expectedSlot=3;strcpy(g_SecondaryProgramFilename,"untouched");
}
void CheckLoaded(StageSceneStorageView *stage)
{
    assert(stage->source && stage->data && reinterpret_cast<void *>(stage->source)!=stage->data);
    assert(stage->objects==reinterpret_cast<StageSceneObjectView **>(reinterpret_cast<unsigned char *>(stage->data)+0x90));
    assert(stage->objects[0]==reinterpret_cast<StageSceneObjectView *>(reinterpret_cast<unsigned char *>(stage->data)+0xa0));
    assert(stage->objects[1]==reinterpret_cast<StageSceneObjectView *>(reinterpret_cast<unsigned char *>(stage->data)+0xb0));
    assert(stage->instances==reinterpret_cast<unsigned char *>(stage->data)+0xc0 && stage->scriptBase==reinterpret_cast<unsigned char *>(stage->data)+0xd0);
    assert(*reinterpret_cast<unsigned int *>(stage->source+0x90)==0xa0 && *reinterpret_cast<unsigned int *>(stage->source+0x94)==0xb0);
}
void LoaderExamples()
{
    Reset();StageSceneStorageView *stage=new StageSceneStorageView;observed=stage;
    assert(LoadStageSceneStorage(stage,"first.std")==0 && resourceCalls==1 && acquireCalls==1);
    CheckLoaded(stage);unsigned char *cached=stage->source;
    // Native replaces these allocations without freeing; its caller owns reuse cleanup.
    free(stage->data);stage->data=0;free(stage->objectVms);stage->objectVms=0;
    strcpy(g_SecondaryProgramFilename,"shared-ecl-path");
    assert(LoadStageSceneStorage(stage,"ignored.std")==0 && resourceCalls==1 && acquireCalls==2 && stage->source==cached);
    assert(strcmp(g_SecondaryProgramFilename,"shared-ecl-path")==0);CheckLoaded(stage);
    g_StageResourceFlags=1;delete stage;CleanupDocument(3);
    Reset();FixtureBlob(-1);stage=new StageSceneStorageView;observed=stage;
    assert(LoadStageSceneStorage(stage,"negative-count.std")==0 && reinterpret_cast<unsigned int *>(stage->data+1)[0]==0xa0);
    g_StageResourceFlags=1;delete stage;CleanupDocument(3);
}
void InitializationAndDestruction()
{
    Reset();g_MainRuntime.flags=0x8000;g_StageVariant=1;expectedSlot=4;mutateVariant=1;
    StageSceneCameraView *camera=reinterpret_cast<StageSceneCameraView *>(g_MainRuntime.unknown00c+0x428);
    memset(camera,0x35,sizeof(*camera));StageSceneCameraView expected=*camera;
    CameraVector position={0,0,-600},target={0,300,600},up={0,1,0},zero={0,0,0};
    expected.position=position;expected.targetOffset=target;expected.up=up;expected.eyeOffset=zero;
    StageSceneStorageView *stage=new StageSceneStorageView;observed=stage;
    stage->reset094=stage->reset0e0=stage->reset35d8=77;stage->scriptFlags=0x20;
    assert(InitializeStageSceneStorage(stage,"complete.std")==0 && stage->variant==1 && g_StagePrimary==reinterpret_cast<StageResourceView *>(stage));
    assert(g_StageVariant==0);CheckLoaded(stage);assert(memcmp(&stage->camera,&expected,sizeof(expected))==0 && stage->distanceSquared==9610000.0f);
    assert(stage->time.flags==1 && stage->time.scale==&g_AnimationTimeScale && stage->time.previous==-1 && !stage->time.current && !stage->time.fraction);
    assert(!stage->reset094 && !stage->reset0e0 && !stage->reset35d8 && stage->scriptFlags==0x21);
    assert(stage->updateChain->priority==12 && stage->drawChain->priority==2 && stage->overlayChain->priority==5);
    assert(chains.updateHead.link.next==&stage->updateChain->link && chains.drawHead.link.next==&stage->drawChain->link && stage->drawChain->link.next==&stage->overlayChain->link);
    assert((stage->updateChain->flags&3)==1 && stage->updateChain->context==stage);
    assert(stage->updateChain->callback(stage)==11 && stage->drawChain->callback(stage)==12 && stage->overlayChain->callback(stage)==13 && callbacks==3);
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[3]);
    // Dynamic VM storage is raw: its per-VM optional allocation is not owned here.
    memset(stage->objectVms,0,2*sizeof(SceneAnimationVmView));void *rawVmAllocation=malloc(32);stage->objectVms[0].generatedVertices=rawVmAllocation;
    stage->scriptVms[7].generatedVertices=malloc(16);stage->auxiliaryVms[2].generatedVertices=malloc(16);
    // Real mesh cleanup marks an existing VM through the renderer's registry.
    SceneAnimationVmView vm;vm.Reset();vm.id=123;SceneVmNodeView node={&vm,0,0};renderer->first=&node;
    VmBindingBlockView *block=new VmBindingBlockView;memset(block,0,sizeof(*block));block->count=2;
    block->ids=static_cast<unsigned int *>(calloc(2,4));block->ids[0]=123;block->storage00c=malloc(8);block->storage010=malloc(8);block->storage014=malloc(8);stage->bindings=block;
    g_StageSecondary=reinterpret_cast<StageResourceView *>(stage);delete stage;
    free(rawVmAllocation);renderer->first=0;
    assert(vm.flags.value&0x10000000u);assert(!g_StagePrimary && !g_StageSecondary && !chains.updateHead.link.next && !chains.drawHead.link.next);
    assert(!reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[4]);assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[3]);
}
void IndependentLifetimeExamples()
{
    Reset();
    StageSceneStorageView *stage=new StageSceneStorageView;
    observed=stage;
    assert(!LoadStageSceneStorageChecked(stage,"independent.std"));
    CheckLoaded(stage);
    const size_t address=reinterpret_cast<size_t>(stage);
    g_StagePrimary=g_StageSecondary=reinterpret_cast<StageResourceView *>(stage);
    assert(reinterpret_cast<size_t>(DeleteStageSceneStorage(stage))==address);
    assert(!g_StagePrimary && !g_StageSecondary &&
        !reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[3]);

    Reset();
    StageSceneStorageView *other=reinterpret_cast<StageSceneStorageView *>(0x12340000);
    g_StagePrimary=reinterpret_cast<StageResourceView *>(other);
    ReleaseStageSceneStorage(0);
    assert(g_StagePrimary==reinterpret_cast<StageResourceView *>(other) &&
        !resourceCalls && !acquireCalls);
    g_StagePrimary=0;

    stage=CreateStageSceneStorage("independent-release.std");
    assert(stage && g_StagePrimary==reinterpret_cast<StageResourceView *>(stage));
    ReleaseStageSceneStorage(stage);
    assert(!g_StagePrimary && !chains.updateHead.link.next && !chains.drawHead.link.next &&
        !reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[3]);

    Reset(); resourceFailure=1;
    stage=new StageSceneStorageView;
    assert(LoadStageSceneStorageChecked(stage,"independent-missing.std")==-1);
    assert(!stage->source && !stage->data && !acquireCalls);
    ReleaseStageSceneStorage(stage);

    Reset(); animationFailure=1;
    stage=new StageSceneStorageView;
    assert(LoadStageSceneStorageChecked(stage,"independent-animation-failure.std")==-1);
    assert(stage->source && stage->data && !stage->objectVms);
    ReleaseStageSceneStorage(stage);
}
void FailureAndOwnershipExamples()
{
    Reset();resourceFailure=1;MakeDocument(3);StageResourceView *other=reinterpret_cast<StageResourceView *>(0x12340000);g_StageSecondary=other;
    assert(!CreateStageSceneStorage("missing.std") && resourceCalls==1 && !acquireCalls);
    assert(g_RuntimeLog.hasError && strstr(g_RuntimeLog.buffer.text,g_StageResourceLoadError));
    assert(!g_StagePrimary && g_StageSecondary==other && !reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[3]);
    Reset();animationFailure=1;
    StageSceneStorageView *failed=new StageSceneStorageView;
    assert(LoadStageSceneStorage(failed,"direct-failure.std")==-1 && failed->source && failed->data && !failed->objectVms);
    assert(!g_RuntimeLog.hasError && strstr(g_RuntimeLog.buffer.text,g_StageAnimationLoadError));delete failed;
    Reset();animationFailure=1;
    assert(!CreateStageSceneStorage("no-anm.std") && resourceCalls==1 && acquireCalls==1 && !g_StagePrimary);
    assert(g_RuntimeLog.hasError && strstr(g_RuntimeLog.buffer.text,g_StageAnimationLoadError) && strstr(g_RuntimeLog.buffer.text,g_StageResourceLoadError));
    Reset();g_StageResourceFlags=1;StageSceneStorageView *stage=CreateStageSceneStorage("owned.std");assert(stage);
    AnimationDocumentView *retained=reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[3];delete stage;
    assert(reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[3]==retained);CleanupDocument(3);
    Reset();stage=CreateStageSceneStorage("other-root.std");assert(stage);g_StagePrimary=other;g_StageSecondary=other;delete stage;
    assert(g_StagePrimary==other && g_StageSecondary==other);
}
}
unsigned char *__stdcall LoadResourceFile(const char *filename,unsigned int *size,int mode)
{
    assert(filename==g_SecondaryProgramFilename && mode==0 && size);++resourceCalls;
    if(observed)assert(g_StagePrimary==0 || g_StagePrimary==reinterpret_cast<StageResourceView *>(observed));
    if(mutateVariant)g_StageVariant=0;
    if(resourceFailure)return 0;
    *size=sizeof(blob);unsigned char *copy=static_cast<unsigned char *>(malloc(sizeof(blob)));memcpy(copy,blob,sizeof(blob));return copy;
}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int slot,const char *filename)
{
    assert(static_cast<unsigned int>(slot)==expectedSlot && strcmp(filename,"synthetic.anm")==0);++acquireCalls;
    if(animationFailure)return 0;
    AnimationDocumentView *file=reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[slot];return file?file:MakeDocument(slot);
}
int __stdcall UpdateStageSceneStorage(StageSceneStorageView *stage){assert(stage==observed);++callbacks;return 11;}
int __stdcall DrawStageSceneStorage(StageSceneStorageView *stage){assert(stage==observed);++callbacks;return 12;}
int __stdcall DrawStageSceneOverlay(StageSceneStorageView *stage){assert(stage==observed);++callbacks;return 13;}
int main()
{
    renderer=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*renderer)));assert(renderer);g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    for(int i=0;i<12;++i)InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    LoaderExamples();InitializationAndDestruction();FailureAndOwnershipExamples();IndependentLifetimeExamples();
    for(int i=0;i<12;++i)DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);free(renderer);return 0;
}
