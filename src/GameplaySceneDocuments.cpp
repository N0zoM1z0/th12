#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"

extern const char g_GameplayFrontAnimationFile[];
extern const char g_GameplayBulletAnimationFile[];
extern const char g_SecondaryAnimationLoadError[];
extern const char g_GameplayBulletAnimationError[];

int __cdecl LoadGameplayDocuments()
{
    if (!AcquireAnimationDocument(5, g_GameplayFrontAnimationFile))
    {
        AppendLog(&g_RuntimeLog.buffer, g_SecondaryAnimationLoadError);
        return -1;
    }
    if (!AcquireAnimationDocument(6, g_GameplayBulletAnimationFile))
    {
        AppendLog(&g_RuntimeLog.buffer, g_GameplayBulletAnimationError);
        return -1;
    }
    return 0;
}
