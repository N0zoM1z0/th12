#include "RuntimeSessionScore.hpp"
#include "SessionHostEvents.hpp"

extern "C" void __stdcall SessionStockAcquisitionProbe(SessionSettingsPrefixView *,int,int,
    SessionHostStorageView *,int,int,const CameraVector *,unsigned int);

// Existing stock/event graph retains independent real logical inputs.
// Never execute this diagnostic address-anchor image.
extern "C" void __stdcall RuntimeSessionScoreProbe(int operation,
    SessionSettingsPrefixView *settings,int amount,SessionHostStorageView *host,
    int code,int value,const CameraVector *position,unsigned int flags)
{
    if(operation==0)UpdateRuntimeSessionScore();
    else SessionStockAcquisitionProbe(settings,amount,operation-1,host,code,value,position,flags);
}
