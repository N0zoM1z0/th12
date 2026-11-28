#include "SecondaryShots.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

static unsigned int Bits(float value)
{
    unsigned int result;memcpy(&result,&value,4);return result;
}
static void Near(float actual,float expected)
{
    assert(fabs(actual-expected)<0.00001f);
}

int main()
{
    SecondaryShotCreateCallback initialize=&InitializeSecondaryShotTracking;
    SecondaryShotView shot;
    memset(&shot,0xa5,sizeof(shot));
    SecondaryShotView expected=shot;
    expected.trackedActor=NULL;expected.trackedSerial=0;
    assert(initialize(NULL,&shot,-17)==0);
    assert(!memcmp(&shot,&expected,sizeof(shot)));
    assert(initialize(NULL,&shot,123)==0);
    assert(!memcmp(&shot,&expected,sizeof(shot)));

    struct { unsigned int prefix;SecondaryShotOffset pair;unsigned int suffix; } output;
    output.prefix=0x12345678;output.suffix=0x87654321;
    output.pair.Set(0,12);assert(output.pair.x==12 && output.pair.y==0);
    output.pair.Set(1.5707963705062866f,12);Near(output.pair.x,0);Near(output.pair.y,12);
    output.pair.Set(-0.5f,4);Near(output.pair.x,3.5103302f);Near(output.pair.y,-1.9177022f);
    output.pair.Set(0.5f,-4);Near(output.pair.x,-3.5103302f);Near(output.pair.y,-1.9177022f);
    float negativeZero=-0.0f;assert(Bits(negativeZero)==0x80000000u);
    output.pair.Set(negativeZero,12);
    assert(output.pair.x==12 && Bits(output.pair.y)==0x80000000u);
    output.pair.Set(0.5f,negativeZero);
    assert(Bits(output.pair.x)==0x80000000u && Bits(output.pair.y)==0x80000000u);
    assert(output.prefix==0x12345678 && output.suffix==0x87654321);
    return 0;
}
