#pragma once

struct SessionRetainedAnimationStorageView;

int __stdcall ExecuteSessionRetainedAnimation(SessionRetainedAnimationStorageView *);

// Native retained-animation scene tables. Script selectors and sprite bases
// occupy separate tables; the alternative stage 5/7 banks have three entries.
extern int g_RetainedCharacterScripts[3], g_RetainedStageScripts[8];
extern int g_RetainedCharacterChildScripts[3][3], g_RetainedCharacterSpriteBases[3][3];
extern int g_RetainedStageChildScripts[8][3], g_RetainedStageSpriteBases[8][3];
extern int g_RetainedStage5ChildScripts[3], g_RetainedStage5SpriteBases[3];
extern int g_RetainedStage7ChildScripts[3], g_RetainedStage7SpriteBases[3];
