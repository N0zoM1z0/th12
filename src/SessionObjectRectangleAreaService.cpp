#include "SessionObjectRectangleAreaService.hpp"
#include "SessionLowerCleanup.hpp"
#include "LaserDataConstruction.hpp"

namespace
{
struct RectangleAreaListView
{
    unsigned char unknown000[0x18];
    LaserDataInf *first;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center, size;
};
struct RectangleAreaNodeView
{
    unsigned char unknown000[0x7d];
    unsigned char rectangleEnabled;
};
typedef char RectangleAreaLayout[(
    offsetof(RectangleAreaListView, first) == 0x18 &&
    offsetof(RectangleAreaListView, center) == 0x470 &&
    offsetof(RectangleAreaListView, size) == 0x47c &&
    offsetof(RectangleAreaNodeView, rectangleEnabled) == 0x7d) ? 1 : -1];
}

int __stdcall ApplyRectangleToSessionObjects(const CameraVector *center,
    const CameraVector *size, unsigned int flags)
{
    RectangleAreaListView *owner =
        static_cast<RectangleAreaListView *>(g_SessionOwner44f4);
    LaserDataInf *node = owner->first;
    owner->center = *center;
    owner->size = *size;
    int count = 0;
    while (node)
    {
        LaserDataInf *next = node->next;
        if (node->transitionState != 1 &&
            reinterpret_cast<const RectangleAreaNodeView *>(node)->rectangleEnabled)
            count += node->Slot18(center, size, flags, 1);
        node = next;
    }
    return count;
}
