#include "StageSceneMeshConstruction.hpp"
#include "StageSceneAlternateMeshRow.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1.0f;
namespace
{
SceneAnimationVmView *pool;
int used,executed;
SceneAnimationFileView file;
unsigned char command[8],*scripts[0x53];
void Clear()
{
    for(int i=0;i<used;++i)free(pool[i].generatedVertices);
    memset(pool,0,64*sizeof(*pool));memset(g_RenderBatch,0,sizeof(SceneVmRegistryView));
    memset(&file,0,sizeof(file));memset(scripts,0,sizeof(scripts));
    used=executed=0;scripts[0x51]=scripts[0x52]=command;file.scripts=scripts;file.index=2;
    StageMeshRuntime().animationFile=&file;StageMeshRuntime().enabled=1;
    g_MainRuntime.flags=0x8000;
}
void Release(StageMeshView *mesh)
{ reinterpret_cast<VmBindingBlockView *>(mesh)->~VmBindingBlockView(); }
void Rows()
{
    Clear();AnimationVmId id=CreateStageMeshRow(2);
    assert(id.value==1 && used==1 && executed==1 && file.unknown130==1);
    StageMeshVmView &smallRow=StageMeshVm(pool);
    assert(smallRow.vertices && smallRow.flags==0xe07fffffu && smallRow.pointCount==12345);
    assert(!g_MainRuntime.criticalDepth[9]);
    id=CreateStageMeshRow(3);assert(id.value==2 && executed==2);
    StageMeshVmView &large=StageMeshVm(pool+1);
    assert(large.vertices && large.flags==0xe67fffffu && large.pointCount==3);
    for(int i=0;i<6;++i)assert(large.vertices[i].z==0 && large.vertices[i].rhw==1 && large.vertices[i].color==0xffffffff);
    assert(FindAnimationVmById(g_RenderBatch,id)==reinterpret_cast<AnimationVmView *>(pool+1));
}
void AlternateRows()
{
    Clear();
    const int columns[]={1,2,3,7};
    for(int r=0;r<4;++r)
    {
        AnimationVmId id=CreateAlternateStageMeshRow(columns[r]);
        assert(id.value==static_cast<unsigned int>(r+1) && used==r+1 && executed==r+1);
        StageMeshVmView &row=StageMeshVm(pool+r);
        assert(row.vertices && row.pointCount==columns[r]);
        assert(row.flags==(columns[r]>2?0xe67fffffu:0xe07fffffu));
        assert(pool[r].scriptId==0x52 && pool[r].layer==0x1d);
        assert(FindAnimationVmById(g_RenderBatch,id)==reinterpret_cast<AnimationVmView *>(pool+r));
        if(columns[r]>2)for(int i=0;i<2*columns[r];++i)
            assert(row.vertices[i].z==0 && row.vertices[i].rhw==1 && row.vertices[i].color==0xffffffff);
    }
    assert(file.unknown130==4 && !g_MainRuntime.criticalDepth[9]);
}
void ConstructionAndPublication()
{
    Clear();StageMeshRuntime().enabled=0;
    StageScriptMesh disabled(17,7);
    assert(!disabled.rows && !disabled.columns && !disabled.ids && !disabled.rowVms && !disabled.vertices && !disabled.positions && !used);
    Release(&disabled);
    StageMeshRuntime().enabled=1;
    StageScriptMesh single(1,3);assert(single.rows==1 && single.columns==3 && !used);
    assert(single.ids && single.rowVms && single.vertices && single.positions);Release(&single);
    StageScriptMesh mesh(3,3);assert(used==2 && executed==2 && mesh.rows==3 && mesh.columns==3);
    assert(mesh.ids[0]==1 && mesh.ids[1]==2 && mesh.rowVms[0]==pool && mesh.rowVms[1]==pool+1);
    for(int i=0;i<2;++i)
    {
        StageMeshVmView &vm=StageMeshVm(pool+i);
        assert(vm.callback==StageMeshVmCallback && vm.mesh==&mesh && vm.flags==0xe67fff1fu);
    }
    for(int i=0;i<9;++i)
    {
        RenderVertex &v=mesh.vertices[i];v.x=static_cast<float>(i);v.y=100+i;v.z=200+i;
        v.rhw=300+i;v.color=0x80000000u+i;v.u=400+i;v.v=500+i;
    }
    // A callback on one row republishes every adjacent-row strip in the mesh.
    assert(StageMeshVm(pool).callback(pool)==0);
    for(int r=0;r<2;++r)for(int c=0;c<3;++c)
    {
        RenderVertex *strip=StageMeshVm(pool+r).vertices;
        assert(memcmp(strip+c*2,mesh.vertices+r*3+c,sizeof(RenderVertex))==0);
        assert(memcmp(strip+c*2+1,mesh.vertices+(r+1)*3+c,sizeof(RenderVertex))==0);
    }
    ResetStageMesh(&mesh,-192,0,384,128);
    assert(mesh.positions[0].x==32 && mesh.positions[0].y==16 && mesh.positions[8].x==416 && mesh.positions[8].y==144);
    assert(StageMeshVm(pool+1).vertices[5].x==416 && StageMeshVm(pool+1).vertices[5].y==144);
    Release(&mesh);assert((pool[0].flags.value&0x10000000) && (pool[1].flags.value&0x10000000));
}
void ScriptIntegration()
{
    Clear();StageSceneStorageView *stage=static_cast<StageSceneStorageView *>(calloc(1,sizeof(*stage)));assert(stage);
    StageScriptMachineView &state=*reinterpret_cast<StageScriptMachineView *>(stage);
    StageScriptInstruction stream[2];memset(stream,0,sizeof(stream));
    stream[0].opcode=17;stream[0].byteSize=sizeof(stream[0]);stream[0].args.words[0]=1;
    state.instruction=stream;assert(ExecuteStageSceneScript(stage)==0 && used==16 && executed==16);
    StageMeshView *mesh=StageMesh(stage);assert(mesh->rows==17 && mesh->columns==7);
    ResetStageMesh(mesh,-192,0,384,128);assert(StageMeshVm(pool+15).callback(pool+15)==0);
    assert(mesh->positions[118].x==416 && fabs(mesh->positions[118].y-144)<0.0001f);
    state.instruction=stream;stream[0].args.words[0]=2;
    assert(ExecuteStageSceneScript(stage)==0 && used==32 && executed==32);
    mesh=StageMesh(stage);assert(mesh->rows==17 && mesh->columns==17);
    for(int i=0;i<16;++i)assert(pool[i].flags.value&0x10000000);
    assert(StageDistortion(stage).minimumRadius==112 && StageDistortion(stage).radius==192 && StageDistortion(stage).mode==2);
    stage->bindings->~VmBindingBlockView();operator delete(stage->bindings);free(stage);
    for(int i=16;i<32;++i)assert(pool[i].flags.value&0x10000000);
}
}
// Only production VM-pool allocation and ANM execution
// are services here. Factory, reset, binding, list publication and lookup are real.
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{assert(used<64);return pool+used++;}
int __stdcall ExecuteAnimationVm(AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    assert(vm->file==&file && vm->instruction==command);
    assert((vm->scriptId==0x51 && vm->layer==0x1c) || (vm->scriptId==0x52 && vm->layer==0x1d));
    assert(g_MainRuntime.criticalDepth[9]==1);vm->flags.value=0xefffffff;
    StageMeshVm(vm).pointCount=12345;++executed;return 0;
}
int main()
{
    pool=static_cast<SceneAnimationVmView *>(calloc(64,sizeof(*pool)));assert(pool);
    g_RenderBatch=static_cast<RenderBatchView *>(calloc(1,sizeof(SceneVmRegistryView)));assert(g_RenderBatch);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    Rows();AlternateRows();ConstructionAndPublication();ScriptIntegration();Clear();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(pool);free(g_RenderBatch);return 0;
}
