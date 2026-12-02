#include "SecondaryShotConfiguration.hpp"
#include "ResourceFile.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int __fastcall Create0(SecondaryActorReferencesView *,SecondaryShotView *,int) { return 0; }
int __fastcall Create1(SecondaryActorReferencesView *,SecondaryShotView *,int) { return 1; }
int __fastcall Update0(SecondaryActorReferencesView *,SecondaryShotView *) { return 0; }
int __fastcall Update1(SecondaryActorReferencesView *,SecondaryShotView *) { return 1; }
int __fastcall Hit0(SecondaryActorReferencesView *,SecondaryShotView *,const CameraVector *) { return 0; }
int __fastcall Hit1(SecondaryActorReferencesView *,SecondaryShotView *,const CameraVector *) { return 1; }
int other0,other1;
SecondaryShotCreateCallback g_SecondaryShotCreateCallbacks[] = {Create0,Create1};
SecondaryShotUpdateCallback g_SecondaryShotUpdateCallbacks[] = {Update0,Update1};
void *g_SecondaryShotOtherCallbacks[] = {&other0,&other1};
SecondaryShotHitCallback g_SecondaryShotHitCallbacks[] = {Hit0,Hit1};

static unsigned char *loaded;
static SecondaryShotConfigurationOwner owner;
static SecondaryShotConfiguration *previous;
static int loads;
static const char filename[] = "fixture.sht";
unsigned char *__stdcall LoadResourceFile(const char *name,unsigned int *size,int disk)
{
    assert(name==filename && size==0 && disk==0);
    assert(owner.data==previous);
    ++loads;
    return loaded;
}
union Block { unsigned int alignment; unsigned char bytes[0x500]; } block;
static void Prepare(unsigned short count)
{
    memset(block.bytes,0xa5,sizeof(block.bytes));
    memcpy(block.bytes+2,&count,sizeof(count));
    previous=reinterpret_cast<SecondaryShotConfiguration *>(0x12345678u);
    memset(&owner,0x5a,sizeof(owner)); owner.data=previous;
    loaded=block.bytes; loads=0;
}
static SecondaryShotDescriptor *Descriptor(unsigned int offset,int interval,int index)
{
    SecondaryShotDescriptor *d=reinterpret_cast<SecondaryShotDescriptor *>(block.bytes+offset);
    d->interval=static_cast<signed char>(interval);
    d->create=reinterpret_cast<SecondaryShotCreateCallback>(index);
    d->update=reinterpret_cast<SecondaryShotUpdateCallback>(1-index);
    d->otherCallback=reinterpret_cast<void *>(index);
    d->hit=reinterpret_cast<SecondaryShotHitCallback>(1-index);
    return d;
}
static void ResolveExpected(unsigned char *expected,unsigned int offset,int index)
{
    SecondaryShotDescriptor *d=reinterpret_cast<SecondaryShotDescriptor *>(expected+offset);
    d->create=g_SecondaryShotCreateCallbacks[index];
    d->update=g_SecondaryShotUpdateCallbacks[1-index];
    d->otherCallback=g_SecondaryShotOtherCallbacks[index];
    d->hit=g_SecondaryShotHitCallbacks[1-index];
}
static void CheckOwner()
{
    assert(loads==1);
    for (unsigned int i=0;i<offsetof(SecondaryShotConfigurationOwner,data);++i)
        assert(reinterpret_cast<unsigned char *>(&owner)[i]==0x5a);
}
int main()
{
    Prepare(0); loaded=0;
    assert(LoadSecondaryShotConfiguration(&owner,filename)==-1 && owner.data==0);
    CheckOwner();

    Prepare(0);
    Block expected=block;
    assert(LoadSecondaryShotConfiguration(&owner,filename)==0);
    assert(owner.data==reinterpret_cast<SecondaryShotConfiguration *>(block.bytes));
    assert(memcmp(block.bytes,expected.bytes,sizeof(block.bytes))==0); CheckOwner();

    Prepare(2);
    unsigned int offsets[]={0x300,0x400};
    memcpy(block.bytes+0x268,&offsets[0],4); memcpy(block.bytes+0x270,&offsets[1],4);
    Descriptor(0x300,0,0); Descriptor(0x334,127,1); Descriptor(0x368,-1,-1);
    Descriptor(0x400,-128,-1);
    expected=block;
    SecondaryShotDescriptor *first=reinterpret_cast<SecondaryShotDescriptor *>(block.bytes+0x300);
    SecondaryShotDescriptor *second=reinterpret_cast<SecondaryShotDescriptor *>(block.bytes+0x400);
    memcpy(expected.bytes+0x268,&first,4); memcpy(expected.bytes+0x270,&second,4);
    ResolveExpected(expected.bytes,0x300,0); ResolveExpected(expected.bytes,0x334,1);
    assert(LoadSecondaryShotConfiguration(&owner,filename)==0);
    assert(memcmp(block.bytes,expected.bytes,sizeof(block.bytes))==0); CheckOwner();
    puts("secondary shot configuration source examples passed");
    return 0;
}
