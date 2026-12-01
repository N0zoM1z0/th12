#include "SecondaryProgramExtension.hpp"
#include "AnimationDocument.hpp"
#include "LogBuffer.hpp"

int __cdecl LoadGameplayDocuments();
extern "C" int __stdcall ScriptResourceAcquisitionProbe(int,
    SecondaryProgramWithExtensions *, void *, const char *, unsigned int *,
    int, int, SecondaryManager *, SecondaryStack *, int, RenderBatchView *);

// Actual document acquisition plus independent script, renderer and log inputs.
// The address-anchor image is never executed.
extern "C" int __stdcall GameplayDocumentsProbe(int operation,
    SecondaryProgramWithExtensions *program, void *data, const char *name,
    unsigned int *size, int diskMode, int index, SecondaryManager *manager,
    SecondaryStack *stack, int value, RenderBatchView *renderer, LogBufferView *log)
{
    if (operation == 17)
        return LoadGameplayDocuments();
    if (operation == 18)
        return AppendLog(log, name, value) != 0;
    return ScriptResourceAcquisitionProbe(operation, program, data, name, size,
        diskMode, index, manager, stack, value, renderer);
}
