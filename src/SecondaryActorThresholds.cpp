#include "SecondaryActorThresholds.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"

namespace
{
// Native accesses a timer, a complete flag word and the following word of the
// existing C0h distortion owner. This is a prefix projection, not new storage.
struct ThresholdDistortionView
{
    unsigned char unknown000[0x24];
    StageTimerView time;
    unsigned char unknown038[0x7c-0x38];
    unsigned int flags, value080;
};
}

const char *__stdcall SelectSecondaryActorThresholdScript(SecondaryActorConstructionView *self)
{
    SecondaryActorConstructionState &state=self->state;
    int value=state.counter.value;
    state.counter.unknown008=value;
    state.counter.baseline=0;
    for(unsigned int i=0;i<8;++i)
    {
        SecondaryConstructionSlot &slot=state.slots[i];
        if(slot.lifeThreshold>=0)
        {
            state.counter.unknown008=static_cast<int>(static_cast<unsigned int>(value)-slot.lifeThreshold);
            state.counter.baseline=slot.lifeThreshold;
            if(value<=slot.lifeThreshold)
            {
                state.counter.value=slot.lifeThreshold;
                slot.lifeThreshold=-1;
                state.frame.ResetFrame(-1);
                state.flags&=~0x800000u;
                return slot.lifeScript;
            }
            break;
        }
    }
    for(unsigned int i=0;i<8;++i)
    {
        SecondaryConstructionSlot &slot=state.slots[i];
        if(slot.lifeThreshold>=0 && slot.frameLimit>0)
        {
            int remaining=static_cast<int>(static_cast<unsigned int>(slot.frameLimit)-state.frame.current);
            int seconds=remaining/60;
            int fraction=(remaining%60)*100/60;
            SessionHostLoadedFieldsView *host=static_cast<SessionHostLoadedFieldsView *>(g_SessionOwner43e4);
            host->stateIndex0=seconds>99?99:seconds;
            host->unknown6d3c=static_cast<unsigned int>(seconds>99?99:fraction);
            if(state.frame.current<slot.frameLimit) return 0;
            state.counter.value=slot.lifeThreshold;
            slot.lifeThreshold=-1;
            state.frame.ResetFrame(-1);
            state.flags|=0x800000;
            ThresholdDistortionView *gate=reinterpret_cast<ThresholdDistortionView *>(g_StageDistortionGate);
            if(!(gate->flags&8))
            {
                if(gate->flags&1)
                {
                    if(gate->time.current>=60)
                    {
                        gate->value080=0;
                        gate->flags&=~0x22u;
                    }
                    else if(static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
                        gate->flags|=0x20;
                }
                g_SecondaryMaster->value018=0;
            }
            return slot.frameScript;
        }
    }
    return 0;
}
