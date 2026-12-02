#pragma once
#include "ReplaySessionLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SecondaryQuantizedReferencePosition.hpp"

// Native record projection; total allocation and original nominal type are open.
struct ReplayPreparationStageView
{
    unsigned char unknown000[0x0c];
    int score;
    unsigned short power,unknown012;
    int value14;
    unsigned short lives,lifeFragments,bombs,bombFragments;
    int value20,value24,value28,value2c;
    SecondaryQuantizedReferencePosition position;
    int continueCount,extendIndex;
    unsigned int referenceValue;
    int value44;
};
struct ReplayPreparationFieldsView
{
    unsigned char unknown000[0x10];
    int mode,completed;
    unsigned char unknown018[0xa0-0x18];
    ReplayLinkView<ReplayInputChunkView> *currentFrameLink;
    unsigned char unknown0a4[0x1d0-0xa4];
    unsigned int frameCounter;
    ChainElement *auxiliaryChain;
    unsigned int activeStage;
};
struct ReplayPreparationCursorView
{
    unsigned int frame,savedFrame,offset,savedOffset;
    ReplayPreparationStageView *stage;
    unsigned int reset;
};
struct ReplayPreparationSettingsView
{
    int highScore,score,power,value0c,value10,value14;
    unsigned char unknown018[0x38-0x18];
    int value38;
    unsigned char unknown03c[0x58-0x3c];
    int lives,lifeFragments,bombs,bombFragments;
    unsigned char unknown068[0x84-0x68];
    int continueCount,highScoreContinueCount,adjustment,powerLimit,step,extendIndex,value9c;
};
typedef char ReplayPreparationLayout[(
    sizeof(ReplayPreparationStageView)==0x48 &&
    offsetof(ReplayPreparationStageView,power)==0x10 &&
    offsetof(ReplayPreparationStageView,lives)==0x18 &&
    offsetof(ReplayPreparationStageView,position)==0x30 &&
    offsetof(ReplayPreparationStageView,referenceValue)==0x40 &&
    offsetof(ReplayPreparationFieldsView,currentFrameLink)==0xa0 &&
    offsetof(ReplayPreparationFieldsView,frameCounter)==0x1d0 &&
    offsetof(ReplayPreparationFieldsView,auxiliaryChain)==offsetof(ReplaySessionView,auxiliaryChain) &&
    offsetof(ReplayPreparationFieldsView,activeStage)==0x1d8 &&
    offsetof(ReplayPreparationCursorView,stage)==offsetof(ReplayFrameCursorView,unknown010) &&
    sizeof(ReplayPreparationCursorView)==offsetof(ReplayFrameCursorView,link) &&
    offsetof(ReplayPreparationSettingsView,value38)==0x38 &&
    offsetof(ReplayPreparationSettingsView,lives)==0x58 &&
    offsetof(ReplayPreparationSettingsView,continueCount)==0x84 &&
    offsetof(ReplayPreparationSettingsView,value9c)==0x9c &&
    sizeof(ReplayPreparationSettingsView)==0xa0)?1:-1];

void __cdecl PrepareRuntimeSessionReplay();
