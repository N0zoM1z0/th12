#include "SecondaryDamageAreas.hpp"

// Actual independent owner/data arguments; this diagnostic image is not run.
extern "C" SecondaryDamageAreaView *__stdcall SecondaryDamageAreasProbe(
    SecondaryActorReferencesView *owner,const CameraVector *position,
    float radius,float scalar,int frame,int damage)
{
    return CreateSecondaryCircularDamage(owner,position,radius,scalar,frame,damage);
}
