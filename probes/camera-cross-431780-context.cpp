#include "CameraCross431780.hpp"

// Independent vector inputs and caller output storage. No original incoming
// reference is asserted for this reviewed physical function.
extern "C" CameraVector *__stdcall CameraCross431780Probe(CameraVector *output,
    const CameraVector *left, const CameraVector *right)
{
    return CameraCross431780(output, left, right);
}
