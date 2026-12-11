#pragma once

struct SceneAnimationVmView;

// The wildcard excludes the root unless its own script ID equals -1.
SceneAnimationVmView *__stdcall FindRelatedAnimationVmByScript(SceneAnimationVmView *root, int script);
