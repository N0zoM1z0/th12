#include "SecondaryMasterLifecycle.hpp"
#include "AnimationDocument.hpp"
#include "ChainRegistration.hpp"

// Independent real inputs retain allocation, teardown and the actual chain /
// document callees. This address-anchor diagnostic image is never executed.
extern "C" int __stdcall SecondaryMasterLifetimeProbe(int kind,
    SecondaryMasterView *master, const char *filename, ChainManagerView *chains,
    ChainElement *element, AnimationDocumentView *document)
{
    switch (kind)
    {
    case 0: return reinterpret_cast<int>(CreateSecondaryMaster(filename));
    case 1: DestroySecondaryMaster(master); break;
    case 2: DeleteSecondaryMaster(); break;
    case 3: PrepareSecondaryMasterDestruction(master); break;
    case 4: UnregisterChainElement(chains, element); break;
    case 5: DestroyAnimationDocument(document); break;
    }
    return 0;
}
