#include "SessionActorRecordUpdateCallback.hpp"

// Retain the registered fastcall pointer, with independent context input.
extern "C" void __stdcall SessionActorRecordUpdateCallbackProbe(ChainElement *element,
    SessionActorFilesStorageView *owner)
{
    element->SetCallback(SessionActorFilesUpdateCallback);
    element->context = owner;
}
