#include "StageSceneObjects.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct Strip {RenderVertex values[6];unsigned char canary[32];};
int main()
{
    StageMeshView mesh;memset(&mesh,0,sizeof(mesh));
    PublishStageMesh(&mesh); // Zero rows must not dereference any service arrays.
    mesh.rows=1;PublishStageMesh(&mesh);mesh.rows=-1;PublishStageMesh(&mesh);
    SceneAnimationVmView *vms=static_cast<SceneAnimationVmView *>(calloc(2,sizeof(SceneAnimationVmView)));assert(vms);
    SceneAnimationVmView *rowVms[2]={vms,vms+1};Strip strips[2];RenderVertex source[9];CameraVector positions[9];
    memset(strips,0xcc,sizeof(strips));
    for(int i=0;i<9;++i)
    {
        source[i].x=static_cast<float>(i);source[i].y=static_cast<float>(100+i);source[i].z=static_cast<float>(200+i);
        source[i].rhw=static_cast<float>(300+i);source[i].color=0x80ff0000u+i;
        source[i].u=static_cast<float>(400+i);source[i].v=static_cast<float>(500+i);
    }
    vms[0].generatedVertices=strips[0].values;vms[1].generatedVertices=strips[1].values;
    mesh.rows=3;mesh.columns=3;mesh.rowVms=rowVms;mesh.vertices=source;mesh.positions=positions;
    PublishStageMesh(&mesh);
    for(int row=0;row<2;++row)
    {
        for(int col=0;col<3;++col)
        {
            assert(memcmp(&strips[row].values[col*2],&source[row*3+col],sizeof(RenderVertex))==0);
            assert(memcmp(&strips[row].values[col*2+1],&source[(row+1)*3+col],sizeof(RenderVertex))==0);
        }
        for(int i=0;i<32;++i)assert(strips[row].canary[i]==0xcc);
    }
    memset(strips,0xcc,sizeof(strips));mesh.columns=0;PublishStageMesh(&mesh);
    for(int row=0;row<2;++row)for(unsigned int i=0;i<sizeof(strips[row]);++i)assert(reinterpret_cast<unsigned char *>(&strips[row])[i]==0xcc);
    mesh.columns=3;ResetStageMesh(&mesh,-192,0,384,128);
    assert(positions[0].x==32 && positions[0].y==16 && positions[8].x==416 && positions[8].y==144);
    for(int row=0;row<2;++row)for(int col=0;col<3;++col)
    {
        assert(memcmp(&strips[row].values[col*2],&source[row*3+col],sizeof(RenderVertex))==0);
        assert(memcmp(&strips[row].values[col*2+1],&source[(row+1)*3+col],sizeof(RenderVertex))==0);
    }
    for(int row=0;row<2;++row)for(int i=0;i<32;++i)assert(strips[row].canary[i]==0xcc);
    // Raw fixture VMs do not own the stack-backed strips; avoid element deletion.
    free(vms);return 0;
}
