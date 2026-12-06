#include "SecondaryActorGeometry.hpp"
#include "SecondaryReferenceState.hpp"
#include <math.h>

float __stdcall SecondaryActorDistanceXY(const CameraVector *position,const CameraVector *reference)
{
    double dy=static_cast<double>(position->y)-reference->y;
    double dx=static_cast<double>(position->x)-reference->x;
    float squared=static_cast<float>(dx*dx+dy*dy);
    return static_cast<float>(sqrt(static_cast<double>(squared)));
}

float __stdcall SecondaryActorVelocityAngle(const SecondaryMotionView *motion)
{
    return static_cast<float>(atan2(static_cast<double>(motion->velocity.y),
        static_cast<double>(motion->velocity.x)));
}

__declspec(noinline) float __fastcall SecondaryActorReferenceAngle(const CameraVector *position)
{
    const CameraVector &reference=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
    __declspec(align(8)) float delta[2];
    delta[1]=reference.x-position->x;
    delta[0]=reference.y-position->y;
    if(delta[0]==0.0f && delta[1]==0.0f) return 1.5707963705062866f;
    volatile float &result=delta[1];
    result=static_cast<float>(atan2(static_cast<double>(delta[0]),static_cast<double>(delta[1])));
    return result;
}
