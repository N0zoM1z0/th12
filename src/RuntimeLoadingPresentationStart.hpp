#pragma once
#include "MainRuntime.hpp"
#include "CameraVector.hpp"
#include "SessionStartupServices.hpp"

void __stdcall StartRuntimeLoadingPresentation(MainRuntimeView *runtime,
    const CameraVector *offset);
void __stdcall StartRuntimeLoadingPresentationB(MainRuntimeView *runtime,
    const CameraVector *offset);
void __stdcall StopRuntimeSessionWorker(MainRuntimeView *runtime);
