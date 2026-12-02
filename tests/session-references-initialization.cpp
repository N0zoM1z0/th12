#include "SessionReferencesInitialization.hpp"
#include "SecondaryShotConfiguration.hpp"
#include "SessionReferencesDrawing.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionRetainedReferencesData;
unsigned int g_StageResourceFlags=1;
float g_AnimationTimeScale=1.0f;
ErrorLogBufferView g_RuntimeLog;
extern "C" { SessionReferenceSettingsView ReferenceSettingsStorage; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_ReferenceSettingsStorage")
const char *g_SessionReferenceAnimationFiles[]={"fixture0.anm","fixture1.anm","fixture2.anm"};
const char *g_SessionReferenceConfigurationFiles[]={"fixture0a.sht","fixture0b.sht","fixture1a.sht","fixture1b.sht","fixture2a.sht","fixture2b.sht"};
float g_SessionReferenceValue04[]={2,3.5f,3};
float g_SessionReferenceValue0c[]={60,70,60};
float g_SessionReferenceExtent2[]={100,118,100};
float g_SessionReferenceValue08[]={5,7,6};
extern const char g_SessionReferenceLoadError[]="fixture reference load error";
SecondaryShotCreateCallback g_SecondaryShotCreateCallbacks[]={0};
SecondaryShotUpdateCallback g_SecondaryShotUpdateCallbacks[]={0};
void *g_SecondaryShotOtherCallbacks[]={0};
SecondaryShotHitCallback g_SecondaryShotHitCallbacks[]={0};

namespace
{
union ConfigStorage { unsigned int alignment; unsigned char bytes[0x280]; } configuration;
union RendererStorage { unsigned int alignment; unsigned char bytes[0x100]; } renderer;
ChainManagerView manager;
SceneAnimationFileView file;
unsigned char script[16],*scripts[]={script};
SessionReferencesLifetimePrefixView *owner;
void *chainAllocations[2];
int chains,ownerFrees,chainFrees,acquisitions,loads,logs,clears,executions,marks;
bool track,initializing,failAnimation,failConfiguration,busyBinding,changeSelection,throwAllocation;
float alternateScale=0.5f;

SessionReferenceConfigurationValues &Data()
{ return *reinterpret_cast<SessionReferenceConfigurationValues *>(configuration.bytes); }
void Setup(bool cache,bool busy)
{
    assert(!g_SecondaryActorReferences);
    memset(&configuration,0xa5,sizeof(configuration));
    Data().groupCount=0; Data().axisSpeed0=2.015625f; Data().axisSpeed1=-1.99609375f;
    Data().diagonalSpeed0=0.25f; Data().diagonalSpeed1=-0.00390625f;
    Data().powerLevels=0x40000001; Data().powerUnit=-7;
    memset(&manager,0,sizeof(manager));
    manager.updateHead.link.element=&manager.updateHead;
    manager.drawHead.link.element=&manager.drawHead;
    g_ChainManager=&manager;
    memset(&renderer,0,sizeof(renderer)); g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer.bytes);
    memset(&file,0,sizeof(file)); file.index=7; file.scripts=scripts; file.busy=busy;
    memset(&ReferenceSettingsStorage,0x5a,sizeof(ReferenceSettingsStorage));
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&ReferenceSettingsStorage);
    assert(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x50==
        reinterpret_cast<unsigned char *>(&ReferenceSettingsStorage.primarySelection));
    assert(reinterpret_cast<unsigned char *>(&g_SessionSettings)+0x54==
        reinterpret_cast<unsigned char *>(&ReferenceSettingsStorage.secondarySelection));
    ReferenceSettingsStorage.primarySelection=0; ReferenceSettingsStorage.secondarySelection=1;
    g_SessionRetainedReferencesData=cache?configuration.bytes:0;
    chains=ownerFrees=chainFrees=acquisitions=loads=logs=clears=executions=marks=0;
    owner=0; initializing=false; track=true;
    failAnimation=failConfiguration=changeSelection=throwAllocation=false; busyBinding=busy;
}
void CheckTimer(const StageTimerView &time,int previous,int current,float fraction,bool initialized)
{
    assert(time.previous==previous && time.current==current && time.fraction==fraction);
    assert(time.flags==(initialized?0xa5u:1u));
    assert(time.scale==(initialized?&alternateScale:&g_AnimationTimeScale));
}
void CheckBox(const CameraVector &lower,const CameraVector &upper,float half,float z)
{
    assert(lower.x==-half && upper.x==half);
    assert(lower.y==400-half && upper.y==400+half);
    assert(lower.z==z-5 && upper.z==z+5);
}
void CheckSuccess(bool initialized,float z)
{
    assert(owner && g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(owner));
    assert(chains==2 && acquisitions==1 && loads==(changeSelection?1:0) && !logs && clears==2);
    assert(executions==(busyBinding?0:1) && !ownerFrees && !chainFrees && !marks);
    assert(reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch)->executedScripts==
        static_cast<unsigned int>(executions));
    assert(!g_SessionRetainedReferencesData && owner->data==configuration.bytes);
    assert(owner->file==reinterpret_cast<AnimationFileView *>(&file));
    ChainElement *elements[]={owner->updateChain,owner->drawChain};
    for(int i=0;i<2;++i)
    {
        ChainElement *e=elements[i]; assert(e==chainAllocations[i]);
        assert(e->callback==(i?SessionReferencesDrawCallback:SessionReferencesUpdateCallback));
        assert(e->context==owner && e->priority==(i?24:16));
        assert(e->flags==((0xa6a6a6a6u & ~3u)|1u));
        assert(!e->unknown0c && !e->auxiliaryCallback && e->link.element==e && !e->link.next);
        assert(e->link.previous==(i?&manager.drawHead.link:&manager.updateHead.link));
    }
    assert(owner->position.x==0 && owner->position.y==400 && owner->position.z==z);
    assert(owner->quantizedX==0 && owner->quantizedY==51200);
    SessionReferencesInitializationFields &f=*reinterpret_cast<SessionReferencesInitializationFields *>(owner);
    assert(f.axisSpeed0==258 && f.axisSpeed1==-255 && f.diagonalSpeed0==32 && f.diagonalSpeed1==0);
    int selection=ReferenceSettingsStorage.primarySelection;
    assert(Data().value04==g_SessionReferenceValue04[selection]);
    assert(Data().value08==g_SessionReferenceValue08[selection] && Data().value0c==g_SessionReferenceValue0c[selection]);
    assert(Data().powerUnit==100 && ReferenceSettingsStorage.powerLimit==100 && ReferenceSettingsStorage.step==100);
    assert(ReferenceSettingsStorage.score==0x5a5a5a5a && ReferenceSettingsStorage.adjustment==0x5a5a5a5a);
    assert(f.halfExtent0.x==Data().value04*0.5f && f.halfExtent0.y==f.halfExtent0.x && f.halfExtent0.z==5);
    assert(f.halfExtent1.x==Data().value0c*0.5f && f.halfExtent1.y==f.halfExtent1.x && f.halfExtent1.z==5);
    assert(f.halfExtent2.x==g_SessionReferenceExtent2[selection]*0.5f && f.halfExtent2.y==f.halfExtent2.x && f.halfExtent2.z==5);
    CheckBox(f.lower,f.upper,f.halfExtent0.x,z); CheckBox(f.lower1,f.upper1,f.halfExtent1.x,z);
    CheckBox(f.lower2,f.upper2,f.halfExtent2.x,z); CheckBox(f.retainedLower2,f.retainedUpper2,f.halfExtent2.x,z);
    CheckTimer(owner->timeC420,-2,-1,-1,initialized);
    CheckTimer(owner->contactTime,-1,0,0,initialized);
    CheckTimer(owner->graceTime,119,120,120,initialized);
    assert(owner->unknownc41c==0 && owner->unknownc3fc==30);
    assert(*reinterpret_cast<float *>(owner->emitters[0].unknown000+4)==1);
    if(busyBinding)
    {
        unsigned char zero[sizeof(SceneAnimationVmView)]={0};
        assert(!memcmp(&owner->primaryVm,zero,sizeof(zero)));
    }
    else assert(owner->primaryVm.file==&file && owner->primaryVm.scriptId==0 && owner->primaryVm.fileId==7);
}
void Dispose()
{
    initializing=false; delete owner; owner=0;
    assert(!g_SecondaryActorReferences && ownerFrees==1 && chainFrees==chains && marks==1);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(g_SessionRetainedReferencesData==configuration.bytes);
    g_SessionRetainedReferencesData=0; track=false;
}
}

void *__cdecl operator new(size_t size)
{
    if(track && size==sizeof(SessionReferencesLifetimePrefixView) && throwAllocation) throw std::bad_alloc();
    void *p=malloc(size); assert(p); memset(p,0xa6,size);
    if(track)
    {
        if(size==sizeof(SessionReferencesLifetimePrefixView)) { assert(!owner); owner=static_cast<SessionReferencesLifetimePrefixView *>(p); }
        else { assert(size==sizeof(ChainElement) && chains<2); chainAllocations[chains++]=p; }
    }
    return p;
}
void __cdecl operator delete(void *p)
{
    if(track && p)
    {
        if(p==owner) ++ownerFrees;
        else { assert(p==chainAllocations[0] || p==chainAllocations[1]); ++chainFrees; }
    }
    free(p);
}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index,const char *name)
{
    assert(this==g_RenderBatch && index==7 && name==g_SessionReferenceAnimationFiles[0]);
    assert(g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(owner));
    ++acquisitions; initializing=true;
    if(changeSelection) ReferenceSettingsStorage.primarySelection=2;
    return failAnimation?0:&file;
}
unsigned char *__stdcall LoadResourceFile(const char *name,unsigned int *size,int disk)
{
    assert(name==g_SessionReferenceConfigurationFiles[5] && !size && !disk);
    assert(!g_SessionRetainedReferencesData && !owner->data); ++loads;
    return failConfiguration?0:configuration.bytes;
}
const char *__cdecl AppendLog(LogBufferView *log,const char *format,...)
{
    assert(log==&g_RuntimeLog.buffer && format==g_SessionReferenceLoadError);
    assert(failAnimation || failConfiguration); ++logs; return format;
}
extern "C" void *__cdecl FixtureMemset(void *destination,int value,size_t size)
{
    if(initializing && destination==&owner->primaryVm && size==sizeof(SceneAnimationVmView))
    {
        assert(value==0 && clears<2 && owner->updateChain && owner->drawChain);
        if(clears) assert(owner->primaryVm.unknown498[4]==16 && owner->primaryVm.unknown498[5]==16);
        ++clears;
    }
    return memset(destination,value,size);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(vm==reinterpret_cast<AnimationVmView *>(&owner->primaryVm));
    assert(clears==2 && owner->primaryVm.file==&file && owner->primaryVm.instruction==script);
    assert(owner->primaryVm.time.previous==-1 && !owner->primaryVm.time.current);
    ++executions; return -77;
}
void __stdcall MarkMenuFileAnimations(RenderBatchView *renderer,AnimationFileView *document)
{
    assert(renderer==g_RenderBatch && document==owner->file && !g_SecondaryActorReferences); ++marks;
}
void __stdcall DestroyAnimationDocument(AnimationDocumentView *) { assert(false); }
int __fastcall SessionReferencesUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionReferencesDrawCallback(void *) { assert(false); return 0; }

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Setup(true,false);
    SessionReferencesLifetimePrefixView *created=CreateSessionReferences();
    assert(created==owner); CheckSuccess(false,0); Dispose();
    Setup(false,false); changeSelection=true; created=CreateSessionReferences();
    assert(created==owner); CheckSuccess(false,0); Dispose();
    Setup(true,true); new SessionReferencesLifetimePrefixView;
    owner->position.z=7; owner->secondaryVm.id=0x12345678;
    StageTimerView *times[]={&owner->timeC420,&owner->contactTime,&owner->graceTime};
    for(int i=0;i<3;++i) { times[i]->flags=0xa5; times[i]->scale=&alternateScale; }
    assert(owner->Initialize()==0); CheckSuccess(true,7);
    assert(owner->secondaryVm.id==0x12345678); Dispose();
    Setup(true,false); failAnimation=true; assert(!CreateSessionReferences());
    assert(acquisitions==1 && logs==1 && !loads && !chains && !clears && ownerFrees==1 && marks==1);
    assert(!g_SecondaryActorReferences && !g_SessionRetainedReferencesData); track=false;
    Setup(false,false); changeSelection=failConfiguration=true; assert(!CreateSessionReferences());
    assert(acquisitions==1 && loads==1 && logs==1 && !chains && !clears && ownerFrees==1 && marks==1);
    assert(!g_SecondaryActorReferences && !g_SessionRetainedReferencesData); track=false;
    Setup(false,false); throwAllocation=true;
    bool caught=false; try { CreateSessionReferences(); } catch(const std::bad_alloc &) { caught=true; }
    assert(caught && !owner && !ownerFrees && !acquisitions && !g_SecondaryActorReferences); track=false;
    puts("session references initialization and factory source examples passed");
    return 0;
}
