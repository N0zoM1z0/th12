# Session distortion frame and drawing

The complete reviewed owners40DB40/514 and40DEF0/320 are supplied in
SessionDistortionFrame.cpp. The real initialization40D880 registers the
previously untracked update40E040 and draw40E050 callback addresses. Both
callback extents contain five decoded instructions, ten bytes and a single
call field. Adjacent INT3 and exterior direct/absolute interior scans
were checked; no interior candidate. Nominal original identity remains open.

The frame owner returns one on all paths. When active, increment state90h,
clear stage script flag1 after60 frames, decay and truncate raw score to a
multiple of ten after300 unless flag8 is set, and advance the actual timer.
After120 frames, reference y below96 sets flag4 and notifies the three
VM IDs with event3; y above128 clears it and notifies event2. The separate
thresholds preserve hysteresis. Capture the selected actor's world position
at1074h, subtract the stored origin into three float values, multiply by
the promoted float0.05 and round the three steps before adding them. The
actual lookup resolves the positional animation ID; if present, publish
origin+32+192, origin.y+16, origin.z. Clear flag20h when the existing
43C4 selection gate is zero. Native unchecked actor and gate pointers
and duration denominator are retained.

The draw owner returns one while inactive or after missing-VM ID clearing.
Otherwise configure ASCII options98h/9Ch relative to18F00h and copy VM
alpha into the current ASCII color byte. Draw the bonus or dollar marker
at its respective x, y51, z0. Draw the selected record clears/attempts
at x356 using the existing primary/secondary settings cells and workspace
bank stride45F4h, record stride90h. Reset both options and alpha FFh after
reloading the ASCII singleton. The workspace-relative record projection
retains actual field displacements6ECh/6F0h instead of pre-adding66Ch.

Selected cold graph uses actual timer, event, VM lookup and ASCII queue
providers. Update537/native514 has all16 fields role-bound; draw319/native320
has all20 fields role-bound (initial323; revised record address projection
restores field bindings and removes four bytes). Both reject strict extent.
The registered callbacks match ten bytes each, one actual call field each,
and zero differences on the final cold graph. No claim of full original
runtime parity; no source padding or assembly.


## Focused frame, drawing and timing source execution

`scripts/test-session-distortion-frame.py` builds the maintained frame,
draw, timing-update and timing-code owners, actual StageTween/Easing,
VM construction, notify/lookup and ASCII queue against the pinned VC9
i386 CRT. The clock is a deterministic test-only boundary; the unrelated
execute-event interpreter path shares a translation unit and asserts if
entered. The production match recipe retains the actual frame clock.
The fixture uses only synthetic memory projections, no original replay
files or diagnostic address anchors. Passing checks cover idle and active
clock capture, elapsed rounding, the recording stage sequence, valid and
invalid playback sequence handling, index advance and reset, active-frame
state/timer, score decay and freeze flag, y hysteresis with all six
actual event callbacks, smoothed origin and translated VM position,
selection flag clear, ASCII score/dollar and clear/attempt strings,
alpha and option restoration, and missing-VM clearing. Source execution
passes, not a claim of original executable runtime parity.


## Native decay division and rounded origin publication

Two ordinary compound score assignments allow VC9 to retain the native
signed IDIV by10 and single final write instead of its earlier multiply/
shift quotient. Capture the renderer independently before publishing the
origin; the observed x reload is expressed as a scoped const volatile
read (original qualification remains unknown). This avoids keeping a
rounded x87 value across the lookup and restores the three actual memory
loads and independent stores. Selected update515/native514 with16/16
role-bound fields, shifted diagnostic466->260. A whole-vector temporary
trial gave539/514; it was replaced with component updates. The drawing
record bank and index are captured independently, with the two setup and
reset option stores expressed separately. Selected draw319/native320
with20/20 fields, shifted diagnostic136->126. Fresh affected cold build
retains both ten-byte exact callbacks. Both larger functions still reject
strict extent; neither receives exact credit. The full focused frame and
timing source fixture passes again.
