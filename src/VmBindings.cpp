#include "VmBindings.hpp"
#include <stdlib.h>

VmBindingBlockView::~VmBindingBlockView()
{
    if (storage010) { free(storage010); storage010 = 0; }
    if (storage014) { free(storage014); storage014 = 0; }
    for (int i = 0; i < static_cast<int>(static_cast<unsigned int>(count) - 1); ++i)
    {
        unsigned int *slot = &ids[i];
        if (*slot)
        {
            AnimationBindingVmView *vm = FindVmForBinding(*slot);
            if (vm)
            {
                vm->flags |= 0x10000000;
                if (!vm->marker018)
                    for (AnimationBindingNodeView *node = vm->related; node; node = node->next)
                        node->vm->flags |= 0x10000000;
            }
        }
        *slot = 0;
    }
    if (ids) { free(ids); ids = 0; }
    if (storage00c) { free(storage00c); storage00c = 0; }
}
