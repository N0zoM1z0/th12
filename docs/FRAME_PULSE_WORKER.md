# Frame pulse worker and thread entry

The complete 181-byte native owner 0044D190 operates on the static
worker projection at 004B0CF8, with flags +20h, current sample +24h,
previous sample +2Ch, deadline +34h, and ticks +4Ch. The base worker
stop-request cell is at +0Ch. The unobserved members and nominal
static class remain open; the projection is not an allocation-size
claim.

Set flag bit one (mask 2) before checking bit zero. If bit zero is
already set, return without polling. Otherwise read the maintained
frame clock, publish the sample, reset the deadline on a backwards
clock step, and publish the previous-sample cell. Poll until the
sample is ordered greater than the deadline. The inner polling loop
does not reread the stop flag. Advance the captured deadline by the
native double 1/60 interval until it reaches or exceeds the current
sample; publish the final deadline, count one pulse (not one per
missed interval), and sleep for 13 ms. Recheck bit zero after Sleep.
The original callback 0044D250 invokes this worker, sets the static
base stop-request cell to one and returns zero. Two address immediates
in the native 0044D140 start owner identify the callback.

The complete selected VC9 cold graph contains the actual
GetFrameClockSeconds provider. The worker has 158/181 bytes, all 13
native linked roles including the static-state addends, and native
aligned EBP/ESP entry. The compiler merges a redundant comparison,
changes x87 load/order and deadline publication schedule, and emits a
shorter loop entry. Strict extent rejects. A direct repeated deadline
write control also produces 158 bytes but is not selected because the
native publishes the final advanced deadline only. The 18-byte thread
entry binds both native fields and every byte with zero differences
on cold replay. Only the latter earns exact credit.

The focused VC9 CRT fixture uses a controlled sample sequence and
test-only renamed Sleep boundary, exercising already stopped entry,
equality polling, catch-up across multiple deadlines, backwards
clock reset, one tick per Sleep, ignored stop flag during inner
polling, and completion publication. The multi-interval sample is
deliberately between exact interval boundaries, avoiding an
assumption about cumulative double rounding at an exact multiple.
No original game thread is launched and no product linkage is
claimed.

## Pulse start owner (0044D140)

The complete 70-byte entry clears the receiver's low three flags and
tick count, then calls the maintained base RuntimeWorkerView::Stop.
It publishes the real 0044D250 entry pointer, sets active to one and
stopRequested to zero, and calls _beginthreadex with default security,
zero stack size, null context, zero creation flags and the receiver's
thread-ID slot. Store the returned handle even on failure. The callback
has no consumed formal; the pointer conversion preserves the native
CRT boundary without asserting a different callback body. The static
state used by the callback is not replaced with the supplied receiver.
No original incoming start caller is confirmed.

The selected cold graph includes the actual base Stop, pulse worker,
entry and clock providers. All four linked fields, including both
entry-pointer occurrences, and the entire 70-byte primary owner
replay with zero differences. The real-CRT startup fixture checks four
combinations of old signaled handle and success/failure. It uses the
actual base Stop and real event handles, observes the CRT start call,
checks the full receiver projection and distinct untouched global
state, and never creates a worker thread. All cases pass.
