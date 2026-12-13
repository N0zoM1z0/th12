#include "SessionObjectRectangleAreaService.hpp"
#include "LaserDataConstruction.hpp"

// Keep the real rectangle worker alongside the list service. Other concrete
// family entries are unresolved anchors, not executable replacement workers.
extern "C" int __stdcall SessionObjectRectangleAreaServiceProbe(LaserCurveInf *curve,
    const CameraVector *center, const CameraVector *size, unsigned int flags)
{
    int result = ApplyRectangleToSessionObjects(center, size, flags);
    return result + curve->LaserCurveInf::Slot18(center, size, flags, 1);
}
