#include "SessionReferencesDrawing.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

union OwnerStorage
{
    unsigned int alignment;
    unsigned char bytes[sizeof(SessionReferencesLifetimePrefixView)];
};
static OwnerStorage storage,expected;
RenderBatchView *g_RenderBatch=reinterpret_cast<RenderBatchView *>(0x12340000u);
static SessionReferencesLifetimePrefixView *owner;
static int draws,updates,rendererReads;
static CameraVector expectedOffset,offsetBeforeRead;
// Explicit observation membrane for the renderer global in the drawing TU.
// Fixture services and the test TU use the actual pointer variable normally.
RenderBatchView *ObserveRenderBatch()
{
    if(memcmp(&owner->primaryVm.offset,&offsetBeforeRead,sizeof(offsetBeforeRead))!=0)
    {
        fputs("renderer read after VM coordinate writes\n",stderr);
        exit(42);
    }
    ++rendererReads;
    return g_RenderBatch;
}
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer,SceneAnimationVmView *vm)
{
    assert(renderer==g_RenderBatch && vm==&owner->primaryVm);
    assert(memcmp(&vm->offset,&expectedOffset,sizeof(expectedOffset))==0);
    ++draws;
    return -987; // Service result is intentionally ignored by the real owner.
}
int __stdcall UpdateSessionReferences(SessionReferencesLifetimePrefixView *self)
{
    assert(self==owner); ++updates;
    return -12345;
}
static void Check(int state,float x,float y,float z,float translatedX)
{
    memset(storage.bytes,0xa5,sizeof(storage.bytes));
    owner=reinterpret_cast<SessionReferencesLifetimePrefixView *>(storage.bytes);
    owner->state=state; owner->position.x=x; owner->position.y=y; owner->position.z=z;
    expected=storage; draws=updates=rendererReads=0;
    memcpy(&offsetBeforeRead,&owner->primaryVm.offset,sizeof(offsetBeforeRead));
    expectedOffset.x=translatedX;
    expectedOffset.y=static_cast<float>(static_cast<double>(y)+16.0);
    expectedOffset.z=z;
    SessionReferencesLifetimePrefixView *result=
        reinterpret_cast<SessionReferencesLifetimePrefixView *>(expected.bytes);
    if(state!=2) result->primaryVm.offset=expectedOffset;
    assert(DrawSessionReferences(owner)==1);
    assert(draws==(state==2?0:1));
    assert(rendererReads==(state==2?0:1));
    assert(memcmp(storage.bytes,expected.bytes,sizeof(storage.bytes))==0);
    memcpy(&offsetBeforeRead,&owner->primaryVm.offset,sizeof(offsetBeforeRead));
    ChainCallback draw=SessionReferencesDrawCallback;
    assert(draw(owner)==1 && draws==(state==2?0:2));
    assert(rendererReads==(state==2?0:2));
    assert(memcmp(storage.bytes,expected.bytes,sizeof(storage.bytes))==0);
    ChainCallback update=SessionReferencesUpdateCallback;
    assert(update(owner)==-12345 && updates==1);
    assert(memcmp(storage.bytes,expected.bytes,sizeof(storage.bytes))==0);
}
int main()
{
    Check(2,1.0f,2.0f,3.0f,225.0f);
    Check(0,-224.0f,400.0f,9.0f,0.0f);
    Check(-1,536870912.0f,-16.0f,-0.0f,536871168.0f);
    Check(3,-320.5f,0.25f,123.5f,-96.5f);
    puts("session references drawing source examples passed");
    return 0;
}
