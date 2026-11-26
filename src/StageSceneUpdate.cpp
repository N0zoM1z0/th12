#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"
#include <math.h>

namespace
{
const double kColumnWaveStep=static_cast<double>(0.6684240102767944f);
const double kRowWaveStep=static_cast<double>(1.4959965944290161f);
const double kPhaseXStep=static_cast<double>(0.04908738657832146f);
const double kPhaseYStep=static_cast<double>(0.039269909262657166f);
const double kSphereYStep=static_cast<double>(0.6981317400932312f);
const double kQuarterTurn=static_cast<double>(1.5707963705062866f);
const double kPi=static_cast<double>(3.1415927410125732f);
__forceinline float StageSine(float angle)
{ return static_cast<float>(sin(static_cast<double>(angle))); }
}
int __stdcall UpdateStageSceneStorage(StageSceneStorageView *self)
{
    if(self->scriptFlags&8) return 1;
    if((self->scriptFlags&4) && self->timer35c0.current>=60) return 1;
    StageCamera(self).view.offsetX=0.0f;StageCamera(self).view.offsetY=0.0f;
    CameraVector zero={0,0,0};StageCamera(self).updateOffset=zero;
    StageCameraVectorsView &camera=*reinterpret_cast<StageCameraVectorsView *>(&self->camera);
    D3DXVec3Normalize(&camera.direction,&camera.targetOffset);
    StagePresentation(self).tint=0x00808080;
    if(!(self->scriptFlags&4) || self->timer35c0.current<30)
    {
        UpdateStageSceneObjects(self);ExecuteStageSceneScript(self);
        SceneAnimationVmView *vm=self->scriptVms;
        for(int i=0;i<8;++i,++vm) ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        if(StagePresentation(self).accent)
        {
            float scale=g_AnimationTimeScale;g_AnimationTimeScale=1.0f;
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->auxiliaryVms[0]));
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->auxiliaryVms[1]));
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->auxiliaryVms[2]));
            g_AnimationTimeScale=scale;
        }
    }
    StagePresentation(self).accent=0;
    StageRuntime(&g_MainRuntime).cameras[2]=StageCamera(self);
    if(self->bindings)
    {
        CameraVector displacement={0,0,0};
        CameraVector *position=StageMesh(self)->positions;
        RenderVertex *vertex;
        float phaseX=StageDistortion(self).phaseX,phaseY=StageDistortion(self).phaseY;
        if(StageDistortion(self).mode==1)
        {
            if(!g_StageDistortionGate || !(g_StageDistortionGate->flags&1))
            {
                ResetStageMesh(StageMesh(self),-192.0f,0.0f,384.0f,128.0f);
                vertex=StageMesh(self)->vertices;
                for(int row=0;row<StageMesh(self)->rows;++row)
                {
                    if(StageMesh(self)->columns>0)
                    {
                        float sineY=StageSine(phaseY);
                        for(int column=0;column<StageMesh(self)->columns;++column,++position,++vertex)
                        {
                            reinterpret_cast<unsigned char *>(&vertex->color)[3]=0xc0;
                            float amplitude=static_cast<float>(24.0-column*24.0/(StageMesh(self)->columns-1));
                            displacement.x=amplitude*StageSine(phaseX);displacement.y=amplitude*sineY;
                            if(row && column && row!=StageMesh(self)->rows-1 && column!=StageMesh(self)->columns-1)
                            { vertex->x+=displacement.x;vertex->y+=displacement.y;vertex->z=0;position->z=0; }
                            phaseX=NormalizeAngle(static_cast<float>(phaseX+kColumnWaveStep));
                        }
                    }
                    phaseY=NormalizeAngle(static_cast<float>(phaseY-kRowWaveStep));
                }
                StageDistortion(self).phaseX=NormalizeAngle(static_cast<float>(StageDistortion(self).phaseX+kPhaseXStep));
                StageDistortion(self).phaseY=NormalizeAngle(static_cast<float>(StageDistortion(self).phaseY+kPhaseYStep));
            }
        }
        else if(StageDistortion(self).mode==2)
        {
            float radius=StageDistortion(self).radius;
            if(StageDistortion(self).minimumRadius<StageDistortion(self).radius)
                StageDistortion(self).radius=static_cast<float>(StageDistortion(self).radius-2.0);
            float diameter=static_cast<float>(radius*2.0);
            ResetStageMesh(StageMesh(self),-radius,static_cast<float>(224.0-radius),diameter,diameter);
            vertex=StageMesh(self)->vertices;
            for(int row=0;row<StageMesh(self)->rows;++row)
            {
                double radiusSquared=static_cast<double>(radius)*radius;
                for(int column=0;column<StageMesh(self)->columns;++column,++position,++vertex)
                {
                    displacement.x=static_cast<float>(position->x-224.0);
                    displacement.y=static_cast<float>(position->y-240.0);
                    displacement.z=position->z-displacement.z;
                    CameraVector direction=displacement;
                    float distance=displacement.x*displacement.x+displacement.y*displacement.y;
                    float radial=static_cast<float>(radiusSquared-distance);
                    if(radial>=0.0f)
                    {
                        radial=static_cast<float>(radial/radiusSquared);
                        vertex->color=0xffffffff;
                        unsigned char *color=reinterpret_cast<unsigned char *>(&vertex->color);color[3]=0x60;
                        color[2]=static_cast<unsigned char>(static_cast<int>(255.0-(255-color[2])*radial));
                        color[1]=static_cast<unsigned char>(static_cast<int>(255.0-(255-color[1])*radial));
                        color[0]=static_cast<unsigned char>(static_cast<int>(255.0-(255-color[0])*radial));
                        float magnitude=static_cast<float>(radial*32.0);
                        D3DXVec3Normalize(&direction,&direction);
                        direction.x*=magnitude;direction.y*=magnitude;direction.z*=magnitude;
                        direction.x=static_cast<float>(StageSine(phaseX)*radial*8.0+direction.x);
                        direction.y=static_cast<float>(StageSine(phaseY)*radial*8.0+direction.y);
                        vertex->x+=direction.x;vertex->y+=direction.y;vertex->z=0;position->z=0;
                    }
                    else reinterpret_cast<unsigned char *>(&vertex->color)[3]=0;
                    phaseX=NormalizeAngle(static_cast<float>(phaseX+kQuarterTurn));
                    // The argument push shifts old phaseY from +14 to +18.
                    phaseY=NormalizeAngle(static_cast<float>(phaseY-kSphereYStep));
                }
            }
            StageDistortion(self).phaseX=NormalizeAngle(static_cast<float>(StageDistortion(self).phaseX+kPhaseXStep));
            float random=static_cast<float>(RandomNext32(&g_TextRandomState)*(1.0/4294967296.0));
            float step=static_cast<float>(random*kPi/40.0+kPhaseYStep);
            StageDistortion(self).phaseY=NormalizeAngle(static_cast<float>(step+StageDistortion(self).phaseY));
        }
    }
    self->reset35d8=static_cast<int>(static_cast<unsigned int>(self->reset35d8)+1);
    return 1;
}
