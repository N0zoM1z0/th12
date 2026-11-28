#include "LaserDataConstruction.hpp"
#include <string.h>

template<int Bytes> LaserExtensionStorageView<Bytes>::LaserExtensionStorageView()
{
    memset(this, 0, sizeof(*this));
}

LaserLineInf::LaserLineInf()
{
}
