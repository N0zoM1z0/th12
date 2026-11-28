#include "SessionLaserFactory.hpp"
#include "LaserDataConstruction.hpp"
#include "SessionLowerCleanup.hpp"

namespace
{
struct LaserFactoryOwnerView
{
    unsigned char unknown000[0x464];
    LaserDataInf *last;
    int count;
    unsigned int serial;
};
struct LaserFactoryIdView
{
    unsigned char unknown000[0x80];
    unsigned int id;
};
typedef char LaserFactoryLayout[(
    offsetof(LaserFactoryOwnerView, count) == 0x468 &&
    offsetof(LaserFactoryOwnerView, serial) == 0x46c &&
    offsetof(LaserFactoryIdView, id) == 0x80) ? 1 : -1];
}

unsigned int __stdcall CreateSessionLaser(int family, const void *settings)
{
    LaserFactoryOwnerView *owner = static_cast<LaserFactoryOwnerView *>(g_SessionOwner44f4);
    if (owner->count >= 256) return 0;
    ++owner->serial;
    if (static_cast<int>(owner->serial) < 0x10000) owner->serial = 0x10000;
    LaserDataInf *object;
    switch (family)
    {
    case 0: object = new LaserLineInf; break;
    case 1: object = new LaserInfiniteInf; break;
    case 2: object = new LaserCurveInf; break;
    default: return owner->serial;
    }
    reinterpret_cast<LaserFactoryIdView *>(object)->id = owner->serial;
    object->previous = owner->last;
    owner->last->next = object;
    ++owner->count;
    owner->last = object;
    object->Slot04(settings);
    return owner->serial;
}
