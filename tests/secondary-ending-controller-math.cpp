#include "SecondaryEndingControllerMath.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

// Same physical settings storage through its existing prefix symbol.
extern "C" { SecondaryEndingControllerSettings EndingControllerSettings; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_EndingControllerSettings")

namespace
{
float FromBits(unsigned int bits)
{
    float value; memcpy(&value, &bits, 4); return value;
}
void Factors()
{
    using SecondaryEndingControllerMath::Factor;
    const float input[] = {-0.5f,-0.25f,0,0.25f,0.49f,0.5f,0.75f,1,2};
    const float mode2[] = {-2,0,2,4,5.92f,6,6,8,8};
    const float mixed[] = {1,1.5f,2,2.5f,2.98f,3,3,4,4};
    for (int index=0; index<9; ++index)
    {
        assert(Factor(2,input[index])==mode2[index]);
        assert(Factor(-1,input[index])==mixed[index]);
    }
    assert(Factor(2,FromBits(0x3f7fffff))==6);
    assert(Factor(-1,FromBits(0x3f7fffff))==3);
    assert(Factor(2,FromBits(0x3f800001))==8);
    assert(Factor(-1,FromBits(0x3f800001))==4);
    float nan=FromBits(0x7fc00001);
    float result=Factor(2,nan);assert(result!=result);
    result=Factor(-1,nan);assert(result!=result);
    float infinity=FromBits(0x7f800000);
    assert(Factor(2,infinity)==8 && Factor(-1,infinity)==4);
    assert(Factor(2,-infinity)==-infinity && Factor(-1,-infinity)==-infinity);
}
void Notification(int score,int first,int second,float factor,bool includeFirst,int expectedAmount)
{
    SecondaryActorConstructionView *actor=static_cast<SecondaryActorConstructionView *>(calloc(1,sizeof(*actor)));
    SecondaryItemView *item=static_cast<SecondaryItemView *>(calloc(1,sizeof(*item)));
    assert(actor && item);
    actor->state.world.position.x=3.5f;actor->state.world.position.y=-2;actor->state.world.position.z=7;
    SecondaryEndingControllerView view;memset(&view,0xa5,sizeof(view));
    view.actor=actor;view.firstCount=first;view.secondCount=second;
    SecondaryEndingControllerMath::Item(item).factor=factor;
    memset(&EndingControllerSettings,0,sizeof(EndingControllerSettings));
    EndingControllerSettings.score=score;
    SecondaryEndingControllerView expected=view;
    expected.notificationPosition.x=227.5f;expected.notificationPosition.y=14;expected.notificationPosition.z=7;
    expected.notificationFactor=factor;expected.notificationDuration=120;expected.notificationAmount=expectedAmount;
    SecondaryEndingControllerMath::Notify(&view,item,includeFirst);
    assert(!memcmp(&view,&expected,sizeof(view)));
    assert(EndingControllerSettings.score==score);
    free(actor);free(item);
}
}
int main()
{
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&EndingControllerSettings);
    Factors();
    Notification(123456,2,3,1.5f,true,7380);
    Notification(123456,2,3,1.5f,false,5535);
    Notification(-123456,2,3,1.5f,true,-7380);
    Notification(-123456,2,3,1.5f,false,-5535);
    Notification(1099,1,1,0.125f,true,11);
    Notification(-1099,1,1,0.125f,true,-11);
    Notification(1000,INT_MAX,3,1.5f,true,15);
    Notification(1000,0,INT_MAX,1.5f,false,-15);
    Notification(1000,100000000,100000000,1.5f,true,-1794967296);
    return 0;
}
