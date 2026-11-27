#include "SecondaryActorServices.hpp"
#include "AnimationVmExecutionState.hpp"
#include "StageSceneObjects.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
StageDistortionGateView *g_StageDistortionGate;
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

namespace
{
typedef AnimationVmExecutionView Vm;
SceneVmRegistryView *originalRegistry,*replacementRegistry;
unsigned int hookCalls;
float retainedScale=0.5f;
void __fastcall EventInput(AnimationEventVmView *,int) { abort(); }
struct HookVm : Vm
{
    int InspectRebind()
    {
        assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(originalRegistry));
        assert(time.previous==-1 && time.current==0 && time.fraction==0 && time.scale==&retainedScale);
        assert(scriptId==1 && flags==6 && color.value==0xffffffffu);
        assert(position.x==31 && offset.y==42 && integers[0]==71);
        ++hookCalls;
        g_RenderBatch=reinterpret_cast<RenderBatchView *>(replacementRegistry);
        return 1;
    }
};
AnimationVmExecutionHook Hook()
{
    int (HookVm::*member)()=&HookVm::InspectRebind;
    typedef char MemberSize[(sizeof(member)==sizeof(AnimationVmExecutionHook))?1:-1];
    AnimationVmExecutionHook out;memcpy(&out,&member,sizeof(out));return out;
}
void Distortion()
{
    unsigned int input[0xc0/4];memset(input,0xa5,sizeof(input));
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(input);
    const unsigned int flags[]={0,1,0x20,0x21,0xa1,0xff};
    for(unsigned int i=0;i<sizeof(flags)/sizeof(flags[0]);++i)
    {
        input[0x7c/4]=0xa5a50000|flags[i];unsigned int copy[0xc0/4];memcpy(copy,input,sizeof(copy));
        assert(SecondaryActorDistortionStatus()==((flags[i]&0x21)==0x21));
        assert(memcmp(copy,input,sizeof(copy))==0);
    }
    g_StageDistortionGate=0;
}
void Position(Vm &first,Vm &second)
{
    first.offset.x=1;first.offset.y=2;first.offset.z=3;
    second.offset.x=41;second.offset.y=42;second.offset.z=43;
    unsigned int id=first.id;CameraVector p={1.5f,2.5f,3.5f};
    PositionSecondaryAnimationById(&id,&p);
    assert(first.offset.x==225.5f && first.offset.y==18.5f && first.offset.z==3.5f && id==first.id);
    assert(second.offset.x==41 && second.offset.y==42 && second.offset.z==43);
    p.x=-224;p.y=-16;p.z=-2;id=second.id;
    PositionSecondaryAnimationById(&id,&p);
    assert(second.offset.x==0 && second.offset.y==0 && second.offset.z==-2);
    PositionSecondaryAnimationById(&id,&second.offset);
    assert(second.offset.x==224 && second.offset.y==16 && second.offset.z==-2);
    id=99;PositionSecondaryAnimationById(&id,0);assert(id==99);
    RenderBatchView *saved=g_RenderBatch;g_RenderBatch=0;id=0;
    PositionSecondaryAnimationById(&id,0);assert(id==0);g_RenderBatch=saved;
}
void Rebinding(Vm &vm,SceneAnimationFileView &file)
{
    SceneAnimationVmView *scene=reinterpret_cast<SceneAnimationVmView *>(&vm);
    memset(&vm,0,sizeof(vm));vm.id=7;vm.file=&file;vm.scale.x=3;vm.scale.y=5;
    vm.flags=0x12000400;vm.flags2=0x100;vm.position.x=31;vm.offset.y=42;vm.integers[0]=71;
    vm.eventCallback=EventInput; // Preserved, never invoked.
    vm.unknown4b0=0xfacecafe;
    scene->tween0.duration=10;scene->tween1.duration=11;scene->tween2.duration=12;scene->tween3.duration=13;
    scene->tween4.duration=14;scene->tween5.duration=15;scene->tween6.duration=16;scene->tween7.duration=17;
    scene->tween8.duration=18;scene->tween9.duration=19;
    unsigned int before=originalRegistry->executedScripts,id=vm.id;
    RebindSecondaryAnimation(&id,1);
    assert(id==7 && originalRegistry->executedScripts==before+1);
    assert(vm.scriptId==1 && vm.fileId==0x3456 && vm.file==&file && vm.scriptStart==file.scripts[1] && !vm.instruction);
    assert(vm.scale.x==-3 && vm.scale.y==5 && vm.flags==0x12000006 && vm.flags2==0x100);
    assert(vm.color.value==0xffffffffu && vm.position.x==31 && vm.offset.y==42 && vm.integers[0]==71);
    assert(vm.time.previous==-1 && vm.time.current==0 && vm.time.fraction==0 && vm.time.flags==1 && vm.time.scale==&g_AnimationTimeScale);
    assert(!scene->tween0.duration && !scene->tween1.duration && !scene->tween2.duration && !scene->tween3.duration);
    assert(!scene->tween4.duration && !scene->tween5.duration && !scene->tween6.duration && !scene->tween7.duration);
    assert(scene->tween8.duration==18 && scene->tween9.duration==19 && vm.unknown4b0==0xfacecafe);
    assert(vm.eventCallback==EventInput);
    // Missing/busy script preserves every byte rather than clearing the VM.
    unsigned char copy[sizeof(vm)];memcpy(copy,&vm,sizeof(vm));before=originalRegistry->executedScripts;
    RebindSecondaryAnimation(&id,0);assert(memcmp(copy,&vm,sizeof(vm))==0);
    file.busy=1;RebindSecondaryAnimation(&id,1);assert(memcmp(copy,&vm,sizeof(vm))==0);file.busy=0;
    assert(originalRegistry->executedScripts==before);
    id=99;RebindSecondaryAnimation(&id,1);assert(id==99 && memcmp(copy,&vm,sizeof(vm))==0);
    // Rebinding an already negative scale without the mirror bit does not flip it again.
    id=vm.id;RebindSecondaryAnimation(&id,1);assert(vm.scale.x==-3 && vm.flags==0x12000006);
}
void ReloadRenderer(Vm &vm,SceneAnimationFileView &file,AnimationVmInstruction &future)
{
    memset(&vm,0,sizeof(vm));vm.id=7;vm.file=&file;vm.scale.x=vm.scale.y=1;
    vm.time.flags=1;vm.time.scale=&retainedScale;vm.position.x=31;vm.offset.y=42;vm.integers[0]=71;
    vm.executionHook=Hook();file.scripts[1]=reinterpret_cast<unsigned char *>(&future);
    unsigned int oldCount=originalRegistry->executedScripts,newCount=replacementRegistry->executedScripts,id=vm.id;
    RebindSecondaryAnimation(&id,1);
    assert(hookCalls==1 && vm.executionHook==Hook());
    assert(originalRegistry->executedScripts==oldCount && replacementRegistry->executedScripts==newCount+1);
    assert(vm.time.scale==&retainedScale && vm.instruction==&future && g_RenderBatch==reinterpret_cast<RenderBatchView *>(replacementRegistry));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(originalRegistry);
}
}
int main()
{
    Distortion();
    originalRegistry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(SceneVmRegistryView)));
    replacementRegistry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(SceneVmRegistryView)));
    assert(originalRegistry && replacementRegistry);g_RenderBatch=reinterpret_cast<RenderBatchView *>(originalRegistry);
    Vm first,duplicate,second;memset(&first,0,sizeof(first));memset(&duplicate,0,sizeof(duplicate));memset(&second,0,sizeof(second));
    first.id=duplicate.id=7;second.id=0x80000001;
    SceneVmNodeView a={reinterpret_cast<SceneAnimationVmView *>(&first),0,0};
    SceneVmNodeView b={reinterpret_cast<SceneAnimationVmView *>(&duplicate),0,0};
    SceneVmNodeView c={reinterpret_cast<SceneAnimationVmView *>(&second),0,0};b.next=&c;
    originalRegistry->first=&a;originalRegistry->second=&b;
    Position(first,second);assert(duplicate.offset.x==0 && duplicate.offset.y==0 && duplicate.offset.z==0);
    SceneAnimationFileView file;memset(&file,0,sizeof(file));file.index=0x123456;
    AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0},future={0,sizeof(AnimationVmInstruction),100,0};
    unsigned char *scripts[]={0,reinterpret_cast<unsigned char *>(&halt)};file.scripts=scripts;
    Rebinding(first,file);ReloadRenderer(first,file,future);
    assert(g_AnimationTimeScale==1.0f);free(originalRegistry);free(replacementRegistry);g_RenderBatch=0;
    return 0;
}
