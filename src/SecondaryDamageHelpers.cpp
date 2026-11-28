#include "SecondaryDamageHelpers.hpp"

int SecondaryDamageTimerView::IsNewMultiple(int period)
{
    if(current!=previous && current%period==0) return 1;
    return 0;
}

void __stdcall TranslateSecondaryDamagePosition(CameraVector *out,const CameraVector *position)
{
    out->x=static_cast<float>(position->x+32.0+192.0);
    out->y=static_cast<float>(position->y+16.0);
    out->z=position->z;
}
