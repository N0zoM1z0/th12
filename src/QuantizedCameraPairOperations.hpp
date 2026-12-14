#pragma once
#include "SecondaryQuantizedReferencePosition.hpp"
#include "CameraVector.hpp"

// Physical two-integer coordinate pair; original nominal declaration is unknown.
typedef SecondaryQuantizedReferencePosition QuantizedCameraPair;

void __stdcall ConvertQuantizedCameraPair(CameraVector *result, const QuantizedCameraPair *source);
QuantizedCameraPair *__stdcall AccumulateQuantizedCameraPair(QuantizedCameraPair *result, QuantizedCameraPair *value, const QuantizedCameraPair *offset);
int __stdcall IsQuantizedCameraPairNonzero(const QuantizedCameraPair *value);
QuantizedCameraPair *__stdcall SubtractQuantizedCameraPairs(QuantizedCameraPair *result, const QuantizedCameraPair *left, const QuantizedCameraPair *right);
QuantizedCameraPair *__stdcall MultiplyQuantizedCameraPair(QuantizedCameraPair *result, const QuantizedCameraPair *source, int factor);
QuantizedCameraPair *__stdcall DivideQuantizedCameraPairBy100(QuantizedCameraPair *result, const QuantizedCameraPair *source);
