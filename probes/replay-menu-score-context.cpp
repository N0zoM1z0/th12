#include "ReplayMenuScore.hpp"
#include "SessionHostState.hpp"

// Dynamic inputs reach the owned initializer and selection provider. Never run.
extern "C" void __stdcall ReplayMenuScoreProbe(SessionReplayOwnerView *self,
    MenuSelectionView *selection,int amount,int operation)
{
    if(operation)MoveMenuSelection(selection,amount);
    else InitializeReplayMenuScore(self);
}
