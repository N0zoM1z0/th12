#include "SecondaryDamageHelpers.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main()
{
    const struct { int previous,current,period,result; } cases[]={
        {10,12,4,1},{12,12,4,0},{11,13,4,0},{0,0,0,0},
        {0,-12,4,1},{-13,-12,-4,1},{1,0,7,1},{INT_MIN,INT_MIN,0,0},
    };
    float scale=0.5f;
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        SecondaryDamageTimerView time;
        time.previous=cases[i].previous;time.current=cases[i].current;
        time.fraction=3.5f;time.flags=0xa5123456;time.scale=&scale;
        SecondaryDamageTimerView copy=time;
        assert(time.IsNewMultiple(cases[i].period)==cases[i].result);
        assert(!memcmp(&copy,&time,sizeof(time)) && scale==0.5f);
    }
    CameraVector position={1.5f,2.5f,-0.0f},copy=position,out={-9,-9,-9};
    TranslateSecondaryDamagePosition(&out,&position);
    assert(out.x==225.5f && out.y==18.5f && !memcmp(&copy,&position,sizeof(position)));
    unsigned int bits;memcpy(&bits,&out.z,4);assert(bits==0x80000000u);
    position.x=-224;position.y=-16;position.z=123.5f;
    TranslateSecondaryDamagePosition(&position,&position);
    assert(position.x==0 && position.y==0 && position.z==123.5f);
    return 0;
}
