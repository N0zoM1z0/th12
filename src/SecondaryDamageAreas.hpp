#pragma once
#include "SecondaryActorLifetime.hpp"
#include "SecondaryMotion.hpp"
#include "StageScript.hpp"

struct SecondaryDamageAreaView
{
    float radius,scalar,angle;
    unsigned int unknown00c;
    float width,height;
    SecondaryMotionView motion;
    StageTimerView time;
    int damage,accumulated,limit,period;
    unsigned int flags;
};
// Extends the existing physical reference prefix, without a new global or a
// claim that this is the complete original allocation or nominal class.
struct SecondaryDamageAreasView
{
    SecondaryActorReferencesView references;
    SecondaryDamageAreaView records[128];
};
typedef char SecondaryDamageAreaLayout[(
    offsetof(SecondaryDamageAreaView,width)==0x10 &&
    offsetof(SecondaryDamageAreaView,motion)==0x18 &&
    offsetof(SecondaryDamageAreaView,time)==0x4c &&
    offsetof(SecondaryDamageAreaView,damage)==0x60 &&
    offsetof(SecondaryDamageAreaView,accumulated)==0x64 &&
    offsetof(SecondaryDamageAreaView,limit)==0x68 &&
    offsetof(SecondaryDamageAreaView,period)==0x6c &&
    offsetof(SecondaryDamageAreaView,flags)==0x70 &&
    sizeof(SecondaryDamageAreaView)==0x74 &&
    offsetof(SecondaryDamageAreasView,records)==0x8988 &&
    sizeof(SecondaryDamageAreasView)==0xc388)?1:-1];

SecondaryDamageAreaView *__stdcall CreateSecondaryCircularDamage(
    SecondaryActorReferencesView *owner,const CameraVector *position,
    float radius,float scalar,int frame,int damage);
