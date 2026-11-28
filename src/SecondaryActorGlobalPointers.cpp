#include "SecondaryActorGlobals.hpp"

int *SecondaryActorConstructionView::GlobalIntPointer(int reference)
{
    switch(reference)
    {
    case -9985: return &SecondaryVariables(this).integers[0];
    case -9984: return &SecondaryVariables(this).integers[1];
    case -9983: return &SecondaryVariables(this).integers[2];
    case -9982: return &SecondaryVariables(this).integers[3];
    case -9949: return &SecondaryMasterVariables().values[0];
    case -9948: return &SecondaryMasterVariables().values[1];
    case -9947: return &SecondaryMasterVariables().values[2];
    case -9943: return &SecondaryVariables(SecondarySelectedActor()).integers[0];
    case -9942: return &SecondaryVariables(SecondarySelectedActor()).integers[1];
    case -9941: return &SecondaryVariables(SecondarySelectedActor()).integers[2];
    case -9940: return &SecondaryVariables(SecondarySelectedActor()).integers[3];
    default: return NULL;
    }
}

float *SecondaryActorConstructionView::GlobalFloatPointer(int reference)
{
    switch(reference)
    {
    case -9981: return &SecondaryVariables(this).reals[0];
    case -9980: return &SecondaryVariables(this).reals[1];
    case -9979: return &SecondaryVariables(this).reals[2];
    case -9978: return &SecondaryVariables(this).reals[3];
    case -9935: return &SecondaryVariables(this).reals[4];
    case -9934: return &SecondaryVariables(this).reals[5];
    case -9933: return &SecondaryVariables(this).reals[6];
    case -9932: return &SecondaryVariables(this).reals[7];
    case -9939: return &SecondaryVariables(SecondarySelectedActor()).reals[0];
    case -9938: return &SecondaryVariables(SecondarySelectedActor()).reals[1];
    case -9937: return &SecondaryVariables(SecondarySelectedActor()).reals[2];
    case -9936: return &SecondaryVariables(SecondarySelectedActor()).reals[3];
    default: return NULL;
    }
}
