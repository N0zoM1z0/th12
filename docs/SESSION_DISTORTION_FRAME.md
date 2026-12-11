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
