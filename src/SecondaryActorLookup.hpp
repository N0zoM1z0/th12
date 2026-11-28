#pragma once

struct SecondaryActorConstructionView;

int __fastcall SecondaryActorIdExists(unsigned int id);
SecondaryActorConstructionView *__fastcall FindSecondaryActorById(unsigned int id);
