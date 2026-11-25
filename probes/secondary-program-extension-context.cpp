#include "SecondaryProgramExtension.hpp"
#include "AnimationDocument.hpp"
#include "LogBuffer.hpp"
#include "ResourceFile.hpp"
#include "ChainRegistration.hpp"

// Independent calls retain the real loader, acquisition, logging and chain
// contracts. These diagnostic address-anchor images are never executed.
extern "C" int __stdcall SecondaryProgramExtensionProbe(int kind,
    SecondaryProgramWithExtensions *program, SecondaryMasterView *master,
    void *data, const char *name, int value, LogBufferView *log,
    ChainElement *chain, unsigned int *size)
{
    switch (kind)
    {
    case 0: return program->SecondaryProgramWithExtensions::ProcessExtension(data);
    case 1: return InitializeSecondaryHost(master, name);
    case 2: return reinterpret_cast<int>(AcquireAnimationDocument(value, name));
    case 3: return reinterpret_cast<int>(AppendLog(log, name, value));
    case 4: return AddToUpdateChain(chain, value);
    case 5: return AddToDrawChain(chain, value);
    case 6: return reinterpret_cast<int>(LoadResourceFile(name, size, value));
    case 7: return reinterpret_cast<int>(new SecondaryProgramWithExtensions);
    }
    return 0;
}
