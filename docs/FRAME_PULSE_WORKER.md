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
