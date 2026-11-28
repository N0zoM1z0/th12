#pragma once
#include "SecondaryShots.hpp"

typedef int (__fastcall *SecondaryShotUpdateCallback)(SecondaryActorReferencesView *,
    SecondaryShotView *);
typedef int (__fastcall *SecondaryShotHitCallback)(SecondaryActorReferencesView *,
    SecondaryShotView *,const CameraVector *);
struct SecondaryShotDescriptor
{
    signed char interval;
    unsigned char unknown001;
    short damage;
    float offsetX,offsetY,width,height,angle,speed;
    signed char emitter;
    unsigned char type;
    short script,hitScript,sound;
    SecondaryShotCreateCallback create;
    SecondaryShotUpdateCallback update;
    void *otherCallback;
    SecondaryShotHitCallback hit;
};
struct SecondaryShotEmitterView
{
    int x,y;
    unsigned char unknown008[0x4c-8];
    float angle;
    unsigned char unknown050[0xe4-0x50];
};
typedef char SecondaryShotFactoryLayout[(
    offsetof(SecondaryShotDescriptor,damage)==2 &&
    offsetof(SecondaryShotDescriptor,width)==0xc &&
    offsetof(SecondaryShotDescriptor,angle)==0x14 &&
    offsetof(SecondaryShotDescriptor,speed)==0x18 &&
    offsetof(SecondaryShotDescriptor,emitter)==0x1c &&
    offsetof(SecondaryShotDescriptor,type)==0x1d &&
    offsetof(SecondaryShotDescriptor,script)==0x1e &&
    offsetof(SecondaryShotDescriptor,sound)==0x22 &&
    offsetof(SecondaryShotDescriptor,create)==0x24 &&
    offsetof(SecondaryShotDescriptor,hit)==0x30 &&
    sizeof(SecondaryShotDescriptor)==0x34 &&
    offsetof(SecondaryShotEmitterView,angle)==0x4c &&
    sizeof(SecondaryShotEmitterView)==0xe4)?1:-1];

// These are indexed projections of the existing owner, not new emitter/beam
// globals or a claim about the complete allocation or legal descriptor domain.
inline SecondaryShotEmitterView &SecondaryShotEmitter(SecondaryActorReferencesView *owner,int index)
{
    return *reinterpret_cast<SecondaryShotEmitterView *>(
        reinterpret_cast<unsigned char *>(owner)+0x81d8+index*0xe4);
}
inline int &SecondaryShotBeamActive(SecondaryActorReferencesView *owner,int index)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(owner)+0xc430+index*4);
}

int __stdcall CreateSecondaryShot(SecondaryActorReferencesView *owner,
    const CameraVector *position,SecondaryShotDescriptor *descriptor,int argument);
