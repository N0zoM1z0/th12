#pragma once
#include "SceneTransition.hpp"

void __stdcall InitializeSceneTransition(SceneTransitionView *self,int kind,int duration,
    int value0,int value1,int value2,int priority);
void *__stdcall CreateStageTransition(int kind,int duration,int value0,int value1,int value2,int priority);
