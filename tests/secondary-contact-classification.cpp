#include "SecondaryContactClassification.hpp"
#include "SecondaryContactRectangle.hpp"
#include "SecondaryContact.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostLifetime.hpp"
#include "StageSceneObjects.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4,*g_SessionOwner43e4;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

namespace
{
SceneVmRegistryView *registry;
SecondaryContactOwnerView *owner;
SessionVmOwner43c4View *selection;
SessionHostStorageView *host;
SessionRetentionAnimationsPrefixView retention={0};
SecondaryContactConfigView config={0,3};
SecondaryContactDistortionView gate;
SecondaryDialogueSessionView dialogue;
SceneAnimationFileView file,embeddedFile;
AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0};
unsigned char *scripts[81];
float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}
void Reset()
{
    memset(owner,0,sizeof(*owner));memset(registry,0,sizeof(*registry));memset(host,0,sizeof(*host));
    memset(selection,0,sizeof(*selection));memset(&gate,0,sizeof(gate));memset(&dialogue,0,sizeof(dialogue));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    owner->file=&embeddedFile;owner->config=&config;config.radius=3;
    owner->position.z=123;owner->state=1;owner->graceTime.current=1;
    owner->vm.layer=7;owner->vm.offset.x=41;owner->vm.offset.y=42;owner->vm.offset.z=43;
    file.unknown130=embeddedFile.unknown130=0;g_SessionOwner43e4=host;
    g_SecondaryDialogueSession=&dialogue;g_SessionOwner43c4=selection;
}
void Observe(const CameraVector &position,float radius,int expected)
{
    unsigned char ownerCopy[sizeof(*owner)];memcpy(ownerCopy,owner,sizeof(ownerCopy));
    CameraVector positionCopy=position;SecondaryContactDistortionView gateCopy=gate;
    SessionRetentionAnimationsPrefixView *retained=host->animations;
    assert(ClassifySecondaryContact(&position,radius)==expected);
    assert(!memcmp(ownerCopy,owner,sizeof(ownerCopy)) && !memcmp(&positionCopy,&position,sizeof(position)));
    assert(!memcmp(&gateCopy,&gate,sizeof(gate)) && host->animations==retained);
    assert(!file.unknown130 && !embeddedFile.unknown130 && !registry->executedScripts && !registry->nextId && !registry->first);
    assert(g_SoundManagerQueue.effects.ids[0]==-1 && !g_MainRuntime.criticalDepth[9]);
}
void Boundaries()
{
    const struct { float x,y,own,input; int expected; } cases[]={
        {0,0,3,0,1},{2,0,3,0,1},{3,0,3,0,2},{-3,0,3,0,2},
        {0,3,3,0,2},{42,0,3,0,2},{43,0,3,0,0},{0,43,3,0,0},{44,0,3,0,0},
        {100,3,3,100,2},{108,11,3,100,2},{109,0,3,100,0},
        {150,3,3,150,2},{162,0,3,150,2},{163,0,3,150,0},
        {156,0,3,-150,2},{157,0,3,-150,0},{157,0,3,150,2},
        {36,0,-3,0,2},{37,0,-3,0,0},{0,0,0,0,2},{40,0,0,0,0},
    };
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        Reset();config.radius=cases[i].own;CameraVector p={cases[i].x,cases[i].y,-999};
        Observe(p,cases[i].input,cases[i].expected);
    }
    // Rounding the squared distance to float changes this exact boundary.
    Reset();config.radius=FloatBits(0x3f800001);CameraVector p={config.radius,0,-999};
    Observe(p,0,1);
    Reset();p.x=FloatBits(0x80000000);p.y=0;Observe(p,0,1);
}
void Unordered()
{
    float nan=FloatBits(0x7fc12345),inf=FloatBits(0x7f800000);
    Reset();CameraVector p={nan,0,-999};Observe(p,0,1);
    Reset();p.x=0;p.y=nan;Observe(p,0,1);
    Reset();p.y=0;config.radius=nan;Observe(p,0,1);
    Reset();Observe(p,nan,1);
    Reset();p.z=nan;Observe(p,0,1); // Z is not part of this classification.
    Reset();p.x=inf;Observe(p,0,0);
    Reset();config.radius=-inf;Observe(p,inf,2); // Ordered inner, unordered outer threshold.
    Reset();p.x=nan;owner->state=2;Observe(p,0,0);
}
void Gates()
{
    CameraVector inner={0,0,0},nearPosition={3,0,0},farPosition={43,0,0};
    const int blocked[]={2,4,3};
    for(unsigned int i=0;i<sizeof(blocked)/sizeof(blocked[0]);++i)
    {
        Reset();owner->state=blocked[i];Observe(inner,0,0);Observe(nearPosition,0,2);Observe(farPosition,0,0);
    }
    const int allowed[]={0,1,5,-1};
    for(unsigned int i=0;i<sizeof(allowed)/sizeof(allowed[0]);++i)
    {
        Reset();owner->state=allowed[i];Observe(inner,0,1);
    }
    Reset();owner->flags=2;Observe(inner,0,0);Observe(nearPosition,0,2);
    Reset();owner->flags=0x80000020u;Observe(inner,0,1);
    Reset();g_SessionOwner43e4=0;Observe(inner,0,1);
    Reset();host->animations=&retention;Observe(inner,0,0);Observe(nearPosition,0,2);
    Reset();host->animations=&retention;owner->flags=2;owner->state=4;
    Observe(nearPosition,0,2);Observe(farPosition,0,0);
}
void ActualTransition()
{
    const int frames[]={0,-1,INT_MIN};CameraVector p={0,0,-999};
    for(unsigned int i=0;i<sizeof(frames)/sizeof(frames[0]);++i)
    {
        Reset();owner->graceTime.current=frames[i];gate.flags=1;gate.elapsedFrames=59;selection->selectionGate=1;
        assert(ClassifySecondaryContact(&p,0)==1);
        assert(owner->state==4 && owner->contactTime.previous==-1 && !owner->contactTime.current);
        assert(owner->graceTime.previous==5 && owner->graceTime.current==6 && owner->graceTime.fraction==6);
        assert(file.unknown130==33 && !embeddedFile.unknown130 && registry->executedScripts==34 && registry->nextId==33);
        int count=0;
        for(SceneVmNodeView *n=registry->first;n;n=n->next,++count)
        {
            assert(n->vm->scriptId==(count?80:79) && n->vm->layer==0);
            assert(n->vm->offset.x==224 && n->vm->offset.y==16 && n->vm->offset.z==123);
        }
        assert(count==33 && owner->vm.file==&embeddedFile && owner->vm.scriptId==0 && owner->vm.layer==7);
        assert(owner->vm.offset.x==41 && owner->vm.offset.y==42 && owner->vm.offset.z==43);
        assert(gate.flags==0x21 && g_SoundManagerQueue.effects.ids[0]==2 && g_SoundManagerQueue.effects.counts[0]==1);
        assert(!g_MainRuntime.criticalDepth[9]);
        assert(ClassifySecondaryContact(&p,0)==0); // State4 prevents a second transition.
        CameraVector nearPosition={3,0,0};assert(ClassifySecondaryContact(&nearPosition,0)==2);
        assert(file.unknown130==33 && registry->executedScripts==34);
    }
}
void RectangleBoundaries()
{
    Reset();
    CameraVector *bounds = reinterpret_cast<CameraVector *>(reinterpret_cast<unsigned char *>(owner) + 0x9cc);
    const CameraVector minimum = {-5.0f,-4.0f,0.0f}, maximum = {5.0f,4.0f,0.0f};
    bounds[0] = minimum; bounds[1] = maximum;
    const SecondaryContactExtent extent = {2.0f,2.0f};
    const float nan = FloatBits(0x7fc12345);
    const struct { float x,y; int expected; } cases[] = {
        {-6.0f,0.0f,1},{6.0f,0.0f,1},{0.0f,-5.0f,1},{0.0f,5.0f,1},
        {-6.125f,0.0f,2},{0.0f,5.125f,2},{29.0f,0.0f,2},{0.0f,-28.0f,2},
        {29.125f,0.0f,0},{0.0f,-28.125f,0},{nan,0.0f,1},{0.0f,nan,1},
        {nan,30.0f,0},{6.0f,29.0f,0},
    };
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        const CameraVector p = {cases[i].x,cases[i].y,nan};
        assert(ClassifySecondaryContactRectangle(&p,&extent) == cases[i].expected);
    }
    const CameraVector inner = {-6.0f,0.0f,0.0f}, graze = {-6.125f,0.0f,0.0f};
    assert(owner->state == 1 && !registry->executedScripts);
    owner->state = 2;
    assert(ClassifySecondaryContactRectangle(&inner,&extent) == 0);
    assert(ClassifySecondaryContactRectangle(&graze,&extent) == 2);
    owner->state = 1;
    host->animations = &retention;
    assert(ClassifySecondaryContactRectangle(&inner,&extent) == 0);
    assert(ClassifySecondaryContactRectangle(&graze,&extent) == 2);

    host->animations = 0;
    owner->graceTime.current = 0;
    assert(ClassifySecondaryContactRectangle(&inner,&extent) == 1);
    assert(owner->state == 4 && registry->executedScripts == 34 && file.unknown130 == 33);
}

void RotatedExtents(float x,float y)
{
    float *values=reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(owner)+0x9e4);
    values[0]=x;values[1]=y;
}
void ObserveRotated(const CameraVector &position,float angle,float width,float length,int expected)
{
    unsigned char ownerCopy[sizeof(*owner)];memcpy(ownerCopy,owner,sizeof(ownerCopy));
    CameraVector input=position;
    assert(ClassifyRotatedSecondaryContact(&position,angle,width,length)==expected);
    assert(!memcmp(ownerCopy,owner,sizeof(ownerCopy)) && !memcmp(&input,&position,sizeof(input)));
    assert(!file.unknown130 && !registry->executedScripts && !registry->first);
    assert(g_SoundManagerQueue.effects.ids[0]==-1 && !g_MainRuntime.criticalDepth[9]);
}
void RotatedGeometry()
{
    const struct { float x,y; int expected; } cases[]={
        {0,0,0},{-1,0,0},{11,0,0},{5,-3,0},{5,3,0},
        {-1.125f,0,2},{11.125f,0,2},{5,-3.125f,2},{5,3.125f,2},
        {-16,0,2},{26,0,2},{5,-18,2},{5,18,2},
        {-16.125f,0,0},{26.125f,0,0},{5,-18.125f,0},{5,18.125f,0},
    };
    CameraVector p={0,0,-999};
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        Reset();RotatedExtents(1,1);owner->position.x=cases[i].x;owner->position.y=cases[i].y;
        ObserveRotated(p,0,4,10,cases[i].expected);
    }
    Reset();RotatedExtents(1,1);owner->position.y=5;
    ObserveRotated(p,1.5707963705062866f,4,10,0);
    Reset();RotatedExtents(1,1);owner->position.x=5;
    ObserveRotated(p,1.5707963705062866f,4,10,2);
    Reset();RotatedExtents(1,1);owner->position.y=-5;
    ObserveRotated(p,-1.5707963705062866f,4,10,0);
    Reset();RotatedExtents(1,1);owner->position.x=owner->position.y=3.535534f;
    ObserveRotated(p,0.7853981852531433f,4,10,0);
    Reset();RotatedExtents(1,1);owner->position.x=5;
    ObserveRotated(p,0,-2.25f,10,2);ObserveRotated(p,0,2.25f,10,0);
    Reset();RotatedExtents(-1,1);ObserveRotated(p,0,4,10,0);
    Reset();RotatedExtents(0,0);owner->position.x=10;ObserveRotated(p,0,4,10,0);
    owner->position.x=10.125f;ObserveRotated(p,0,4,10,0);
}
void RotatedGatesAndTransition()
{
    CameraVector p={0,0,0};
    const int blocked[]={2,4,3};
    for(unsigned int i=0;i<sizeof(blocked)/sizeof(blocked[0]);++i)
    {
        Reset();RotatedExtents(1,1);owner->state=blocked[i];owner->graceTime.current=0;
        ObserveRotated(p,0,4,10,0);
        owner->position.x=12;ObserveRotated(p,0,4,10,2);
    }
    Reset();RotatedExtents(1,1);owner->flags=2;owner->graceTime.current=0;ObserveRotated(p,0,4,10,0);
    Reset();RotatedExtents(1,1);host->animations=&retention;owner->graceTime.current=0;
    ObserveRotated(p,0,4,10,0);owner->position.x=12;ObserveRotated(p,0,4,10,2);
    Reset();RotatedExtents(1,1);owner->graceTime.current=INT_MAX;ObserveRotated(p,0,4,10,0);
    float nan=FloatBits(0x7fc12345);
    Reset();RotatedExtents(1,1);ObserveRotated(p,nan,4,10,0);
    Reset();RotatedExtents(nan,nan);ObserveRotated(p,0,nan,nan,0);
    const int frames[]={0,-1,INT_MIN};
    for(int unordered=0;unordered<2;++unordered)
    for(unsigned int i=0;i<sizeof(frames)/sizeof(frames[0]);++i)
    {
        Reset();RotatedExtents(1,1);owner->graceTime.current=frames[i];
        gate.flags=1;gate.elapsedFrames=59;selection->selectionGate=1;
        p.x=unordered?nan:0;
        assert(ClassifyRotatedSecondaryContact(&p,0,4,10)==1);
        assert(owner->state==4 && owner->contactTime.previous==-1 && !owner->contactTime.current);
        assert(owner->graceTime.current==6 && owner->graceTime.previous==5);
        assert(file.unknown130==33 && !embeddedFile.unknown130 && registry->executedScripts==34);
        assert(gate.flags==0x21 && g_SoundManagerQueue.effects.ids[0]==2);
        assert(!g_MainRuntime.criticalDepth[9]);
        assert(ClassifyRotatedSecondaryContact(&p,0,4,10)==0);
    }
}
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    // Prepared physical inputs; the transition, ANM, lookup, interpreter, timer
    // and sound owners all execute. No callback or owned provider is replaced.
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    owner=static_cast<SecondaryContactOwnerView *>(calloc(1,sizeof(*owner)));
    host=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*host)));
    selection=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*selection)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    assert(registry && owner && host && selection && g_SecondaryActorFiles);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(owner);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    memset(&file,0,sizeof(file));memset(&embeddedFile,0,sizeof(embeddedFile));file.index=7;embeddedFile.index=9;
    scripts[0]=scripts[79]=scripts[80]=reinterpret_cast<unsigned char *>(&halt);file.scripts=embeddedFile.scripts=scripts;
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(&file);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;Boundaries();Unordered();Gates();ActualTransition();
        RectangleBoundaries();RotatedGeometry();RotatedGatesAndTransition();
    }
    assert(!g_PrimaryRandomState.calls && !g_TextRandomState.calls);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(registry);free(owner);free(host);free(selection);free(g_SecondaryActorFiles);return 0;
}
