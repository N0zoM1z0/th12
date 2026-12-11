#include "RuntimeSceneStartup.hpp"
#include "ChainRegistration.hpp"
#include "RuntimeSceneDraw.hpp"
#include "ResourceFile.hpp"
#include "PbgResourceSession.hpp"
#include "ErrorLog.hpp"
#include "SoundQueue.hpp"

extern "C" int __stdcall RuntimeSceneStartupProbe(int operation, void *context, ChainElement *element,
    int priority, const char *name, unsigned int *size, PbgResourceSessionView *archive,
    ErrorLogBufferView *error, MusicControllerView *controller)
{
    switch (operation)
    {
    case 0: return InitializeRuntimeScene();
    case 1: return InitializeRuntimeSceneResources(context);
    case 2: return UpdateRuntimeSceneCallback(context);
    case 3: return OpenRuntimeGameArchive();
    case 4: return AddToUpdateChain(element, priority);
    case 5: return AddToDrawChain(element, priority);
    case 6: return reinterpret_cast<int>(LoadResourceFile(name,size,priority));
    case 7: return OpenPbgFileSession(archive,name);
    case 8: AppendErrorLog(error,name,priority); return 0;
    case 9: UpdateRuntimeMusicFade(); return 0;
    case 10: LoadRuntimeSoundEffectResources(); return 0;
    default: SetMusicBufferVolume(controller,priority); return 0;
    }
}
