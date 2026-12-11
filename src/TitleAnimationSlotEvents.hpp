#pragma once

struct TitleSceneView;

void __stdcall SignalTitleRootRelatedAnimation(TitleSceneView *scene, int script);
void __stdcall SignalAndExecuteTitleSlotRelatedAnimation(TitleSceneView *scene, int slot,
    int script, short event);
