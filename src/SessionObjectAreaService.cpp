#include "SessionObjectListServices.hpp"
#include "SessionLowerCleanup.hpp"
#include "LaserDataConstruction.hpp"

namespace
{
struct SessionAreaListOwnerView
{
    unsigned char unknown000[0x18];
    LaserDataInf *first;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center;
};
typedef char SessionAreaListLayout[(
    offsetof(SessionAreaListOwnerView, first) == 0x18 &&
    offsetof(SessionAreaListOwnerView, center) == 0x470) ? 1 : -1];
}

int __stdcall ApplyAreaToSessionObjects(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection)
{
    SessionAreaListOwnerView *owner =
        static_cast<SessionAreaListOwnerView *>(g_SessionOwner44f4);
    LaserDataInf *node = owner->first;
    owner->center = *center;
    int count = 0;
    while (node)
    {
        LaserDataInf *next = node->next;
        if (node->transitionState != 1)
            count += node->ApplyArea(center, radius, flags, respectProtection);
        node = next;
    }
    return count;
}
