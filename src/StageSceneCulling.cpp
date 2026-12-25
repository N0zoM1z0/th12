#include "StageSceneObjects.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixTranslation(D3DMATRIX *,float,float,float);
extern "C" CameraVector *WINAPI D3DXVec3ProjectArray(CameraVector *,unsigned int,
    const CameraVector *,unsigned int,const D3DVIEWPORT9 *,const D3DMATRIX *,
    const D3DMATRIX *,const D3DMATRIX *,unsigned int);

static __forceinline float UpperBound(float extent,float center)
{
    return static_cast<float>(extent+center);
}
static __forceinline float LowerBound(float center,float extent)
{
    return static_cast<float>(center-extent);
}
static __forceinline void ExtendStageBounds(const CameraVector &point,
    float &smallestX,float &largestX,float &smallestY,float &largestY)
{
    if(point.z>=0.0f && point.z<=1.0f)
    {
        if(point.x<smallestX) smallestX=point.x;
        if(point.x>largestX) largestX=point.x;
        if(point.y<smallestY) smallestY=point.y;
        if(point.y>largestY) largestY=point.y;
    }
}
int __stdcall CullStageSceneObject(const StageSceneObjectView *object,
    const CameraVector *offset,float maxDistanceSquared,const StagePerspectiveCameraView *camera)
{
    CameraVector worldCenter={offset->x+object->position.x,
        object->position.y+offset->y,object->position.z+offset->z};
    const StageCameraVectorsView &vectors=*reinterpret_cast<const StageCameraVectorsView *>(&camera->view);
    CameraVector eye={vectors.eyeOffset.x+vectors.position.x,
        vectors.eyeOffset.y+vectors.position.y,vectors.eyeOffset.z+vectors.position.z};
    CameraVector delta={worldCenter.x-eye.x,worldCenter.y-eye.y,worldCenter.z-eye.z};
    float distanceSquared=static_cast<float>(delta.x*delta.x+delta.y*delta.y+delta.z*delta.z);
    if(distanceSquared>maxDistanceSquared) return 1;

    const double half=0.5;
    CameraVector halfExtents={static_cast<float>(object->extents.x*half),
        static_cast<float>(object->extents.y*half),static_cast<float>(object->extents.z*half)};
    CameraVector corners[16]={
        {UpperBound(halfExtents.x,object->position.x),UpperBound(halfExtents.y,object->position.y),UpperBound(halfExtents.z,object->position.z)},
        {UpperBound(halfExtents.x,object->position.x),UpperBound(halfExtents.y,object->position.y),LowerBound(object->position.z,halfExtents.z)},
        {UpperBound(halfExtents.x,object->position.x),LowerBound(object->position.y,halfExtents.y),UpperBound(halfExtents.z,object->position.z)},
        {UpperBound(halfExtents.x,object->position.x),LowerBound(object->position.y,halfExtents.y),LowerBound(object->position.z,halfExtents.z)},
        {LowerBound(object->position.x,halfExtents.x),UpperBound(halfExtents.y,object->position.y),UpperBound(halfExtents.z,object->position.z)},
        {LowerBound(object->position.x,halfExtents.x),UpperBound(halfExtents.y,object->position.y),LowerBound(object->position.z,halfExtents.z)},
        {LowerBound(object->position.x,halfExtents.x),LowerBound(object->position.y,halfExtents.y),UpperBound(halfExtents.z,object->position.z)},
        {LowerBound(object->position.x,halfExtents.x),LowerBound(object->position.y,halfExtents.y),LowerBound(object->position.z,halfExtents.z)},
        {object->position.x,LowerBound(object->position.y,halfExtents.y),LowerBound(object->position.z,halfExtents.z)},
        {object->position.x,UpperBound(halfExtents.y,object->position.y),LowerBound(object->position.z,halfExtents.z)},
        {object->position.x,LowerBound(object->position.y,halfExtents.y),UpperBound(halfExtents.z,object->position.z)},
        {object->position.x,UpperBound(halfExtents.y,object->position.y),UpperBound(halfExtents.z,object->position.z)},
        {object->position.x,LowerBound(object->position.y,halfExtents.y),object->position.z},
        {object->position.x,UpperBound(halfExtents.y,object->position.y),object->position.z},
        {object->position.x,LowerBound(object->position.y,halfExtents.y),static_cast<float>(object->position.z-halfExtents.z*half)},
        {object->position.x,UpperBound(halfExtents.y,object->position.y),static_cast<float>(object->position.z+halfExtents.z*half)}
    };
    D3DMATRIX translation;
    translation._12=translation._13=translation._14=translation._21=
    translation._23=translation._24=translation._31=translation._32=
    translation._34=translation._41=translation._42=translation._43=0.0f;
    translation._11=translation._22=translation._33=translation._44=1.0f;
    D3DXMatrixTranslation(&translation,offset->x,offset->y,offset->z);
    CameraVector projected[16];
    D3DXVec3ProjectArray(projected,sizeof(CameraVector),corners,sizeof(CameraVector),
        &camera->view.viewport,&camera->view.projection,&camera->view.view,&translation,16);
    float smallestX=424.0f,largestX=24.0f,smallestY=472.0f,largestY=8.0f;
    for(int group=0;group<4;++group)
    {
        ExtendStageBounds(projected[group*4],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+1],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+2],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+3],smallestX,largestX,smallestY,largestY);
    }
    if(largestX>=32.0f && smallestX<=416.0 && largestY>=16.0f && smallestY<=464.0) return 0;
    return 1;
}
