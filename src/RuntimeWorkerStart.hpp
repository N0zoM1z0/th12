#pragma once
#include "RuntimeWorker.hpp"

typedef unsigned (__stdcall *RuntimeWorkerRoutine)(void *);
void __stdcall StartRuntimeWorker(RuntimeWorkerView *worker,RuntimeWorkerRoutine routine,void *context);
