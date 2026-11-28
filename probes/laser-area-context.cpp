#include "LaserDataConstruction.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// ABI/address comparison only. Missing concrete virtual/data providers remain
// explicit address anchors; this diagnostic image must never be executed.
extern "C" int __stdcall LaserAreaProbe(int family, LaserDataInf *object,
    const CameraVector *center, float radius, unsigned int flags,
    int respectProtection, void *stageStorage)
{
    new (stageStorage) StageSceneStorageView;
    switch (family)
    {
    case 0: return static_cast<LaserLineInf *>(object)->LaserLineInf::ApplyArea(
        center, radius, flags, respectProtection);
    case 1: return static_cast<LaserInfiniteInf *>(object)->LaserInfiniteInf::ApplyArea(
        center, radius, flags, respectProtection);
    case 2: return static_cast<LaserCurveInf *>(object)->LaserCurveInf::ApplyArea(
        center, radius, flags, respectProtection);
    }
    return 0;
}
