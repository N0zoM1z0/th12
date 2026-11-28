#include "SecondaryActorFactory.hpp"
#include "SecondaryActorStateUpdate.hpp"

// Actual creation and independent update inputs. The non-runnable diagnostic
// retains declaration-only game virtual services as explicit obligations.
extern "C" unsigned int __stdcall SecondaryActorFactoryProbe(int operation,
    const char *name,const SecondaryActorCreationParameters *parameters,
    SecondaryActorStateView *state)
{
    if(!operation) return reinterpret_cast<unsigned int>(CreateSecondaryActor(name,parameters));
    return UpdateSecondaryActorState(state);
}
