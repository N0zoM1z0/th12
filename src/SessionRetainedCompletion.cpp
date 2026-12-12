#include "SessionRetainedCompletion.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionScore.hpp"

namespace
{
struct RetainedCompletionFields
{
    unsigned char unknown000[0x6cac];
    unsigned int animationId;
    unsigned char unknown6cb0[0x98];
    int rawBonus;
};
typedef char CompletionLayout[(offsetof(RetainedCompletionFields, animationId) == 0x6cac &&
    offsetof(RetainedCompletionFields, rawBonus) == 0x6d48) ? 1 : -1];
}

void __cdecl StartSessionRetainedCompletion()
{
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    RetainedCompletionFields &completion = *reinterpret_cast<RetainedCompletionFields *>(host);
    completion.animationId = CreateSceneAnimationVmId(host->attachedFile, 85, 23, 0, 0).value;
    const int bonus = static_cast<int>(g_StageVariant * 1000000u);
    completion.rawBonus = bonus;
    int &score = reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->score;
    score = static_cast<int>(static_cast<unsigned int>(score) + bonus / 10);
    if (score >= 1000000000)
        score = 999999999;
    host->flags |= 0x200;
    host->time.SetFrame(-1);
}
