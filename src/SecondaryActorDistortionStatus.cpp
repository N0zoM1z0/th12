#include "SecondaryActorServices.hpp"
#include "StageSceneObjects.hpp"

namespace
{
// This native query reads a full word at +7C. The existing Stage projection
// exposes only its low flag byte; both are views of the same C0h owner.
struct DistortionStatusView
{
    unsigned char unknown000[0x7c];
    unsigned int flags;
};
}

int __cdecl SecondaryActorDistortionStatus()
{
    const DistortionStatusView *self =
        reinterpret_cast<const DistortionStatusView *>(g_StageDistortionGate);
    if ((self->flags & 1) && (self->flags & 0x20)) return 1;
    return 0;
}
