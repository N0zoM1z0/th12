#include "ReplayTimestamp.hpp"
#include "ReplayMenuSlotSave.hpp"
#include <assert.h>
#include <string.h>

ReplaySessionView *g_ReplaySession;
unsigned int g_StageVariant;

int main()
{
    __time64_t before = _time64(0), value = -1;
    assert(WriteReplayTimestamp(&value) == value);
    assert(value >= before && value <= _time64(0));
    assert(WriteReplayTimestamp(0) >= before);
    ReplaySessionView replay;
    ReplaySavePayloadHeaderView payload, expected;
    replay.payload = &payload;
    g_ReplaySession = &replay;
    const int selections[] = {0, 1, 2, 9, -1};
    for (unsigned int i = 0; i < sizeof(selections)/sizeof(selections[0]); ++i)
    {
        memset(&payload, 0x5a, sizeof(payload));
        memcpy(&expected, &payload, sizeof(payload));
        g_StageVariant = i + 3;
        before = _time64(0);
        assert(CaptureReplaySaveTimestamp(selections[i]) == 0);
        assert(payload.timestamp >= before && payload.timestamp <= _time64(0));
        expected.timestamp = payload.timestamp;
        expected.variant = selections[i] ? selections[i] + 7 : static_cast<int>(g_StageVariant);
        assert(memcmp(&payload, &expected, sizeof(payload)) == 0);
    }
    // Disarm ownership in this source fixture (no heap payload to release).
    replay.payload = 0;
    return 0;
}
// The fixture only observes the timestamp and variant; no lifetime provider is used.
ReplaySessionView::~ReplaySessionView() {}
ReplayFrameCursorView::ReplayFrameCursorView() {memset(this,0,sizeof(*this));}
ReplayFrameCursorView::~ReplayFrameCursorView() {}
