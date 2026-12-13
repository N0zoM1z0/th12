#include "SessionActorCornerCount.hpp"
#include "SessionActorRecordArea.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace
{
SessionActorFilesStorageView *owner;
AnimationSpriteView sprites[2001];
float Nan()
{
    unsigned int bits = 0x7fc12345u;
    float result;
    memcpy(&result, &bits, sizeof(result));
    return result;
}
SessionActorRecordAreaFields &Fields(int index)
{
    return *reinterpret_cast<SessionActorRecordAreaFields *>(owner->records + index);
}
void Reset()
{
    memset(owner, 0, sizeof(*owner));
    memset(sprites, 0, sizeof(sprites));
}
void Record(int index, float x, float y, float width, float height,
    float spriteWidth, unsigned short state)
{
    owner->records[index].state532 = state;
    owner->records[index].vm.sprite = sprites + index;
    Fields(index).position.x = x;
    Fields(index).position.y = y;
    Fields(index).position.z = 900;
    Fields(index).width = width;
    Fields(index).height = height;
    sprites[index].width = spriteWidth;
}
int Count(float x, float y, float radius)
{
    CameraVector center = {x,y,-1000};
    return CountSessionActorCornersInCircle(owner, &center, radius);
}
void Corners()
{
    Reset();
    Record(0, 10, 20, 8, 6, 32, 2);
    assert(Count(6,17,0)==4 && Count(6,23,0)==4);
    assert(Count(14,17,0)==4 && Count(14,23,0)==4);
    // A disk contained inside the rectangle need not contain a corner.
    assert(Count(10,20,4)==0);
    assert(Count(10,20,5)==4 && Count(10,20,-5)==4);
    assert(Count(10,20,4.999f)==0);
    assert(Count(10,20,Nan())==4);
    Fields(0).position.x=Nan();
    assert(Count(0,0,0)==4);
}
void Weights()
{
    Reset();
    const float widths[]={0,8,8.01f,16,16.01f,32,32.01f,64,64.01f,Nan()};
    const int weights[]={1,1,1,1,4,4,10,10,0,0};
    for(int i=0;i<10;++i)
    {
        Record(i,static_cast<float>(i*20),0,0,0,widths[i],2);
        assert(Count(static_cast<float>(i*20),0,0)==weights[i]);
    }
    Record(10,0,0,0,0,64,0);
    Record(11,0,0,0,0,64,3);
    Record(12,0,0,0,0,64,4);
    Record(13,0,0,0,0,64,2);
    owner->records[13].vm.sprite=0;
    Record(1999,0,0,0,0,32,2);
    Record(2000,0,0,0,0,64,2);
    assert(Count(0,0,0)==1+10+4);
    assert(Count(0,0,Nan())==32+10+4);
}
void RoundedOppositeEdges()
{
    Reset();
    // The two derived opposite Y lanes need not agree with the independently
    // rounded top and bottom lanes. Use a nonzero width to isolate each side.
    Record(0,0,0.3f,2,0.1f,8,2);
    volatile float top=static_cast<float>(0.3f-0.1f*0.5);
    volatile float bottom=static_cast<float>(0.3f+0.1f*0.5);
    volatile float leftBottom=top+0.1f;
    volatile float rightTop=bottom-0.1f;
    assert(Count(-1,top,0)==1 && Count(-1,leftBottom,0)==1);
    assert(Count(1,bottom,0)==1 && Count(1,rightTop,0)==1);
    assert(leftBottom!=bottom && rightTop!=top);
    assert(Count(-1,bottom,0)==0 && Count(1,top,0)==0);
}
}
int main()
{
    owner=static_cast<SessionActorFilesStorageView *>(calloc(1,sizeof(*owner)));
    assert(owner);
    Corners(); Weights(); RoundedOppositeEdges();
    free(owner);
    return 0;
}
