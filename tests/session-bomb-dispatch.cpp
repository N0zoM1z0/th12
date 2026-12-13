#include "SessionOwner43c4Initialization.hpp"
#include "SessionHostState.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <stdlib.h>

int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;

namespace
{
SessionVmOwner43c4View *owner;
int selected, modeCalls, timerCalls, completed;

int Visit(SessionVmOwner43c4View *input, int mode)
{
    assert(input == owner && owner->selectionGate == 1);
    selected = mode;
    ++modeCalls;
    return completed;
}

void Reset(int gate, int primary, int secondary, int result)
{
    owner->selectionGate = gate;
    g_SessionHostPrimarySelection = primary;
    g_SessionHostSecondarySelection = secondary;
    selected = -1;
    modeCalls = timerCalls = 0;
    completed = result;
}
}

int __stdcall UpdateSessionOwner43c4Sweep(SessionVmOwner43c4View *input) { return Visit(input, 0); }
int __stdcall UpdateSessionBombMode1(SessionVmOwner43c4View *input) { return Visit(input, 1); }
int __stdcall UpdateSessionBombMode2(SessionVmOwner43c4View *input) { return Visit(input, 2); }
int __stdcall UpdateSessionBombMode3(SessionVmOwner43c4View *input) { return Visit(input, 3); }
int __stdcall UpdateSessionBombMode4(SessionVmOwner43c4View *input) { return Visit(input, 4); }
int __stdcall UpdateSessionBombMode5(SessionVmOwner43c4View *input) { return Visit(input, 5); }
int __stdcall AdvanceStageTimer(StageTimerView *timer)
{
    assert(timer == &owner->firstTime);
    ++timerCalls;
    return 0;
}

int main()
{
    owner = static_cast<SessionVmOwner43c4View *>(calloc(1, sizeof(*owner)));
    assert(owner);
    for (int mode = 0; mode < 6; ++mode)
    {
        for (int result = -1; result <= 1; ++result)
        {
            Reset(1, mode / 2, mode % 2, result);
            assert(SessionOwner43c4DrawCallback(owner) == 1);
            assert(modeCalls == 0 && timerCalls == 0 && owner->selectionGate == 1);
            assert(SessionOwner43c4UpdateCallback(owner) == 1);
            assert(modeCalls == 1 && selected == mode);
            assert(timerCalls == (result == 0 ? 1 : 0));
            assert(owner->selectionGate == (result == 0 ? 1 : 0));
            if (result != 0)
            {
                assert(SessionOwner43c4UpdateCallback(owner) == 1);
                assert(modeCalls == 1 && timerCalls == 0);
            }
        }
    }
    Reset(0, 0, 0, 0);
    assert(SessionOwner43c4UpdateCallback(owner) == 1);
    assert(modeCalls == 0 && timerCalls == 0 && owner->selectionGate == 0);
    Reset(2, 0, 0, 0);
    assert(SessionOwner43c4UpdateCallback(owner) == 1);
    assert(modeCalls == 0 && timerCalls == 1 && owner->selectionGate == 2);
    Reset(1, -1, 0, 0);
    assert(SessionOwner43c4UpdateCallback(owner) == 1);
    assert(modeCalls == 0 && timerCalls == 1 && owner->selectionGate == 1);
    Reset(1, 3, 0, 0);
    assert(SessionOwner43c4UpdateCallback(owner) == 1);
    assert(modeCalls == 0 && timerCalls == 1 && owner->selectionGate == 1);
    free(owner);
    return 0;
}
