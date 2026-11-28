#include "LaserFamilyInitialization.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// Actual new-expression and virtual initializer form, with real VM array
// construction retaining its address ABI. Unresolved concrete entries/data
// are diagnostic anchors; never execute this image as a game or test fixture.
extern "C" LaserDataInf *__stdcall LaserFamilyInitializationProbe(int family,
    const void *settings, void *stageStorage)
{
    new (stageStorage) StageSceneStorageView;
    LaserDataInf *object;
    switch (family)
    {
    case 1: object = new LaserInfiniteInf; break;
    case 2: object = new LaserCurveInf; break;
    default: return 0;
    }
    object->Slot04(settings);
    return object;
}
