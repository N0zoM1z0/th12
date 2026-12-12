#pragma once

struct SecondaryEndingControllerView;

// One-shot setup used by the ending controller's live update path.
void BeginSecondaryEndingController(SecondaryEndingControllerView *self, int mode);
