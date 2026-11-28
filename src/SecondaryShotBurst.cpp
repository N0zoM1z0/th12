#include "SecondaryShotBurst.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"

SecondaryShotDescriptor g_SecondaryBurstShotDescriptor={
    30,0,2,0,0,24,24,0,3,0,4,8,9,40,NULL,UpdateSecondaryBurstShot,NULL,NULL
};

union SecondaryShotBurstPosition
{
    SecondaryShotOffset offset;
    CameraVector position;
};
typedef char SecondaryShotBurstPositionSize[(sizeof(SecondaryShotBurstPosition)==12)?1:-1];

int __fastcall EmitSecondaryShotHitBurst(SecondaryActorReferencesView *,
    SecondaryShotView *shot,const CameraVector *)
{
    float signedUnit=static_cast<float>(static_cast<double>(RandomNext32(&g_TextRandomState))*
        (1.0/2147483648.0)-1.0);
    const double pi=static_cast<double>(3.14159265358979323846f);
    float angle=NormalizeAngle(static_cast<float>(signedUnit*pi));
    for(int index=0;index<6;++index)
    {
        g_SecondaryBurstShotDescriptor.angle=angle;
        SecondaryShotBurstPosition at;
        at.position.z=0;
        at.offset.Set(angle,12.0f);
        SecondaryActorReferencesView *owner=g_SecondaryActorReferences;
        at.position.x=shot->motion.position.x+at.position.x;
        at.position.y=shot->motion.position.y+at.position.y;
        at.position.z=shot->motion.position.z+at.position.z;
        CreateSecondaryShot(owner,&at.position,&g_SecondaryBurstShotDescriptor,0);
        const double step=static_cast<double>(1.04719755119659774615f);
        angle=NormalizeAngle(static_cast<float>(angle+step));
    }
    return 0;
}
