#pragma once
#include "MainRuntime.hpp"
#include "RuntimeWorker.hpp"
#include "RuntimeSessionWorker.hpp"

struct RuntimeSessionWorkerFieldsView
{
    unsigned char unknown000[0x7f0];
    RuntimeWorkerView worker;
};
typedef char RuntimeSessionWorkerFieldsLayout[(
    offsetof(RuntimeSessionWorkerFieldsView,worker)==0x7f0 &&
    sizeof(RuntimeSessionWorkerFieldsView)==0x80c)?1:-1];
int __cdecl LaunchRuntimeSessionWorker();
