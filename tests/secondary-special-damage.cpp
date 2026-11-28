#include "SecondarySpecialDamage.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

static float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}

int main()
{
    SecondarySpecialDamageView owner;
    memset(&owner,0xa5,sizeof(owner));
    owner.x=0;owner.y=0;owner.time.previous=3;owner.time.current=4;
    SecondarySpecialDamageView copy=owner;
    const struct { float x,y,width,height;int damage; } cases[]={
        {0,-100,0,0,70},{0,16,0,0,30},{32,-16,0,0,20},
        {100,-100,0,0,20},{0,-460,0,0,30},{32,-440,0,0,20},
        {100,-420,0,0,0},{0,-448,0,0,50},{0,-416,0,0,70},
        {16,32,0,0,30},{64,0,0,0,20},{128,-32,0,0,20},
        {17,-100,4,0,70},{17,-100,-4,0,40},
        {0,33,0,4,30},{0,33,0,-4,0},{0,-100,-2,-2,70},
        // The target's right bound rounds to -16 before separation testing.
        {-16.0000019073486328125f,-460,0.000002f,0,30},
    };
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        CameraVector position={cases[i].x,cases[i].y,FloatBits(0x7fc00000)};
        CameraVector size={cases[i].width,cases[i].height,-999};
        CameraVector oldPosition=position,oldSize=size;
        assert(owner.RectangleDamage(&position,&size)==cases[i].damage);
        assert(!memcmp(&owner,&copy,sizeof(owner)));
        assert(!memcmp(&position,&oldPosition,sizeof(position)));
        assert(!memcmp(&size,&oldSize,sizeof(size)));
    }
    CameraVector point={0,-100,0},size={0,0,0};
    owner.time.previous=4;
    assert(owner.RectangleDamage(NULL,NULL)==0);
    owner.time.current=5;
    assert(owner.RectangleDamage(NULL,NULL)==0);
    owner.time.current=-4;
    assert(owner.RectangleDamage(&point,&size)==70);
    owner.time.current=INT_MIN;
    assert(owner.RectangleDamage(&point,&size)==70);
    owner.time.current=-3;
    assert(owner.RectangleDamage(NULL,NULL)==0);
    owner=copy;
    point.x=FloatBits(0x7fc00000);
    assert(owner.RectangleDamage(&point,&size)==70);
    point.x=100;point.y=FloatBits(0x7fc00000);
    assert(owner.RectangleDamage(&point,&size)==20);
    point.x=FloatBits(0x7fc00000);
    assert(owner.RectangleDamage(&point,&size)==70);

    const struct { int frame;float fraction,y;int damage; } sweep[]={
        {29,100,1000,0},{30,30,448,16},{30,30,447.999969482421875f,0},
        {60,60,224,16},{60,60,223.9999847412109375f,0},
        {30,90,0,16},{89,120,-224,16},{90,0,-0.0f,16},
        {90,0,-1,0},{INT_MAX,0,1,16},{INT_MIN,90,1000,0},
    };
    for(unsigned int j=0;j<sizeof(sweep)/sizeof(sweep[0]);++j)
    {
        owner.time.current=sweep[j].frame;owner.time.fraction=sweep[j].fraction;
        copy=owner;point.x=FloatBits(0x7fc00000);point.y=sweep[j].y;
        assert(owner.SweepDamage(&point)==sweep[j].damage);
        assert(!memcmp(&owner,&copy,sizeof(owner)));
    }
    owner.time.current=29;
    assert(owner.SweepDamage(NULL)==0);
    owner.time.current=31;owner.time.fraction=31;
    point.y=FloatBits(0x43dc4444); // rounded 440.533333..., below extended value
    assert(owner.SweepDamage(&point)==16);
    point.y=FloatBits(0x43dc4443);
    assert(owner.SweepDamage(&point)==0);
    owner.time.fraction=FloatBits(0x7fc00000);point.y=1000;
    assert(owner.SweepDamage(&point)==0);
    owner.time.current=90;point.y=0;
    assert(owner.SweepDamage(&point)==16);
    point.y=FloatBits(0x7fc00000);
    assert(owner.SweepDamage(&point)==0);

    const unsigned int yBits[]={0,0x80000000,0x3f800000,0xbf800000,
        0x7f800000,0xff800000,0x7fc00000};
    const int expected[]={14,14,14,0,14,0,0};
    for(unsigned int k=0;k<sizeof(yBits)/sizeof(yBits[0]);++k)
    {
        point.y=FloatBits(yBits[k]);CameraVector before=point;
        assert(SecondaryNonnegativeYDamage(&point)==expected[k]);
        assert(!memcmp(&point,&before,sizeof(point)));
    }
    return 0;
}
