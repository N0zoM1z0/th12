#include "SecondaryEndingController.hpp"

int __fastcall SecondaryActorEndingCallback(SecondaryActorConstructionView *)
{
    RunSecondaryEndingController();
    return 0;
}
