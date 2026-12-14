#include "QuantizedCameraPairOperations.hpp"

void __stdcall ConvertQuantizedCameraPair(CameraVector *result, const QuantizedCameraPair *source)
{
    result->x = static_cast<float>(source->x * 0.0078125);
    result->y = static_cast<float>(source->y * 0.0078125);
    result->z = 0.0f;
}

QuantizedCameraPair *__stdcall AccumulateQuantizedCameraPair(QuantizedCameraPair *result, QuantizedCameraPair *value, const QuantizedCameraPair *offset)
{
    value->x = static_cast<int>(static_cast<unsigned int>(value->x) + offset->x);
    value->y = static_cast<int>(static_cast<unsigned int>(value->y) + offset->y);
    const int y = value->y;
    const int x = value->x;
    result->x = x;
    result->y = y;
    return result;
}

int __stdcall IsQuantizedCameraPairNonzero(const QuantizedCameraPair *value)
{
    return value->x != 0 || value->y != 0;
}

QuantizedCameraPair *__stdcall SubtractQuantizedCameraPairs(QuantizedCameraPair *result, const QuantizedCameraPair *left, const QuantizedCameraPair *right)
{
    QuantizedCameraPair difference = {
        static_cast<int>(static_cast<unsigned int>(left->x) - right->x),
        static_cast<int>(static_cast<unsigned int>(left->y) - right->y)
    };
    *result = difference;
    return result;
}

QuantizedCameraPair *__stdcall MultiplyQuantizedCameraPair(QuantizedCameraPair *result, const QuantizedCameraPair *source, int factor)
{
    QuantizedCameraPair scaled = {
        static_cast<int>(static_cast<unsigned int>(source->x) * factor),
        static_cast<int>(static_cast<unsigned int>(source->y) * factor)
    };
    *result = scaled;
    return result;
}

QuantizedCameraPair *__stdcall DivideQuantizedCameraPairBy100(QuantizedCameraPair *result, const QuantizedCameraPair *source)
{
    const int x = source->x;
    const int y = source->y;
    result->x = x / 100;
    result->y = y / 100;
    return result;
}
