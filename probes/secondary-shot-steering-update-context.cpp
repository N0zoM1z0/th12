#include "SecondaryShotSteeringUpdate.hpp"
#include "SecondaryShotPositionAngle.hpp"
#include "SecondaryActorNearest.hpp"
#include "SecondaryInstructionPresentation.hpp"

// Expose the real callback and retain independent calls to its native helpers.
typedef int (__fastcall *SecondaryShotUpdateCallback)(SecondaryActorReferencesView *, SecondaryShotView *);
extern "C" int __stdcall SecondaryShotSteeringUpdateProbe(SecondaryShotUpdateCallback *slot,
    SecondaryActorReferencesView *owner, SecondaryShotView *shot)
{
    *slot = UpdateSecondarySteeringShot;
    return UpdateSecondarySteeringShot(owner, shot);
}
