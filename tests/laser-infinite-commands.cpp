#include "LaserInfiniteControlFields.hpp"
#include <assert.h>
#include <string.h>

namespace
{
union Storage
{
    double alignment;
    unsigned char bytes[sizeof(LaserInfiniteInf)];
};
void Run()
{
    Storage storage;
    memset(&storage, 0, sizeof(storage));
    LaserInfiniteInf *laser = reinterpret_cast<LaserInfiniteInf *>(storage.bytes);
    LaserInfiniteControlFields &fields = *reinterpret_cast<LaserInfiniteControlFields *>(laser);
    laser->firstVm.flags.value = 0xa5a5a5e7u;
    laser->transitionState = 2;
    fields.controlFlags = 0x1000;
    fields.controls[0].type = 0x200;
    fields.controls[0].values[2].integer = -17;
    fields.controls[1].type = 0x80000000u;
    fields.controls[2].type = 0x2000;
    fields.controls[3].type = 0x10000000;
    fields.controls[3].values[2].bits = 0x80000000u; // raw nonzero, even negative float zero
    fields.controls[4].type = 0x10000000;
    fields.controls[5].type = 0x12345;
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 0 && laser->protection == 0);
    fields.controls[0].concurrent = -1;
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 1 && laser->protection == -17);
    fields.controlFlags = 0;
    fields.controls[4].type = 0;
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 4 && laser->transitionState == 3);
    assert(laser->firstVm.flags.value == ((0xa5a5a5e7u & 0xffffff3f) | 0x20));
    fields.controls[4].type = 0x10000000;
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 6 && laser->firstVm.flags.value == ((0xa5a5a5e7u & 0xffffff3f) & 0xffffff1f));
    fields.controlIndex = 17;
    fields.controls[17].type = 0x200;
    fields.controls[17].values[2].bits = 0x7fc12345u;
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 18 && static_cast<unsigned int>(laser->protection) == 0x7fc12345u);
    laser->LaserInfiniteInf::Slot00();
    assert(fields.controlIndex == 18);
}
}
int main() { Run(); return 0; }
