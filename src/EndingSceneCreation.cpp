#include "EndingSceneCreation.hpp"
#include "ChainRegistration.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionStart.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include "SecondaryProgramExtension.hpp"
#include <new>
#include <string.h>

extern const char *g_EndingScriptNames[];

namespace
{
struct EndingChainElement : ChainElement
{
    EndingChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
struct EndingRecordFields
{
    unsigned char unknown000[0x1e9ca];
    unsigned char seen[12], alternateSeen;
};
}

inline EndingSceneView::EndingSceneView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_EndingScene = this;
}

EndingSceneView *__cdecl CreateEndingScene()
{
    EndingSceneView *scene = new EndingSceneView;
    if (InitializeEndingScene(scene))
    {
        if (scene)
        {
            scene->~EndingSceneView();
            operator delete(scene);
        }
        return 0;
    }
    return scene;
}

int __stdcall InitializeEndingScene(EndingSceneView *self)
{
    ChainElement *element = new EndingChainElement;
    element->flags |= 3;
    element->SetCallback(EndingSceneUpdateCallback);
    element->context = self;
    AddToUpdateChain(element, 29);
    self->updateChain = element;
    element = new EndingChainElement;
    element->flags |= 3;
    element->SetCallback(EndingSceneDrawCallback);
    element->context = self;
    AddToDrawChain(element, 54);
    AsciiSceneView *ascii = g_AsciiScene;
    CameraVector position = {480.0f, 392.0f, 0.0f};
    self->drawChain = element;
    if (!ascii->transitionVmId)
        ascii->transitionVmId = CreateSceneAnimationVmId(ascii->transitionFile, 18, 23, &position, 0).value;
    self->scriptIndex = g_SessionHostSecondarySelection + 2 * g_SessionHostPrimarySelection;
    if (!g_SessionSettings.continueCount) self->scriptIndex += 6;
    EndingRecordFields &record = *reinterpret_cast<EndingRecordFields *>(g_ReplayRecordingWorkspace);
    if (!record.seen[self->scriptIndex]) self->endingFlags |= 1;
    if (!record.alternateSeen) self->endingFlags |= 2;
    record.seen[self->scriptIndex] |= 1;
    if (g_SecondaryActorDifficulty >= 1) record.seen[self->scriptIndex] |= 0x10;
    if (self->scriptIndex >= 6) record.alternateSeen = 1;
    const char *filename = g_EndingScriptNames[self->scriptIndex];
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, filename);
    self->scriptData = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
    if (!self->scriptData)
    {
        AppendLog(&g_RuntimeLog.buffer, g_SecondaryAnimationLoadError);
        return -1;
    }
    unsigned char *data = static_cast<unsigned char *>(self->scriptData);
    self->animations = new EndingSceneAnimationsView(data + *reinterpret_cast<int *>(data + 4));
    return 0;
}
