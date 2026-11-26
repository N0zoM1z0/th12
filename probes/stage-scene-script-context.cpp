#include "StageSceneScript.hpp"
// Dynamic script and frame data reach the ordinary interpreter interface.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall StageSceneScriptProbe(StageSceneStorageView *stage)
{
    return ExecuteStageSceneScript(stage);
}
