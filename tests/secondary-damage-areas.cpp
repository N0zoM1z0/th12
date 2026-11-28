#include "SecondaryDamageAreas.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale=0.75f;

static void CheckArea(const SecondaryDamageAreaView &area,
    const CameraVector &position,float radius,float scalar,int frame,int damage)
{
    assert(!memcmp(&area.motion.position,&position,sizeof(position)));
    assert(!memcmp(&area.radius,&radius,4) && !memcmp(&area.scalar,&scalar,4));
    assert(area.angle==0 && area.unknown00c==0 && area.width==0 && area.height==0);
    const unsigned char *motion=reinterpret_cast<const unsigned char *>(&area.motion);
    for(unsigned int i=sizeof(CameraVector);i<sizeof(area.motion);++i) assert(motion[i]==0);
    assert(area.time.current==frame);
    assert(area.time.previous==static_cast<int>(static_cast<unsigned int>(frame)-1));
    float roundedFrame=static_cast<float>(frame);
    // Compare stored float representations, rather than an x87 expression
    // which may retain the integer's extra precision at INT_MAX.
    assert(!memcmp(&area.time.fraction,&roundedFrame,sizeof(roundedFrame)));
    unsigned int fractionBits;memcpy(&fractionBits,&area.time.fraction,4);
    if(frame==INT_MAX) assert(fractionBits==0x4f000000u);
    if(frame==INT_MIN) assert(fractionBits==0xcf000000u);
    assert(area.time.flags==1 && area.time.scale==&g_AnimationTimeScale);
    assert(area.flags==3 && area.damage==damage && area.accumulated==0);
    assert(area.limit==999999 && area.period==4);
}

int main()
{
    const unsigned int bytes=sizeof(SecondaryDamageAreasView)+16;
    unsigned char *buffer=static_cast<unsigned char *>(malloc(bytes));
    unsigned char *before=static_cast<unsigned char *>(malloc(bytes));
    assert(buffer && before);
    SecondaryDamageAreasView *areas=reinterpret_cast<SecondaryDamageAreasView *>(buffer);
    memset(buffer,0xa5,bytes);
    for(int i=0;i<128;++i) areas->records[i].flags=0x80000001u;
    memcpy(before,buffer,bytes);
    // Exhaustion returns the one-past pointer and does not dereference position.
    assert(CreateSecondaryCircularDamage(&areas->references,NULL,12,1.4f,15,4)==areas->records+128);
    assert(!memcmp(before,buffer,bytes));

    const int selected[]={3,127,0};
    const int frames[]={15,INT_MIN,INT_MAX};
    const int damages[]={4,-7,0};
    CameraVector position={-17.25f,91.5f,-0.0f},oldPosition=position;
    for(int example=0;example<3;++example)
    {
        const int index=selected[example];
        areas->records[index].flags=0x80000002u;
        memcpy(before,buffer,bytes);
        SecondaryDamageAreaView *result=CreateSecondaryCircularDamage(&areas->references,
            &position,-12.0f,1.4f,frames[example],damages[example]);
        assert(result==areas->records+index);
        CheckArea(*result,position,-12,1.4f,frames[example],damages[example]);
        assert(!memcmp(&position,&oldPosition,sizeof(position)));
        const unsigned int start=static_cast<unsigned int>(reinterpret_cast<unsigned char *>(result)-buffer);
        assert(!memcmp(before,buffer,start));
        assert(!memcmp(before+start+sizeof(*result),buffer+start+sizeof(*result),bytes-start-sizeof(*result)));
    }
    // Lowest free record wins even when later candidates also have bit0 clear.
    areas->records[1].flags=0;areas->records[2].flags=2;
    assert(CreateSecondaryCircularDamage(&areas->references,&position,0,-2,0,8)==areas->records+1);
    assert(areas->records[2].flags==2);
    // Native reads XYZ after clearing the chosen area: preserve this alias order.
    CameraVector zero={0,0,0};
    assert(CreateSecondaryCircularDamage(&areas->references,&areas->records[2].motion.position,
        12,1.4f,-1,4)==areas->records+2);
    CheckArea(areas->records[2],zero,12,1.4f,-1,4);
    unsigned int nanBits=0x7fc12345;float nanValue;memcpy(&nanValue,&nanBits,4);
    areas->records[4].flags=0;
    position.x=nanValue;position.z=nanValue;
    assert(CreateSecondaryCircularDamage(&areas->references,&position,nanValue,nanValue,-9,9)==areas->records+4);
    CheckArea(areas->records[4],position,nanValue,nanValue,-9,9);
    assert(g_AnimationTimeScale==0.75f);
    free(before);free(buffer);
    return 0;
}
