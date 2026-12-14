#include "QuantizedCameraPairOperations.hpp"

extern "C" int __stdcall QuantizedCameraPairOperationsProbe(int operation,
    CameraVector *vector, QuantizedCameraPair *result, QuantizedCameraPair *value,
    const QuantizedCameraPair *source, int factor)
{
    switch (operation)
    {
    case 0: ConvertQuantizedCameraPair(vector, source); break;
    case 1: return AccumulateQuantizedCameraPair(result, value, source)->x;
    case 2: return IsQuantizedCameraPairNonzero(source);
    case 3: return SubtractQuantizedCameraPairs(result, value, source)->x;
    case 4: return MultiplyQuantizedCameraPair(result, value, factor)->x;
    default: return DivideQuantizedCameraPairBy100(result, source)->x;
    }
    return 0;
}
