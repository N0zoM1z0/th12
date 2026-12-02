#include "ReplayMenuCapture.hpp"
#include "AnimationDocument.hpp"
#include <assert.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;

namespace
{
struct SmallQueue { unsigned char before[16];RenderCaptureQueueView value;unsigned char after[16]; } smallQueue;
struct Vm { unsigned int id;unsigned char unknown004[0x3f4-4];AnimationSpriteView *sprite;AnimationDocumentTextureView *texture; } vm,otherVm;
AnimationBindingNodeView nodes[2];AnimationSpriteView sprite;AnimationDocumentTextureView texture;
unsigned char *allocation,*renderer,*expectedRenderer;
const size_t rendererBytes=sizeof(AnimationBindingListsView);
int cases;
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
void Packet(RenderCaptureRequestView &p,IDirect3DTexture9 *image,int index,int x,int y,int width,int height)
{
    p.texture=image;p.textureIndex=index;
    p.sourceX=32;p.sourceY=16;p.sourceWidth=384;p.sourceHeight=448;
    p.destinationX=x;p.destinationY=y;p.destinationWidth=width;p.destinationHeight=height;
}
void Queue(int slot,bool nullOccupied=false)
{
    memset(&smallQueue,0xa5,sizeof(smallQueue));
    for(int j=0;j<4;++j)smallQueue.value.requests[j].texture=reinterpret_cast<IDirect3DTexture9 *>(nullOccupied?0:0x11110000+j*4);
    if(slot>=0)smallQueue.value.requests[slot].texture=reinterpret_cast<IDirect3DTexture9 *>(0xffffffffu);
    SmallQueue expected=smallQueue;
    IDirect3DTexture9 *image=reinterpret_cast<IDirect3DTexture9 *>(0x12345678u);
    if(slot>=0)Packet(expected.value.requests[slot],image,-19,-33,71,-384,448);
    ++cases;assert(!EnqueueRenderCapture(reinterpret_cast<RenderBatchView *>(&smallQueue.value),image,-19,-33,71,-384,448));
    assert(!memcmp(&expected,&smallQueue,sizeof(smallQueue)) && g_RenderBatch==reinterpret_cast<RenderBatchView *>(renderer));
}
void Prepare(int slot,bool alias=false,bool zero=false,bool roundUp=false)
{
    memset(allocation,0xa5,rendererBytes+32);g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    RenderCaptureQueueView *queue=reinterpret_cast<RenderCaptureQueueView *>(renderer);
    for(int j=0;j<4;++j)queue->requests[j].texture=0;
    if(slot>=0)queue->requests[slot].texture=reinterpret_cast<IDirect3DTexture9 *>(0xffffffffu);
    memset(&sprite,0xa5,sizeof(sprite));memset(&texture,0xa5,sizeof(texture));memset(&vm,0xa5,sizeof(vm));memset(&otherVm,0xa5,sizeof(otherVm));
    AnimationSpriteView *input=alias?reinterpret_cast<AnimationSpriteView *>(renderer):&sprite;
    input->textureIndex=-27;input->left=zero?-0.0f:-17.875f;input->top=zero?0.0f:33.75f;
    input->width=zero?0.0f:384.875f;input->height=zero?-0.0f:448.5f;
    texture.texture=reinterpret_cast<IDirect3DTexture9 *>(0x12345678u);
    vm.id=41;vm.sprite=input;vm.texture=&texture;otherVm.id=17;
    nodes[0].vm=reinterpret_cast<AnimationBindingVmView *>(&otherVm);nodes[0].next=0;
    nodes[1].vm=reinterpret_cast<AnimationBindingVmView *>(&vm);nodes[1].next=0;
    AnimationBindingListsView *lists=reinterpret_cast<AnimationBindingListsView *>(renderer);
    lists->first=&nodes[0];lists->second=&nodes[1];
    memcpy(expectedRenderer,renderer,rendererBytes);
    if(slot>=0)Packet(reinterpret_cast<RenderCaptureQueueView *>(expectedRenderer)->requests[slot],texture.texture,-27,zero?0:-17,zero?0:33,zero?0:384,zero?0:448);
    Vm expectedVm=vm,expectedOther=otherVm;AnimationSpriteView expectedSprite=sprite;AnimationDocumentTextureView expectedTexture=texture;
    AnimationBindingNodeView expectedNodes[2];memcpy(expectedNodes,nodes,sizeof(nodes));
    const unsigned int savedControl=_controlfp(0,0);
    if(roundUp)_controlfp(_RC_UP,_MCW_RC);
    ++cases;PrepareReplayMenuAnimation(AnimationVmId(41));
    if(roundUp){assert((_controlfp(0,0)&_MCW_RC)==_RC_UP);_controlfp(savedControl,_MCW_RC);}
    assert(!memcmp(renderer,expectedRenderer,rendererBytes) && !memcmp(&vm,&expectedVm,sizeof(vm)) && !memcmp(&otherVm,&expectedOther,sizeof(otherVm)));
    assert(!memcmp(&sprite,&expectedSprite,sizeof(sprite)) && !memcmp(&texture,&expectedTexture,sizeof(texture)) && !memcmp(nodes,expectedNodes,sizeof(nodes)));
    for(int j=0;j<16;++j)assert(allocation[j]==0xa5 && allocation[16+rendererBytes+j]==0xa5);
}
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    allocation=static_cast<unsigned char *>(malloc(rendererBytes+32));expectedRenderer=static_cast<unsigned char *>(malloc(rendererBytes));assert(allocation && expectedRenderer);
    renderer=allocation+16;g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    for(int j=0;j<4;++j)Queue(j);Queue(-1,true);
    memset(&smallQueue,0xa5,sizeof(smallQueue));for(int j=0;j<4;++j)smallQueue.value.requests[j].texture=0;
    smallQueue.value.requests[0].texture=reinterpret_cast<IDirect3DTexture9 *>(0xffffffffu);SmallQueue expected=smallQueue;
    IDirect3DTexture9 *negative=reinterpret_cast<IDirect3DTexture9 *>(0x80000001u);
    Packet(expected.value.requests[0],negative,7,1,2,3,4);++cases;
    assert(!EnqueueRenderCapture(reinterpret_cast<RenderBatchView *>(&smallQueue.value),negative,7,1,2,3,4) && !memcmp(&smallQueue,&expected,sizeof(smallQueue)));
    IDirect3DTexture9 *replacement=reinterpret_cast<IDirect3DTexture9 *>(0x43210000u);
    Packet(expected.value.requests[0],replacement,8,5,6,7,8);++cases;
    assert(!EnqueueRenderCapture(reinterpret_cast<RenderBatchView *>(&smallQueue.value),replacement,8,5,6,7,8) && !memcmp(&smallQueue,&expected,sizeof(smallQueue)));
    for(int j=0;j<4;++j)Prepare(j,false,false,j==3);
    Prepare(-1);Prepare(0,true);Prepare(2,false,true);
    free(expectedRenderer);free(allocation);
    printf("Replay menu capture slot/rectangle/truncation/alias protocols passed (%d cases)\n",cases);
    return 0;
}
