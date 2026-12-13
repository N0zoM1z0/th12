#include "LaserDataConstruction.hpp"
#include "StageSceneStorage.hpp"
#include <new>

extern "C" int __stdcall LaserCurveRectangleAreaProbe(LaserCurveInf *object,
    const CameraVector *center, const CameraVector *size,
    unsigned int flags, int respectProtection, void *stageStorage)
{
    new (stageStorage) StageSceneStorageView;
    return object->LaserCurveInf::Slot18(center, size, flags, respectProtection);
}
