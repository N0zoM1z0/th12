#pragma once
#include "StageSceneStorage.hpp"

StageSceneStorageView *__stdcall DeleteStageSceneStorage(StageSceneStorageView *stage);
void __stdcall ReleaseStageSceneStorage(StageSceneStorageView *stage);
int __stdcall LoadStageSceneStorageChecked(StageSceneStorageView *stage, const char *filename);
