#include "SecondaryDropDistribution.hpp"
#include "SecondaryItemFactory.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"
#include <string.h>

// The ellipse output and final item position occupy the same native temporary.
// Only XY belongs to the helper's reviewed prefix; Z is written afterward.
union SecondaryDropPosition
{
    SecondaryDropEllipse ellipse;
    CameraVector vector;
};
typedef char SecondaryDropPositionSize[(sizeof(SecondaryDropPosition)==12)?1:-1];

void __stdcall DistributeSecondaryDrops(SecondaryDropDistributionView *drops,
    const CameraVector *position)
{
    const double pi=static_cast<double>(3.14159265358979323846f);
    const double halfPi=static_cast<double>(1.57079632679489661923f);
    float signedUnit=static_cast<float>(static_cast<double>(RandomNext32(&g_TextRandomState))*(1.0/2147483648.0)-1.0);
    float angle=static_cast<float>(signedUnit*pi);
    for(int type=0;type<18;++type)
    {
        for(int emitted=0;emitted<drops->counts[type];++emitted)
        {
            SecondaryDropPosition at;
            at.ellipse.Set(angle,drops->width,drops->height);
            float unit=static_cast<float>(static_cast<double>(RandomNext32(&g_TextRandomState))*(1.0/4294967296.0));
            float radius=static_cast<float>(0.5+0.5*unit);
            at.vector.x*=radius;
            at.vector.y*=radius;
            at.vector.x=position->x+at.vector.x;
            at.vector.y=position->y+at.vector.y;
            at.vector.z=static_cast<float>(position->z+0.0);
            CreateSecondaryItem(type+1,&at.vector,-1.57079632679489661923f,2.2f);
            signedUnit=static_cast<float>(static_cast<double>(RandomNext32(&g_TextRandomState))*(1.0/2147483648.0)-1.0);
            float change=static_cast<float>(signedUnit*pi);
            angle=NormalizeAngle(static_cast<float>(angle+halfPi+change*0.25));
        }
    }
    memset(drops->counts,0,sizeof(drops->counts));
}
