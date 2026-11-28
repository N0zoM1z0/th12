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

float __stdcall SecondaryActorReferenceAngle(const CameraVector *position)
{
    const CameraVector &reference=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
    float dx=reference.x-position->x,dy=reference.y-position->y;
    if(dy==0.0f && dx==0.0f) return 1.5707963705062866f;
    return static_cast<float>(atan2(static_cast<double>(dy),static_cast<double>(dx)));
}
