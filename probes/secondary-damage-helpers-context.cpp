#include "SecondaryDamageHelpers.hpp"

// Independent actual data/period inputs. This address-anchor image is never run.
extern "C" int __stdcall SecondaryDamageHelpersProbe(int operation,
    SecondaryDamageTimerView *time,int period,CameraVector *out,const CameraVector *position)
{
    if(operation) return time->IsNewMultiple(period);
    TranslateSecondaryDamagePosition(out,position);return 0;
}
