#include "LaserDataConstruction.hpp"
#include <string.h>

template<int Bytes> LaserExtensionStorageView<Bytes>::LaserExtensionStorageView()
{
    memset(this, 0, sizeof(*this));
}

// The infinite family's extension constructor initializes this observed float
// after its complete clear and before the two real VM member constructors.
template<> __forceinline LaserExtensionStorageView<0x208>::LaserExtensionStorageView()
{
    memset(this, 0, sizeof(*this));
    *reinterpret_cast<float *>(bytes + 0x2c) = 8.0f;
}

LaserInfiniteInf::LaserInfiniteInf()
{
}

LaserCurveInf::LaserCurveInf()
{
}
