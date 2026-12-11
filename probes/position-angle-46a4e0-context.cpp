#include "PositionAngle46A4E0.hpp"
#include "CameraVector.hpp"

// Independent vector inputs; no original caller or nominal owner is claimed.
extern "C" float __stdcall PositionAngle46A4E0Probe(const CameraVector *origin,
    const CameraVector *targets, int index)
{
    return PositionAngle46A4E0(origin, targets + index);
}
