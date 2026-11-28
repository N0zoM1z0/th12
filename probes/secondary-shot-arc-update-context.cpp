// Table installation keeps the actual fastcall callback ABI; never executed.
#include "SecondaryShots.hpp"
int __fastcall UpdateSecondaryArcShot(SecondaryActorReferencesView *owner, SecondaryShotView *shot);
typedef int (__fastcall *SecondaryShotUpdateCallback)(SecondaryActorReferencesView *, SecondaryShotView *);
extern "C" int __stdcall SecondaryShotArcUpdateProbe(SecondaryShotUpdateCallback *slot,
    SecondaryActorReferencesView *owner, SecondaryShotView *shot)
{
    *slot = UpdateSecondaryArcShot;
    return UpdateSecondaryArcShot(owner, shot);
}
