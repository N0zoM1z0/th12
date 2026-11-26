# Joystick gameplay input and initialization

The gameplay mask merger, WinMM capability probe, nine binding defaults and
retry trace now have complete TH12 source adapted from TH10/TH11 after native
body, CFG, reference and neighboring-boundary review. Existing keyboard, repeat
and button-array owners are reused without source changes.

| TH12 entry | Owner | Native bytes | Canonical status |
| --- | --- | ---: | --- |
| 00462A80 | MergeJoystickInput | 812 | 816-byte frontier |
| 004629B0 | InitializeWinmmJoystickCapabilities | 105 | Exact linked PE |
| 004654C0 | InitializeInputBindingDefaults | 98 | Exact normal COFF |
| 004654B0 | InputAcquireHook | 1 | Exact normal COFF |

All four extents have complete instruction/CFG/return coverage and no external
interior entries. The 98-byte default initializer was an initial inventory gap;
its explicit read-only span and neighboring CC padding are independently
reviewed. Its nine fields agree with the gameplay binding consumers. No entry
reference or original nominal class/allocation extent is asserted for that view.

## WinMM initialization and gameplay mask

Initialization queries joyGetPosEx for slot zero, then slot one only if zero
fails. Both failures append the target message to the existing runtime log and
return one. Otherwise joyGetDevCapsA always queries **slot zero**, including
after a successful slot-one fallback. Its return value is ignored and the
initializer returns zero. The caller does not clear the capability buffer first.
Only the position request's size and FFh flags are initialized in this owner.

Gameplay merge receives the existing keyboard mask in ECX. When runtime flag
800h is clear it zeroes a JOYINFOEX, sets its size/FFh flags and polls **slot zero**.
A nonzero result preserves the incoming mask. A successful read ORs configured
fire/bomb/slow/pause/skip with masks 1/2/8/100h/200h. Negative bindings disable a
mapping. The observed x86 CL shift masks counts to five bits; this does not make
the source shift portable to other compilers or validate arbitrary bindings.

Each WinMM axis uses unsigned arithmetic: midpoint=(min+max)>>1 and
band=(max-min)>>2. Strict comparisons outside midpoint plus/minus band add
right/left/down/up bits 80h/40h/20h/10h. Exact boundaries add no direction. There
is no new calibration-range validation or removal of incoming keyboard bits.

## DirectInput protocol

With flag 800h set, Poll is called through vtable +64h. A failed Poll performs an
initial Acquire through +1Ch. While its result is DIERR_INPUTLOST, it reacquires,
calls the variadic trace with the zero-based retry counter and increments that
counter. At 400 loop iterations it exits: at most **401 Acquire calls** occur.
Even if reacquisition succeeds, this invocation keeps the incoming mask rather
than retrying Poll/GetDeviceState in the same frame.

A successful Poll zeroes a 110h-byte, eight-byte-aligned state buffer and calls
GetDeviceState through +24h. A failed state read preserves the incoming mask.
Otherwise the merger reads bit seven of the five configured bytes at state+30h
and compares signed X/Y against the two signed WORD thresholds. Strict equality
adds no direction. Negative thresholds are not normalized and may set both
opposing directions. Device and configuration values are reloaded at their
observed points; the device pointer is not cached across callbacks.

The separate already accepted PollJoystickButtons owner differs: it clears its
published 128-byte array, but neither clears the DirectInput buffer nor tests
the state-read HRESULT before copying button bytes. Its behavior is not silently
replaced with the gameplay merger's failure policy.

## Physical owners and defaults

The 194h-byte JOYCAPSA at 004CE570 owns the axis bounds at +24/+28/+2C/+30.
The source uses that one capability object, avoiding independent overlapping
axis-limit globals. Thresholds at 004CEAC6/004CEAC8 project existing MainRuntime
+1DE/+1E0. Existing runtime flag/device declarations are reused.

Five gameplay binding fields start at 004D49EC, with skip at +10. A separate
partial receiver view exposes the nine WORD cells at +134..+145. The initializer
sets 0,1,2,4,-1,-1,-1,-1,3 in physical order and returns its receiver; all preceding
storage remains untouched. These offsets are compatible with the observed input
state prefix and four-byte gap, without establishing an original C++ class.

## Retained compiler boundary

The merger is 816 bytes in both the initial normal-COFF trial and the retained
linked producer using its actual keyboard caller. The normal retry-hook TU keeps
the observed RET-only call. The candidate saves the Acquire result across that
call; native reuses the preserved EAX value. Register/scheduling and complete
extent remain nonexact.

Compiling the empty hook as LTCG instead produces 799 bytes by eliminating the
observed retry call. That experiment is not accepted. The final manifest retains
the actual call, all native data/callee fields and strict full-owner size guard.
No return value, fake ABI, padding or Oracle relaxation is introduced.

Capability probing passes complete cold primary-source PE/MAP/PDB and all native
linked fields. Defaults and hook pass complete normal-COFF owner/relocation
comparison. Source presence, reviewed attribution and exact credit remain
separate. Useful private reports are under `.analysis/input-merge/`.

## Source examples

```bash
scripts/repo-python scripts/test-joystick-input.py
```

The VC9 i386 executable uses maintained input/log source and the real CRT, with
explicit WinMM and COM boundary fixtures. The test-only SDK `_WINMM_` switch
disables WinMM DLL-import annotations so those fixtures can link; canonical
profiles retain real imports and native IAT bindings. No diagnostic anchor image
or original game data is executed.

Cases cover slot fallback and fixed-zero capability lookup, ignored capability
failure, unavailable-device logging, all nine defaults and untouched storage,
button mapping, disabled bindings, strict axis edges and signed thresholds,
state-read failure, reacquisition success/limit and device-pointer replacement.
The old button-array owner is tested separately with deterministic boundary
bytes on failure. Actual repeat/edge publication consumes the merged mask.

The existing runtime flag and root projections are kept numerically consistent
in fixtures; a source-level storage-alias/product-link claim is not made.
Physical controllers, original-game runtime/exception equivalence and portability
remain open.
