#include "SessionHostEvents.hpp"
#include "SessionLowerCleanup.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationVmFlagBit.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
void *g_SessionOwner43e4;
float g_AnimationTimeScale=1;
extern "C" { SessionSettingValueFieldsView FixtureSettingsStorage; }

namespace
{
RenderBatchView *renderer,*otherRenderer;
SessionHostStorageView *host,*otherHost;
AsciiSceneView *ascii,*otherAscii;
SceneAnimationVmView oldVms[14];
SceneAnimationFileView firstFile,secondFile;
AnimationChunkHeaderView header;
AnimationSpriteView sprites[264];
unsigned char scriptByte,*scripts[128];
int calls,hook,expectedScript,enters,leaves;
AnimationDocumentView *createdFiles[16];
int createdScripts[16];
SceneVmRegistryView *Registry(RenderBatchView *r)
{return reinterpret_cast<SceneVmRegistryView *>(r);}
SceneAnimationVmView *Vm(unsigned int id)
{return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id)));}
SessionHostEventFieldsView *Fields()
{return reinterpret_cast<SessionHostEventFieldsView *>(host);}
void Reset()
{
    memset(renderer,0,0x88ed54);memset(otherRenderer,0,0x88ed54);
    memset(host,0,sizeof(*host));memset(otherHost,0,sizeof(*otherHost));
    memset(ascii,0,sizeof(*ascii));memset(otherAscii,0,sizeof(*otherAscii));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    g_RenderBatch=renderer;g_AsciiScene=ascii;g_SessionOwner43e4=host;
    calls=hook=enters=leaves=0;
    ascii->transitionFile=&firstFile;otherAscii->transitionFile=&secondFile;
    host->attachedFile=&firstFile;
    for(int i=0;i<14;++i)
    {
        memset(&oldVms[i],0,sizeof(oldVms[i]));oldVms[i].id=i+1;
        oldVms[i].updateNode.vm=&oldVms[i];
        oldVms[i].updateNode.next=i==13 ? 0 : &oldVms[i+1].updateNode;
        oldVms[i].updateNode.previous=i==0 ? 0 : &oldVms[i-1].updateNode;
    }
    Registry(renderer)->first=&oldVms[0].updateNode;
    Registry(renderer)->firstTail=&oldVms[13].updateNode;
    Registry(renderer)->nextId=100;
    Registry(otherRenderer)->nextId=1000;
    for(int j=0;j<10;++j)host->animationIds[j]=j+1;
    host->transitionIds[0]=11;host->transitionIds[1]=12;
    Fields()->effectId=14;Fields()->effectActive=0x77;
    memset(&FixtureSettingsStorage,0,sizeof(FixtureSettingsStorage));
    FixtureSettingsStorage.current=95;FixtureSettingsStorage.limit=100;FixtureSettingsStorage.step=10;
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&FixtureSettingsStorage);
}
void CheckDigits(int value)
{
    Reset();DispatchSessionHostEvent(host,0,value);
    int divisor=10000000,significant=0;
    for(int i=0;i<8;++i)
    {
        int digit=value/divisor%10;
        if(digit)significant=1;
        SceneAnimationVmView *vm=Vm(host->animationIds[i]);assert(vm);
        assert(vm->scriptId==i+5 && vm->spriteId==digit+0xf3 && vm->layer==0x17);
        assert(vm->file==&firstFile && (vm->flags.value&2)==(significant ? 2u : 0u));
        assert((vm->flags.value&~2u)==4 && vm->width==sprites[digit+0xf3].width);
        divisor/=10;
    }
    const int thresholds[2]={1000000,1000};
    for(int k=0;k<2;++k)
    {
        if(value>=thresholds[k])
        {
            SceneAnimationVmView *vm=Vm(host->animationIds[8+k]);assert(vm);
            assert(vm->scriptId==13+k && vm->spriteId==0x101);
        }
        else assert(!host->animationIds[8+k]);
    }
    for(int j=0;j<11;++j)assert(oldVms[j].flags.value==0x10000000);
    assert(!oldVms[11].flags.value && !oldVms[13].flags.value); // Other transition/effect untouched.
    assert(Fields()->effectActive==1 && Vm(Fields()->effectId)->scriptId==0x4e);
    assert(Vm(host->transitionIds[0])->scriptId==0x2b);
    assert(calls==10+(value>=1000000)+(value>=1000));
}
}

// Explicit VM-interpreter boundary. Actual pool allocation, script binding,
// publication, lookup, sprite binding and flag propagation remain linked code.
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(raw);
    assert(calls<16 && !vm->id && vm->layer==0x17);
    createdFiles[calls]=vm->file;createdScripts[calls]=vm->scriptId;++calls;
    if(vm->scriptId==0x4e)assert(Fields()->effectActive==1);
    if(hook==1 && calls==1)
    {
        assert(vm->scriptId==0x2b && !host->transitionIds[0] && vm->file==&firstFile);
        host->transitionIds[0]=999;
        host->attachedFile=&secondFile;g_AsciiScene=otherAscii;
        g_SessionOwner43e4=otherHost;g_RenderBatch=otherRenderer;
    }
    if(hook==2)
    {
        assert(vm->scriptId==0x2d && !host->transitionIds[1]);
        assert(FixtureSettingsStorage.current==100);
        FixtureSettingsStorage.current=37;FixtureSettingsStorage.step=100;
        host->transitionIds[1]=999;g_SessionOwner43e4=otherHost;
    }
    if(hook==3 && calls==1)
    {
        assert(vm->scriptId==0x2c && !host->transitionIds[0]);
        host->attachedFile=&secondFile;g_SessionOwner43e4=otherHost;
    }
    return 0;
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{assert(section==&g_MainRuntime.criticalSections[9]);++enters;}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{assert(section==&g_MainRuntime.criticalSections[9]);++leaves;}

int main()
{
    // Physical fixture allocations avoid claiming native host/ASCII constructors.
    renderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    otherRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    host=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*host)));
    otherHost=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*otherHost)));
    ascii=static_cast<AsciiSceneView *>(calloc(1,sizeof(*ascii)));
    otherAscii=static_cast<AsciiSceneView *>(calloc(1,sizeof(*otherAscii)));
    assert(renderer && otherRenderer && host && otherHost && ascii && otherAscii);
    memset(&firstFile,0,sizeof(firstFile));memset(&secondFile,0,sizeof(secondFile));
    for(int i=0;i<128;++i)scripts[i]=&scriptByte;
    for(int j=0;j<264;++j)
    {
        sprites[j].width=static_cast<float>(j+1);sprites[j].height=16;
        sprites[j].textureWidth=sprites[j].textureHeight=256;
        sprites[j].scaleX=sprites[j].scaleY=1;
    }
    firstFile.data=secondFile.data=&header;firstFile.scripts=secondFile.scripts=scripts;
    firstFile.sprites=secondFile.sprites=sprites;
    CheckDigits(0);CheckDigits(7);CheckDigits(999);CheckDigits(1000);
    CheckDigits(999999);CheckDigits(1000000);CheckDigits(12345678);

    Reset();hook=1;g_MainRuntime.flags=0x8000;
    DispatchSessionHostEvent(host,0,1000);
    assert(g_SessionOwner43e4==otherHost && !otherHost->transitionIds[0]);
    assert(g_RenderBatch==otherRenderer && g_AsciiScene==otherAscii);
    assert(createdFiles[0]==&firstFile && createdFiles[calls-1]==&secondFile);
    assert(Vm(host->transitionIds[0])->file==&firstFile);
    for(int d=0;d<8;++d)
    {
        SceneAnimationVmView *vm=Vm(host->animationIds[d]);assert(vm);
        assert(vm->file==&secondFile && vm->spriteId>=0xf3 && vm->spriteId<=0xfc);
    }
    assert(oldVms[10].flags.value==0x10000000 && !oldVms[0].flags.value);
    assert(enters==calls && leaves==calls && !g_MainRuntime.criticalDepth[9]);

    Reset();hook=2;
    assert(!AdjustSessionSettingValue(&g_SessionSettings,10));
    assert(calls==1 && oldVms[11].flags.value==0x10000000);
    assert(Vm(host->transitionIds[1])->scriptId==0x2d && host->transitionIds[1]!=999);
    assert(g_SessionOwner43e4==otherHost && !otherHost->transitionIds[1]);
    assert(FixtureSettingsStorage.current==37 && FixtureSettingsStorage.step==100);

    Reset();hook=3;DispatchSessionHostEvent(host,1,-99);
    assert(calls==2 && createdScripts[0]==0x2c && createdScripts[1]==0x4e);
    assert(createdFiles[0]==&firstFile && createdFiles[1]==&secondFile);
    assert(oldVms[10].flags.value==0x10000000 && !oldVms[13].flags.value);
    assert(Vm(Fields()->effectId)->file==&secondFile);
    for(int code=2;code<=4;++code)
    {
        Reset();DispatchSessionHostEvent(host,code,0x7777);
        assert(calls==1 && createdScripts[0]==0x2b+code);
        assert(oldVms[11].flags.value==0x10000000 && !oldVms[10].flags.value);
        assert(Fields()->effectActive==0x77 && Fields()->effectId==14);
    }
    Reset();DispatchSessionHostEvent(host,6,-1);
    assert(calls==1 && createdScripts[0]==0x30 && oldVms[10].flags.value==0x10000000);
    Reset();unsigned char snapshot[sizeof(*host)];memcpy(snapshot,host,sizeof(*host));
    DispatchSessionHostEvent(host,5,0x7777);
    assert(!calls && !memcmp(snapshot,host,sizeof(*host)) && Registry(renderer)->nextId==100);

    Reset();unsigned int id=1;
    AnimationBindingNodeView related[2];
    related[0].vm=reinterpret_cast<AnimationBindingVmView *>(&oldVms[1]);related[0].next=&related[1];
    related[1].vm=reinterpret_cast<AnimationBindingVmView *>(&oldVms[2]);related[1].next=0;
    AnimationBindingVmView *parent=reinterpret_cast<AnimationBindingVmView *>(&oldVms[0]);
    parent->related=related;parent->flags=0x10000040;
    oldVms[1].flags.value=oldVms[2].flags.value=0x80;
    SetSecondaryAnimationFlagBit1(&id);
    assert(id==1 && parent->flags==0x10000042 && oldVms[1].flags.value==0x82 && oldVms[2].flags.value==0x82);
    parent->marker018=reinterpret_cast<void *>(1);ClearSecondaryAnimationFlagBit1(&id);
    assert(parent->flags==0x10000040 && oldVms[1].flags.value==0x82);
    parent->marker018=0;ClearSecondaryAnimationFlagBit1(&id);
    assert(oldVms[1].flags.value==0x80 && oldVms[2].flags.value==0x80);
    id=99999;SetSecondaryAnimationFlagBit1(&id);ClearSecondaryAnimationFlagBit1(&id);assert(id==99999);
    id=0;SetSecondaryAnimationFlagBit1(&id);ClearSecondaryAnimationFlagBit1(&id);assert(!id);
    free(host);free(otherHost);free(ascii);free(otherAscii);free(renderer);free(otherRenderer);
    return 0;
}
