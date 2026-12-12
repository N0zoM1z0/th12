#include "SecondaryActorRecordReplacement.hpp"
#include "SecondaryActorFactory.hpp"
#include "SessionActorEmissionFields.hpp"
#include <string.h>

const char g_SecondaryRecordReplacementScript[] = "MBossCard2_at2";

int __stdcall SpawnSecondaryRecordReplacements(const SecondaryActorConstructionState *state)
{
    SecondaryActorCreationParameters parameters;
    memset(&parameters, 0, sizeof(parameters));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles)->records;
    parameters.counterValue = 10;
    parameters.value1604 = 10;
    parameters.primaryDrop = -2;
    memcpy(parameters.values, state->unknown23c, sizeof(parameters.values));
    for (int count = 2000; count; ++record, count -= 1)
    {
        const SessionActorRecordEmissionFields &fields = EmissionFields(record);
        if ((fields.flags & 1) && fields.state == 1 &&
            g_LaserAnimationDescriptors[fields.descriptor].script == 71)
        {
            parameters.position = fields.position;
            CreateSecondaryActor(g_SecondaryRecordReplacementScript, &parameters);
        }
    }
    return 0;
}
