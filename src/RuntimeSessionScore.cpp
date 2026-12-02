#include "RuntimeSessionScore.hpp"
#include "SessionHostEvents.hpp"

void GrantSessionLife(SessionSettingsPrefixView *);

namespace
{
__forceinline RuntimeSessionScoreSettingsView &Settings()
{return *reinterpret_cast<RuntimeSessionScoreSettingsView *>(&g_SessionSettings);}
__forceinline int ScoreDifference(int left,int right)
{return static_cast<int>(static_cast<unsigned int>(left)-static_cast<unsigned int>(right));}
}

void __cdecl UpdateRuntimeSessionScore()
{
    int score=Settings().score;
    SessionHostStorageView *self=static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    RuntimeSessionScoreHostView &host=*reinterpret_cast<RuntimeSessionScoreHostView *>(self);
    if(score!=host.score)
    {
        int step=ScoreDifference(score,host.score)/32;
        if(step>=0x8d55e)step=0x8d55e;
        else if(!step)step=1;
        if(host.step<step)host.step=step;
        if(host.step>ScoreDifference(Settings().score,host.score))
            host.step=ScoreDifference(Settings().score,host.score);
        host.score+=host.step;
        if(host.score>=Settings().score)host.step=0;
    }
    if(Settings().highScore<host.score)
    {
        Settings().highScore=host.score;
        Settings().highScoreContinueCount=Settings().continueCount;
        g_StageResourceFlags|=4u;
        if(!(g_StageResourceFlags&4u))DispatchSessionHostEvent(self,3,0);
    }
    if(!(self->flags&0x20u))
    {
        if(Settings().difficulty!=4)
        {
            if(host.score<g_SessionExtendThresholds[Settings().extendIndex])return;
        }
        else if(host.score<g_SessionExtraExtendThresholds[Settings().extendIndex])return;
        GrantSessionLife(&g_SessionSettings);
        ++Settings().extendIndex;
    }
}
