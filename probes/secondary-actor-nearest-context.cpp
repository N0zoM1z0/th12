#include "SecondaryActorNearest.hpp"
#include "CameraVector.hpp"
#include <stddef.h>

// The reviewed 407B80 caller uses the position at object+4h and writes
// the selected actor to object+A8h. Its other fields remain unclassified.
struct SecondaryActorNearestProbeView
{
    unsigned int unknown000;
    CameraVector position;
    unsigned char unknown010[0xa8 - 0x10];
    SecondaryActorConstructionView *tracked;
};
typedef char SecondaryActorNearestProbeLayout[
    offsetof(SecondaryActorNearestProbeView, tracked) == 0xa8 ? 1 : -1];

extern "C" void __stdcall SecondaryActorNearestProbe(
    SecondaryActorNearestProbeView *object, float radius)
{
    object->tracked = FindNearestSecondaryActor(&object->position, radius);
}
