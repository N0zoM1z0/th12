#include "LaserInfiniteControlFields.hpp"

void LaserInfiniteInf::Slot00()
{
    LaserInfiniteControlFields &fields = *reinterpret_cast<LaserInfiniteControlFields *>(this);
    while (fields.controlIndex < 18)
    {
        int index = fields.controlIndex;
        const SessionActorEmissionControl &control = fields.controls[index];
        unsigned int type = control.type;
        if (!type) return;
        if (!control.concurrent && fields.controlFlags) return;
        if (type == 0x80000000u)
        {
            fields.controlIndex = index + 1;
        }
        else if (type == 0x200)
        {
            protection = control.values[2].integer;
            fields.controlIndex = index + 1;
        }
        else if (type == 0x2000)
        {
            transitionState = 3;
            fields.controlIndex = index + 1;
        }
        else if (type == 0x10000000)
        {
            if (control.values[2].integer)
            {
                firstVm.flags.value = (firstVm.flags.value & 0xffffff3f) | 0x20;
                ++fields.controlIndex;
            }
            else
            {
                firstVm.flags.value &= 0xffffff1f;
                ++fields.controlIndex;
            }
        }
        else fields.controlIndex = index + 1;
    }
}
