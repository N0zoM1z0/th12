#include "RuntimeDeviceCreation.hpp"
#include "DeviceInitialization.hpp"
#include "RuntimeDeviceState.hpp"
#include "Camera.hpp"
#include "ErrorLog.hpp"

extern "C" int __stdcall RuntimeDeviceCreationProbe(int operation, LogBufferView *log,
    ErrorLogBufferView *error, const char *format, int number, float angle)
{
    switch (operation)
    {
    case 0: return CreateRuntimeDevice();
    case 1: AppendLog(log, format, number); return 0;
    case 2: AppendErrorLog(error, format, number); return 0;
    case 3: return static_cast<int>(CameraTangent(angle));
    case 4: InitializeRuntimeDeviceState(); return 0;
    default: ResetMainViewport(); return 0;
    }
}
