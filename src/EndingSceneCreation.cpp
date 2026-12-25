#include "EndingSceneCreation.hpp"
#include "ChainRegistration.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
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

namespace
{
__forceinline void SpawnEndingTransition(AsciiSceneView *ascii, float x, float y)
{
    CameraVector position = {x, y, 0.0f};
    unsigned int &transition = ascii->transitionVmId;
    if (!transition)
    {
        SceneAnimationFileView *file = static_cast<SceneAnimationFileView *>(ascii->transitionFile);
        const AnimationVmId id = file->CreateVmId(18, &position, 23, 0);
        transition = id.value;
    }
}
}

namespace
{
__forceinline ChainElement *NewEndingChain(ChainCallback callback, EndingSceneView *self)
{
    ChainElement *element = new EndingChainElement;
    element->flags |= 3;
    element->SetCallback(callback);
    element->context = self;
    return element;
}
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
    ChainElement *element = NewEndingChain(EndingSceneUpdateCallback, self);
    AddToUpdateChain(element, 29);
    self->updateChain = element;
    element = NewEndingChain(EndingSceneDrawCallback, self);
    AddToDrawChain(element, 54);
    self->drawChain = element;
    SpawnEndingTransition(g_AsciiScene, 480.0f, 392.0f);
    self->scriptIndex = g_SessionHostSecondarySelection + 2 * g_SessionHostPrimarySelection;
    if (!g_SessionSettings.continueCount) self->scriptIndex += 6;
    const unsigned int index = self->scriptIndex;
    EndingRecordFields &record = *reinterpret_cast<EndingRecordFields *>(g_ReplayRecordingWorkspace);
    if (!record.seen[index]) self->endingFlags |= 1;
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
    self->animations = new EndingSceneAnimationsView(static_cast<unsigned char *>(self->scriptData) +
        *reinterpret_cast<int *>(static_cast<unsigned char *>(self->scriptData) + 4));
    return 0;
}
