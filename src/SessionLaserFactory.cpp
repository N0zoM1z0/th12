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

unsigned int SessionLaserFactorySettingsView::CreateSessionLaser(int family) const
{
    LaserFactoryOwnerView *owner = static_cast<LaserFactoryOwnerView *>(g_SessionOwner44f4);
    // Capacity rejection precedes serial allocation in the native body.
    if (owner->count >= 256) return 0;
    ++owner->serial;
    if (static_cast<int>(owner->serial) < 0x10000) owner->serial = 0x10000;
    // Invalid family values still consume the serial, but do not allocate or
    // publish an object. This ordering is observable in the native function.
    LaserDataInf *object;
    switch (family)
    {
    case 0: object = new LaserLineInf; break;
    case 1: object = new LaserInfiniteInf; break;
    case 2: object = new LaserCurveInf; break;
    default: return owner->serial;
    }
    reinterpret_cast<LaserFactoryIdView *>(object)->id = owner->serial;
    // Publish only after construction, then invoke the concrete virtual
    // initializer on the newly linked object.
    LaserDataInf *previous = owner->last;
    object->previous = previous;
    previous->next = object;
    ++owner->count;
    owner->last = object;
    object->Slot04(this);
    return owner->serial;
}
