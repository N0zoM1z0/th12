#pragma once
#include "StageScript.hpp"
#include "CameraVector.hpp"

// The predicate consumes the existing timer's first two words. The complete
// enclosing damage/shot records and original nominal class remain separate.
struct SecondaryDamageTimerView : StageTimerView
{
    int IsNewMultiple(int period);
};
typedef char SecondaryDamageTimerLayout[(sizeof(SecondaryDamageTimerView)==20 &&
    offsetof(SecondaryDamageTimerView,previous)==0 &&
    offsetof(SecondaryDamageTimerView,current)==4)?1:-1];

void __stdcall TranslateSecondaryDamagePosition(CameraVector *out,const CameraVector *position);
