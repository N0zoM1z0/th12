#include "LaserDataConstruction.hpp"
#include <stdlib.h>

// Curve-family vtable slot 10h (4A06BC) releases its auxiliary and node
// buffers instead of unlinking.
int LaserCurveInf::Unlink()
{
    if (storagefa0)
    {
        free(storagefa0);
        storagefa0 = NULL;
    }
    if (nodes)
    {
        free(nodes);
        nodes = NULL;
    }
    return 0;
}
