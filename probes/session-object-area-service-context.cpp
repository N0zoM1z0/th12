#include "SessionObjectListServices.hpp"
#include "LaserDataConstruction.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// Address/ABI diagnostic only. The real area definitions are retained alongside
// the actual service, but unresolved concrete-family entries remain anchors.
extern "C" int __stdcall SessionObjectAreaServiceProbe(int family, LaserDataInf *object,
    const CameraVector *center, float radius, unsigned int flags,
    int respectProtection, void *stageStorage)
{
    new (stageStorage) StageSceneStorageView;
    int result = ApplyAreaToSessionObjects(center, radius, flags, respectProtection);
    // Qualified references retain the three supplied native slot owners without
    // constructing or replacing any native-family vtable.
    switch (family)
    {
    case 0: result += static_cast<LaserLineInf *>(object)->LaserLineInf::ApplyArea(center, radius, flags, respectProtection); break;
    case 1: result += static_cast<LaserInfiniteInf *>(object)->LaserInfiniteInf::ApplyArea(center, radius, flags, respectProtection); break;
    case 2: result += static_cast<LaserCurveInf *>(object)->LaserCurveInf::ApplyArea(center, radius, flags, respectProtection); break;
    }
    return result;
}
