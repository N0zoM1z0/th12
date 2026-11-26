#include "SceneRendererConstruction.hpp"
#include "AnimationDrawing.hpp"
#include "Chain.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];
AnimationTemplateVertex g_AnimationTemplateQuad[4];
namespace
{
SceneRendererView *current;
int shaderCalls,chainAllocations;
void *heapVms[2];int heapAllocations,heapDeletes,releases;
unsigned int releaseIds[4];bool mutateNext;
void *methods[119];struct Device {void **methods;} device;
int Count(ChainNode *head)
{int n=0;for(ChainNode *p=head->next;p;p=p->next)++n;return n;}
HRESULT WINAPI Shader(IDirect3DDevice9 *self,IDirect3DVertexShader9 *shader)
{
    assert(self==reinterpret_cast<IDirect3DDevice9 *>(&device) && !shader);
    assert(Count(&g_ChainManager->updateHead.link)==2 && Count(&g_ChainManager->drawHead.link)==28);
    assert(current->mode==1 && current->pool[4095].flags.value==7);
    ++shaderCalls;return E_FAIL; // The constructor ignores the device result.
}
struct DrawBinding {ChainCallback callback;int priority,layer;};
const DrawBinding bindings[]={
    {SceneRendererDrawLayer0Callback,4,0},
    {SceneRendererDrawLayer1Callback,6,1},
    {SceneRendererDrawLayer2Callback,8,2},
    {SceneRendererDrawLayer3Callback,9,3},
    {SceneRendererDrawLayer4Callback,11,4},
    {SceneRendererDrawLayer5Callback,13,5},
    {SceneRendererDrawLayer6Callback,16,6},
    {SceneRendererDrawLayer7Callback,17,7},
    {SceneRendererDrawLayer8Callback,18,8},
    {SceneRendererDrawLayer9Callback,19,9},
    {SceneRendererDrawLayer10Callback,20,10},
    {SceneRendererDrawLayer11Callback,23,11},
    {SceneRendererDrawLayer12Callback,25,12},
    {SceneRendererDrawLayer13Callback,26,13},
    {SceneRendererDrawLayer14Callback,28,14},
    {SceneRendererDrawLayer15Callback,30,15},
    {SceneRendererDrawLayer16Callback,34,16},
    {SceneRendererDrawLayer17Callback,36,17},
    {SceneRendererDrawLayer18Callback,38,18},
    {SceneRendererDrawLayer19Callback,41,19},
    {SceneRendererDrawLayer20Callback,42,20},
    {SceneRendererDrawLayer21Callback,50,21},
    {SceneRendererDrawLayer22Callback,51,22},
    {SceneRendererDrawLayer23Callback,52,23},
    {SceneRendererDrawLayer24Callback,63,24},
    {SceneRendererDrawLayer25Callback,64,25},
    {SceneRendererDrawLayer30Callback,66,30},
    {SceneRendererDrawLayer31Callback,65,31},
};
void CheckChain(ChainElement &head,bool draw)
{
    ChainNode *previous=&head.link;int last=-1,n=0;
    for(ChainNode *node=head.link.next;node;node=node->next)
    {
        ChainElement *e=node->element;
        assert(e && &e->link==node && node->previous==previous && e->context==current);
        assert(e->priority>last && e->flags==0xa5a5a5a7u);
        assert(!e->unknown0c && !e->auxiliaryCallback);
        if(draw)
        {
            int found=0;
            for(int i=0;i<28;++i)if(bindings[i].callback==e->callback)
            {assert(e->priority==bindings[i].priority && e->callback(current)==bindings[i].layer);++found;}
            assert(found==1);
        }
        else if(n==0)assert(e->callback==SceneAnimationSecondaryUpdateCallback && e->priority==8);
        else assert(e->callback==SceneAnimationPrimaryUpdateCallback && e->priority==27);
        previous=node;last=e->priority;++n;
    }
    assert(n==(draw?28:2));
}
struct ReleaseCallback
{
    void Invoke()
    {
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(this);
        assert(releases<4 && vm->generatedVertices);
        assert(current->standalone.generatedVertices && current->layers[0].generatedVertices);
        assert(current->layers[31].generatedVertices && current->pool[4095].generatedVertices);
        releaseIds[releases++]=vm->id;
        if(vm==current->pool)assert(current->used[0]==1);
        if(vm==current->pool+2)assert(current->used[2]==1);
        if(vm==current->pool && mutateNext)vm->updateNode.next=0;
    }
};
SceneVmReleaseCallback ReleaseEntry()
{
    union Entry {void(ReleaseCallback::*member)();SceneVmReleaseCallback callback;} entry;
    typedef char EntrySize[(sizeof(entry)==4)?1:-1];
    entry.member=&ReleaseCallback::Invoke;return entry.callback;
}
void *Buffer(){void *p=malloc(32);assert(p);return p;}
void *StoredPointer(const void *storage,size_t offset)
{
    void *p;memcpy(&p,static_cast<const unsigned char *>(storage)+offset,sizeof(p));return p;
}
void DestructionExample(bool mutate)
{
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(current);
    heapAllocations=heapDeletes=releases=0;heapVms[0]=heapVms[1]=0;mutateNext=mutate;
    SceneAnimationVmView *a=current->pool,*b=current->pool+2;
    SceneAnimationVmView *heapA=new SceneAnimationVmView,*heapB=new SceneAnimationVmView;
    heapA->Reset();heapB->Reset();current->used[0]=current->used[2]=1;
    SceneAnimationVmView *listed[]={a,heapA,b,heapB};
    for(int i=0;i<4;++i){listed[i]->releaseCallback=ReleaseEntry();listed[i]->generatedVertices=Buffer();}
    assert(PublishSceneVmPrimaryBack(a).value==1 && PublishSceneVmPrimaryBack(heapA).value==2);
    assert(PublishSceneVmSecondaryBack(b).value==3 && PublishSceneVmSecondaryBack(heapB).value==4);
    SceneAnimationVmView *child=current->pool+3;
    a->drawNode.InsertAfter(&child->drawNode);child->parent=a;
    child->generatedVertices=Buffer();current->pool[4095].generatedVertices=Buffer();
    current->standalone.generatedVertices=Buffer();
    current->layers[0].generatedVertices=Buffer();current->layers[31].generatedVertices=Buffer();
    AnimationDocumentView document;memset(&document,0,sizeof(document));
    current->files[7]=&document;current->surfaces[0].key=777;
    const int calls=shaderCalls;
    current->~SceneRendererView();
    assert(releases==4 && heapAllocations==2 && heapDeletes==2 && shaderCalls==calls);
    for(int i=0;i<4;++i)assert(releaseIds[i]==static_cast<unsigned int>(i+1));
    // The enclosing storage is still allocated. Inspect destructor writes as
    // raw bytes, without treating the ended C++ object as a live renderer.
    for(int i=0;i<4096;++i)
        assert(!StoredPointer(current,offsetof(SceneRendererView,pool)+i*sizeof(SceneAnimationVmView)+offsetof(SceneAnimationVmView,generatedVertices)));
    for(int i=0;i<32;++i)
        assert(!StoredPointer(current,offsetof(SceneRendererView,layers)+i*sizeof(SceneAnimationVmView)+offsetof(SceneAnimationVmView,generatedVertices)));
    assert(!StoredPointer(current,offsetof(SceneRendererView,standalone)+offsetof(SceneAnimationVmView,generatedVertices)));
    unsigned int childFlags;memcpy(&childFlags,reinterpret_cast<unsigned char *>(child)+offsetof(SceneAnimationVmView,flags),sizeof(childFlags));
    assert((childFlags&0x10000000) && !StoredPointer(child,offsetof(SceneAnimationVmView,parent)));
    assert(StoredPointer(current,offsetof(SceneRendererView,files)+7*sizeof(void *))==&document);
    int key;memcpy(&key,current,sizeof(key));assert(key==777);
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(current));
    assert(Count(&g_ChainManager->updateHead.link)==2 && Count(&g_ChainManager->drawHead.link)==28);
}
void Example(bool locking)
{
    ChainManagerView manager;memset(&manager,0,sizeof(manager));
    manager.updateHead.link.element=&manager.updateHead;
    manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;
    void *storage=malloc(sizeof(SceneRendererView));assert(storage);
    memset(storage,0xa5,sizeof(SceneRendererView));current=static_cast<SceneRendererView *>(storage);
    RenderBatchView *oldRenderer=reinterpret_cast<RenderBatchView *>(&manager);g_RenderBatch=oldRenderer;
    for(int i=0;i<4;++i)
    {
        memset(&g_AnimationTemplateQuad[i],0x5a,sizeof(g_AnimationTemplateQuad[i]));
        g_AnimationQuad[i].x=10.0f+i;g_AnimationQuad[i].y=20.0f+i;g_AnimationQuad[i].z=30.0f+i;
        g_AnimationQuad[i].color=0x12345678u+i;
    }
    int calls=shaderCalls,allocations=chainAllocations;
    assert(new(storage) SceneRendererView==current);
    assert(shaderCalls==calls+1 && chainAllocations==allocations+30 && g_RenderBatch==oldRenderer);
    assert(!g_MainRuntime.criticalDepth[0]);CheckChain(manager.updateHead,false);CheckChain(manager.drawHead,true);
    SceneRendererView *expected=static_cast<SceneRendererView *>(calloc(1,sizeof(SceneRendererView)));assert(expected);
    for(int i=0;i<4;++i)expected->surfaces[i].key=-1;
    expected->mode=1;expected->unknown4b5644=0xff;
    assert(memcmp(current,expected,offsetof(SceneRendererView,pool))==0);
    const size_t tail=offsetof(SceneRendererView,used);
    assert(memcmp(reinterpret_cast<char *>(current)+tail,reinterpret_cast<char *>(expected)+tail,sizeof(*current)-tail)==0);
    // Only pool VMs are Reset after the full clear. Standalone and layer-head
    // VMs, including their constructor sprite sentinels, are instead all zero.
    for(int i=0;i<4096;++i)
    {
        SceneAnimationVmView &vm=current->pool[i];
        assert(vm.spriteId==0 && vm.flags.value==7 && vm.time.previous==-999999);
        assert(vm.updateNode.vm==&vm && vm.drawNode.vm==&vm);
        assert(!vm.layer && !vm.flags2 && !vm.generatedVertices && !vm.time.scale);
        assert(vm.scaleX==1 && vm.scaleY==1 && vm.transform._11==1 && vm.transform._44==1 && vm.color==0xffffffff);
    }
    for(int i=0;i<4;++i)
    {
        const AnimationTemplateVertex &t=g_AnimationTemplateQuad[i];const RenderVertex &v=g_AnimationQuad[i];
        assert(t.rhw==1 && t.u==static_cast<float>(i&1) && t.v==static_cast<float>(i>>1));
        for(int b=0;b<12;++b)assert(t.unknown000[b]==0x5a);
        assert(v.rhw==1 && v.u==static_cast<float>(i&1) && v.v==static_cast<float>(i>>1));
        assert(v.x==10.0f+i && v.y==20.0f+i && v.z==30.0f+i && v.color==0x12345678u+i);
    }
    DestructionExample(locking);
    while(manager.updateHead.link.next)UnregisterChainElement(&manager,manager.updateHead.link.next->element);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    // VM/member destruction is real. Chain ownership and enclosing deallocation
    // remain caller responsibilities and are released explicitly by this fixture.
    free(expected);free(storage);current=0;
}
}
// Seed raw chain allocations to exercise preservation of unknown flag bits.
void *__cdecl operator new(size_t bytes)
{
    assert(bytes==sizeof(ChainElement) || bytes==sizeof(SceneAnimationVmView));
    void *p=malloc(bytes);assert(p);memset(p,0xa5,bytes);
    if(bytes==sizeof(ChainElement))++chainAllocations;
    else {assert(heapAllocations<2);heapVms[heapAllocations++]=p;}
    return p;
}
void __cdecl operator delete(void *p)
{
    if(p && (p==heapVms[0] || p==heapVms[1]))
    {assert(!StoredPointer(p,offsetof(SceneAnimationVmView,generatedVertices)));++heapDeletes;}
    free(p);
}
// Explicit callback fixtures: the test covers construction and real chain
// insertion/removal, not update execution or layer drawing.
int __fastcall SceneAnimationPrimaryUpdateCallback(void *p){assert(p==current);return 100;}
int __fastcall SceneAnimationSecondaryUpdateCallback(void *p){assert(p==current);return 101;}
int __fastcall SceneRendererDrawLayer0Callback(void *p){assert(p==current);return 0;}
int __fastcall SceneRendererDrawLayer1Callback(void *p){assert(p==current);return 1;}
int __fastcall SceneRendererDrawLayer2Callback(void *p){assert(p==current);return 2;}
int __fastcall SceneRendererDrawLayer3Callback(void *p){assert(p==current);return 3;}
int __fastcall SceneRendererDrawLayer4Callback(void *p){assert(p==current);return 4;}
int __fastcall SceneRendererDrawLayer5Callback(void *p){assert(p==current);return 5;}
int __fastcall SceneRendererDrawLayer6Callback(void *p){assert(p==current);return 6;}
int __fastcall SceneRendererDrawLayer7Callback(void *p){assert(p==current);return 7;}
int __fastcall SceneRendererDrawLayer8Callback(void *p){assert(p==current);return 8;}
int __fastcall SceneRendererDrawLayer9Callback(void *p){assert(p==current);return 9;}
int __fastcall SceneRendererDrawLayer10Callback(void *p){assert(p==current);return 10;}
int __fastcall SceneRendererDrawLayer11Callback(void *p){assert(p==current);return 11;}
int __fastcall SceneRendererDrawLayer12Callback(void *p){assert(p==current);return 12;}
int __fastcall SceneRendererDrawLayer13Callback(void *p){assert(p==current);return 13;}
int __fastcall SceneRendererDrawLayer14Callback(void *p){assert(p==current);return 14;}
int __fastcall SceneRendererDrawLayer15Callback(void *p){assert(p==current);return 15;}
int __fastcall SceneRendererDrawLayer16Callback(void *p){assert(p==current);return 16;}
int __fastcall SceneRendererDrawLayer17Callback(void *p){assert(p==current);return 17;}
int __fastcall SceneRendererDrawLayer18Callback(void *p){assert(p==current);return 18;}
int __fastcall SceneRendererDrawLayer19Callback(void *p){assert(p==current);return 19;}
int __fastcall SceneRendererDrawLayer20Callback(void *p){assert(p==current);return 20;}
int __fastcall SceneRendererDrawLayer21Callback(void *p){assert(p==current);return 21;}
int __fastcall SceneRendererDrawLayer22Callback(void *p){assert(p==current);return 22;}
int __fastcall SceneRendererDrawLayer23Callback(void *p){assert(p==current);return 23;}
int __fastcall SceneRendererDrawLayer24Callback(void *p){assert(p==current);return 24;}
int __fastcall SceneRendererDrawLayer25Callback(void *p){assert(p==current);return 25;}
int __fastcall SceneRendererDrawLayer30Callback(void *p){assert(p==current);return 30;}
int __fastcall SceneRendererDrawLayer31Callback(void *p){assert(p==current);return 31;}
int main()
{
    device.methods=methods;methods[92]=reinterpret_cast<void *>(Shader);
    g_MainRuntime.d3dDevice=&device;InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    Example(false);Example(true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);return 0;
}
