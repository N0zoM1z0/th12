#include "SecondarySpecialDamageDispatch.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SessionSettingsPrefixView g_SessionSettings;
void *g_SessionOwner43c4;

static int Check(unsigned int primary,unsigned int secondary,
    const CameraVector *position,const CameraVector *size)
{
    SecondarySpecialDamageSettingsView &settings=
        *reinterpret_cast<SecondarySpecialDamageSettingsView *>(&g_SessionSettings);
    settings.primary=primary;settings.secondary=secondary;
    SessionSettingsPrefixView oldSettings=g_SessionSettings;
    unsigned char oldOwner[sizeof(SessionVmOwner43c4View)];
    memcpy(oldOwner,g_SessionOwner43c4,sizeof(oldOwner));
    void *oldGlobal=g_SessionOwner43c4;
    int damage=ComputeSecondarySpecialDamage(position,size);
    assert(!memcmp(oldOwner,g_SessionOwner43c4,sizeof(oldOwner)));
    assert(!memcmp(&oldSettings,&g_SessionSettings,sizeof(oldSettings)));
    assert(g_SessionOwner43c4==oldGlobal);
    return damage;
}

int main()
{
    // Prepared data for the observed reads, not reconstructed session startup.
    g_SessionOwner43c4=malloc(sizeof(SessionVmOwner43c4View));
    assert(g_SessionOwner43c4);
    memset(g_SessionOwner43c4,0xa5,sizeof(SessionVmOwner43c4View));
    memset(&g_SessionSettings,0x5a,sizeof(g_SessionSettings));
    SessionVmOwner43c4View *session=static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    SecondarySpecialDamageView *damage=static_cast<SecondarySpecialDamageView *>(g_SessionOwner43c4);
    damage->time.previous=59;damage->time.current=60;damage->time.fraction=120;
    damage->x=damage->y=0;
    session->selectionGate=0;
    for(unsigned int i=0;i<8;++i) assert(Check(0,i,NULL,NULL)==0);
    session->selectionGate=-1;
    assert(Check(0,0,NULL,NULL)==0 && Check(0,1,NULL,NULL)==0);
    assert(Check(0,5,NULL,NULL)==0 && Check(0,6,NULL,NULL)==0);
    assert(Check(0,0xffffffffu,NULL,NULL)==0);
    CameraVector position={0,-100,99},size={0,0,-99};
    const int first[]={0,0,70,16,0,0};
    for(unsigned int index=0;index<6;++index)
        assert(Check(index/2,index%2,&position,&size)==first[index]);
    position.y=0;
    const int second[]={0,0,50,16,14,0};
    for(unsigned int j=0;j<6;++j) assert(Check(0,j,&position,&size)==second[j]);
    // The unsigned selector is the original wrapping LEA plus unsigned guard.
    assert(Check(0x80000001u,0,&position,&size)==50);
    assert(Check(0xffffffffu,5,&position,NULL)==16);
    assert(Check(0xffffffffu,6,&position,NULL)==14);
    assert(Check(0x80000000u,0,NULL,NULL)==0);
    damage->time.previous=60;
    assert(Check(1,0,NULL,NULL)==0);
    damage->time.current=29;
    assert(Check(1,1,NULL,NULL)==0);
    free(g_SessionOwner43c4);
    return 0;
}
