#include "StageSceneScript.hpp"
#include <assert.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include <string.h>

// The interpreter writes the existing runtime's +9c0 word, beyond its public prefix.
struct ScriptTestRuntime { MainRuntimeView runtime; unsigned char tail[0x9c4-sizeof(MainRuntimeView)]; };
ScriptTestRuntime g_ScriptTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_ScriptTestRuntime@@3UScriptTestRuntime@@A")
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1.0f;
namespace
{
StageSceneStorageView *stage;
StageScriptMachineView *state;
unsigned char stream[2048],anmCommand[16];
int used,executed,meshCalls,meshRows,meshColumns;
SceneAnimationFileView file;
unsigned char *anmScripts[2];
StageScriptInstruction *Emit(int frame,short opcode,int count)
{
    StageScriptInstruction *command=reinterpret_cast<StageScriptInstruction *>(stream+used);
    command->frame=frame;command->opcode=opcode;command->byteSize=static_cast<short>(8+4*count);
    used+=command->byteSize;return command;
}
void Near(float value,float expected){assert(fabs(value-expected)<0.0002f);}
void Reset()
{
    if(stage->bindings){stage->bindings->~VmBindingBlockView();operator delete(stage->bindings);}
    memset(stage,0,sizeof(*stage));memset(stream,0,sizeof(stream));memset(&file,0,sizeof(file));
    memset(&g_ScriptTestRuntime,0,sizeof(g_ScriptTestRuntime));
    state=reinterpret_cast<StageScriptMachineView *>(stage);
    state->scriptTime.scale=&g_AnimationTimeScale;
    state->oscillatorTime.scale=&g_AnimationTimeScale;
    stage->scriptBase=stream;state->instruction=reinterpret_cast<StageScriptInstruction *>(stream);
    used=executed=meshCalls=0;g_AnimationTimeScale=1.0f;
}
void Execute(){assert(ExecuteStageSceneScript(stage)==0);}
void Scheduling()
{
    Reset();Emit(1,0,0);Execute();assert(state->scriptTime.current==1);
    Execute();assert(state->scriptTime.current==1 && state->instruction->opcode==0);
    Reset();stage->camera.position.x=10;
    StageScriptInstruction *position=Emit(0,2,3);position->args.values[0]=3;position->args.values[1]=4;position->args.values[2]=5;
    Emit(0,15,0);Emit(0,16,0);Emit(0,30,0);Emit(0,0,0);Execute();
    assert(stage->camera.position.x==3 && StageCamera(stage).updateOffset.x==-7);
    assert(StageCamera(stage).updateOffset.y==4 && StageCamera(stage).updateOffset.z==5 && state->scriptTime.current==0);
    Reset();StageScriptInstruction *jump=Emit(0,1,2);jump->args.words[1]=7;
    StageScriptInstruction *skipped=Emit(0,7,1);skipped->args.values[0]=99;
    jump->args.words[0]=used;StageScriptInstruction *fov=Emit(7,7,1);fov->args.values[0]=0.5f;
    Emit(8,0,0);Execute();assert(state->scriptTime.current==8 && state->scriptTime.previous==7);
    assert(reinterpret_cast<StageCameraVectorsView *>(&stage->camera)->fieldOfView==0.5f);
    // A signed negative instruction stride returns to a future command safely.
    Reset();StageScriptInstruction commands[2];memset(commands,0,sizeof(commands));
    commands[0].frame=10;commands[1].opcode=7;commands[1].byteSize=-static_cast<short>(sizeof(commands[0]));
    commands[1].args.values[0]=0.75f;state->instruction=commands+1;Execute();assert(state->instruction==commands && state->scriptTime.current==1);
    Reset();g_AnimationTimeScale=0.5f;Emit(10,0,0);Execute();assert(state->scriptTime.current==0 && state->scriptTime.fraction==0.5f);
    Execute();assert(state->scriptTime.current==1);
}
void CameraAndTweens()
{
    Reset();StageScriptInstruction *c=Emit(0,4,3);c->args.values[0]=2;c->args.values[1]=4;c->args.values[2]=6;
    c=Emit(0,6,3);c->args.values[1]=1;
    c=Emit(0,8,3);c->args.words[0]=0x80402010;c->args.values[1]=30;c->args.values[2]=1800;
    Emit(0,0,0);Execute();
    StageFogView &fog=*reinterpret_cast<StageFogView *>(&StageCamera(stage).fogStart);
    assert(stage->camera.targetOffset.y==4 && stage->camera.up.y==1 && fog.packed==0x80402010);
    assert(fog.channels[0]==16 && fog.channels[1]==32 && fog.channels[2]==64 && fog.channels[3]==128);
    assert(fog.start==30 && fog.end==1800);
    // All three vector tweens run while opcode zero holds the script clock.
    Reset();const int opcodes[]={3,5,18};
    for(int i=0;i<3;++i){c=Emit(0,static_cast<short>(opcodes[i]),5);c->args.words[0]=2;c->args.words[1]=0;c->args.values[2]=10+i;}
    c=Emit(0,9,5);c->args.words[0]=2;c->args.words[1]=0;c->args.words[2]=0x80402010;c->args.values[3]=20;c->args.values[4]=40;
    Emit(0,0,0);Execute();assert(state->scriptTime.current==0);
    assert(stage->camera.position.x==5 && stage->camera.targetOffset.x==5.5f && stage->camera.up.x==6);
    assert(fog.start==10 && fog.end==20 && state->upTween.time.current==1);
    Execute();assert(stage->camera.position.x==10 && stage->camera.up.x==12 && !state->upTween.duration && fog.packed==0x80402010);
    // Hermite endpoints and control vectors remain distinct in both channels.
    Reset();for(int i=0;i<2;++i){c=Emit(0,static_cast<short>(10+i),11);c->args.words[0]=2;
        for(int j=2;j<11;++j)c->args.values[j]=static_cast<float>(j);}
    Emit(0,0,0);Execute();assert(state->positionTween.mode==8 && state->targetTween.mode==8);
    assert(state->positionTween.control1.x==2 && state->positionTween.target.x==5 && state->positionTween.control2.z==10);
    Execute();assert(stage->camera.position.x==5 && stage->camera.targetOffset.z==7);
}
void Oscillators()
{
    Reset();stage->camera.up.x=0.3f;stage->camera.up.y=0.8f;stage->camera.eyeOffset.x=7;
    StageScriptInstruction *c=Emit(0,12,1);c->args.words[0]=0;Emit(0,0,0);Execute();
    assert(stage->camera.eyeOffset.x==0 && stage->camera.up.x==0.3f && stage->camera.up.y==0.8f);
    const int modes[]={1,2,5,6,7};const int frames[]={256,512,512,256,128};
    const float expectedX[]={100,50,-70,50,15};const float expectedUp[]={0.2f,-0.05f,0.1f,0.1f,0.01f};
    for(int i=0;i<5;++i)
    {
        Reset();Emit(0,0,0);state->oscillator=static_cast<unsigned char>(modes[i]);
        state->oscillatorTime.current=frames[i];state->oscillatorTime.fraction=static_cast<float>(frames[i]);
        stage->camera.eyeOffset.y=9;stage->camera.up.y=0.8f;Execute();
        Near(stage->camera.eyeOffset.x,expectedX[i]);Near(stage->camera.up.x,expectedUp[i]);
        assert(stage->camera.eyeOffset.y==9 && stage->camera.up.y==0.8f && state->oscillatorTime.current==frames[i]+1);
        if(modes[i]==2 || modes[i]==5)Near(stage->camera.eyeOffset.z,0);
    }
    Reset();Emit(0,0,0);state->oscillator=7;state->oscillatorTime.current=511;state->oscillatorTime.fraction=511;
    Execute();assert(state->oscillatorTime.current==0 && state->oscillatorTime.fraction==0 && state->oscillatorTime.previous==-1);
    state->oscillator=3;Execute();assert(state->oscillatorTime.current==0);
}
void VmAndMesh()
{
    Reset();StageScriptInstruction *c=Emit(0,13,1);c->args.words[0]=0x12345678;
    c=Emit(0,14,2);c->args.words[0]=3;c->args.words[1]=-1;stage->scriptVms[3].flags.value=0xff;
    Emit(0,0,0);Execute();assert(stage->scriptVms[3].flags.value==0xfe);
    assert(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x9c0)==0x12345678);
    Reset();file.index=6;file.scripts=anmScripts;anmScripts[1]=anmCommand;stage->animation=&file;
    c=Emit(0,14,2);c->args.words[0]=2;c->args.words[1]=1;Emit(0,0,0);Execute();
    assert(executed==1 && stage->scriptVms[2].scriptId==1 && stage->scriptVms[2].fileId==6);
    assert(stage->scriptVms[2].instruction==anmCommand);
    for(int mode=1;mode<=2;++mode)
    {
        Reset();c=Emit(0,17,1);c->args.words[0]=mode;Emit(0,0,0);Execute();
        assert(meshCalls==1 && meshRows==17 && meshColumns==(mode==1?7:17) && stage->bindings);
        assert(StageDistortion(stage).minimumRadius==112 && StageDistortion(stage).radius==192 && StageDistortion(stage).unknown35e8==0xffffffff);
        assert(StageDistortion(stage).phaseX==0 && StageDistortion(stage).phaseY==0 && StageDistortion(stage).mode==mode);
        // Re-execute after real binding-block destruction and deletion.
        state->instruction=reinterpret_cast<StageScriptInstruction *>(stream);Execute();assert(meshCalls==2);
    }
}
}
// Unrecovered ANM execution and mesh construction are explicit test services.
int __stdcall ExecuteAnimationVm(AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    assert(vm==stage->scriptVms+2 && vm->instruction==anmCommand);
    // The maintained binding owner performs a second reset before this call.
    assert(reinterpret_cast<unsigned char *>(vm)[0x49c]==0 && reinterpret_cast<unsigned char *>(vm)[0x49d]==0);
    ++executed;return 0;
}
StageScriptMesh::StageScriptMesh(int rows,int columns)
{++meshCalls;meshRows=rows;meshColumns=columns;memset(static_cast<StageMeshView *>(this),0,sizeof(StageMeshView));}
int main()
{
    stage=static_cast<StageSceneStorageView *>(calloc(1,sizeof(*stage)));assert(stage);
    g_RenderBatch=static_cast<RenderBatchView *>(calloc(1,sizeof(SceneVmRegistryView)));assert(g_RenderBatch);
    Scheduling();CameraAndTweens();Oscillators();VmAndMesh();Reset();free(stage);free(g_RenderBatch);return 0;
}
