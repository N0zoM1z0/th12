#include "LaserDataConstruction.hpp"
#include <string.h>

LaserDataInf::LaserDataInf()
{
    memset(this, 0, sizeof(*this));
    firstTime.SetFrame(-1);
}

