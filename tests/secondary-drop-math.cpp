#include "SecondaryDropMath.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

namespace
{
void Near(float value,float expected)
{assert(fabs(value-expected)<0.00001f);}
unsigned int Bits(float value)
{unsigned int result;memcpy(&result,&value,sizeof(result));return result;}
}
int main()
{
    SecondaryDropEllipse ellipse;
    float negativeZero=-0.0f;assert(Bits(negativeZero)==0x80000000u);
    ellipse.Set(0,3,7);assert(ellipse.x==3 && ellipse.y==0);
    ellipse.Set(1.5707963705062866f,3,7);Near(ellipse.x,0);Near(ellipse.y,7);
    ellipse.Set(-0.5f,4,8);Near(ellipse.x,3.5103302f);Near(ellipse.y,-3.8354044f);
    ellipse.Set(negativeZero,3,7);assert(ellipse.x==3 && Bits(ellipse.y)==0x80000000u);
    SecondaryItemVelocity velocity;
    velocity.Set(0,5);assert(velocity.x==5 && velocity.y==0);
    velocity.Set(0.5f,4);Near(velocity.x,3.5103302f);Near(velocity.y,1.9177022f);
    velocity.Set(0.5f,-4);Near(velocity.x,-3.5103302f);Near(velocity.y,-1.9177022f);
    velocity.Set(negativeZero,5);assert(velocity.x==5 && Bits(velocity.y)==0x80000000u);
    return 0;
}
