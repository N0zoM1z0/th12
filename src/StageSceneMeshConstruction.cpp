#include "StageSceneMeshConstruction.hpp"
#include <stdlib.h>

int __fastcall StageMeshVmCallback(SceneAnimationVmView *vm)
{
    PublishStageMesh(StageMeshVm(vm).mesh);
    return 0;
}

StageScriptMesh::StageScriptMesh(int rowCount,int columnCount)
{
    if(!StageMeshRuntime().enabled)
    {
        rows=0;columns=0;ids=0;rowVms=0;vertices=0;positions=0;
        return;
    }
    rows=rowCount;columns=columnCount;
    // Preserve the observed allocation expression, including its trailing -1.
    ids=static_cast<unsigned int *>(malloc(static_cast<size_t>(rowCount)*4-1));
    rowVms=static_cast<SceneAnimationVmView **>(malloc(static_cast<size_t>(rowCount)*4-1));
    vertices=static_cast<RenderVertex *>(malloc(static_cast<size_t>(rowCount)*columnCount*sizeof(RenderVertex)));
    positions=static_cast<CameraVector *>(malloc(static_cast<size_t>(rowCount)*columnCount*sizeof(CameraVector)));
    for(int row=0;row<static_cast<int>(static_cast<unsigned int>(rows)-1);++row)
    {
        ids[row]=CreateStageMeshRow(columnCount).value;
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
            FindAnimationVmById(g_RenderBatch,AnimationVmId(ids[row])));
        if(!vm) ids[row]=0;
        rowVms[row]=vm;
        StageMeshVm(rowVms[row]).callback=StageMeshVmCallback;
        StageMeshVm(rowVms[row]).mesh=this;
        StageMeshVm(rowVms[row]).flags&=~0xe0u;
    }
}
