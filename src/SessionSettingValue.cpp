#include "SessionLowerCleanup.hpp"
#include "SessionHostEvents.hpp"

int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *view,int amount)
{
    SessionSettingValueFieldsView *self=reinterpret_cast<SessionSettingValueFieldsView *>(view);
    int limit=self->limit;
    if(self->current>=limit)return 0;
    self->current+=amount;
    if(self->current>limit)
    {
        self->current=limit;
        DispatchSessionHostEvent(static_cast<SessionHostStorageView *>(g_SessionOwner43e4),2,0);
    }
    int current=self->current;
    int step=self->step;
    return (current-amount)/step != current/step;
}
