# Session actor record tick

`TickSessionActorRecord` at `0x004099E0` owns 1,586 bytes. Its only reviewed
caller, the active-list pass at `0x0040A020`, pushes the record, tests EAX,
and does not supply a meaningful ECX receiver. The tick uses `RET 4` and
returns zero while the record stays live, or -1 after recycling. The existing
reviewed boundary and indeterminate origin remain unchanged. Native instruction
and operand-width evidence takes precedence over decompiler register guesses.

## State, contact and motion

- Bit 8 in the record flags immediately recycles the slot. The actual
  `0x00409350` helper clears state and resets both embedded timers to -1;
  it does not clear the complete record or flags.
- State 3 moves by half the already time-scaled velocity, with two float
  vector rounding stages. State 2 uses the same half-speed movement, but
  may test contact once the first timer reaches 8 and collision is enabled.
  After a non-hit opening tick, animation integer 0 can promote it to 1
  and run the active path on the same frame.
- State 1 runs the command decoder and live control workers before full-speed
  movement. Other states skip this motion and contact logic. Collision bit 2
  enables contact; bit 10h selects the circular path instead of the actual
  rectangular contact provider. Result 2 registers graze once using bit 4.
- Result 1 changes state to 3 before delivering event 1. The opening path
  calls the direct-event owner; the active path expands the actual callback
  then event-field write. The cleanup script is read after the callback. A
  nonnegative script allocates a layer-23 VM at the relative record position,
  increments the file reference count, binds the script and publishes to the
  primary back list. Both preparation arms retain the runtime lock check and
  share the bind/publish/unlock tail.

## Live providers and retirement

The active pass checks live control flags in order 1, 4, 20000000h, 8, 10h,
40h, 20h, 100h, 800000h, 2000000h, 8000000h, 400h, 1000h. The first twelve
accumulate each called worker's completion status; 1000h either clears its bit
and contributes one or advances its timer by -1. Filter decrements once in
an active-mask pass, then the decoder runs again when the completion sum is
nonzero. Worker flags are not frozen across calls. The numeric worker names
identify reviewed flag bindings only; they do not assert nominal names or
provide a replacement for still-unsourced control bodies.

The tail runs controls 20000h and 40000h only with a sprite present. Unless
400h is active or protection is positive, it asks the actual extended bounds
owner using the current sprite's width and height. A cull recycles without
executing animation. Otherwise the tail decrements filter once more and
positive protection once, then calls the actual embedded VM interpreter.
A nonzero interpreter result also recycles. The caller `0x0040A020` owns the
record-list publication and per-frame timer advancement, not this function.

## Selected verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit tick-session-actor-record
scripts/repo-python scripts/compare-linked-function.py --unit tick-session-actor-record
```

The manifest declares all 56 native linked fields, including the two repeated
contact forks and the shared publication tail. The native RET4 and local
destinations are comparison obligations. The first selected cold owner is
1,619/native1,586 bytes. Its 58 decoded fields include every native call role,
plus a generated second decoder call and an out-of-line active-path VM notify.
Frame reservation is already 18h on both sides; register saves and branch
scheduling remain different. Strict comparison rejects the extent. The new context uses the actual
existing decoder, ANM interpreter, contact, graze, bounds, timer, allocation and
publication providers where supplied. Unimplemented workers remain unresolved
semantic dependencies. This linked diagnostic cannot be run as a game or as a
source runtime fixture. The extent and linkage comparison do not close the
active-list caller, worker bodies or runtime parity.

The separate selected `recycle-session-actor-record` cold context takes the
actual tick caller and reproduces all 162 bytes at `0x00409350`, including
both time-scale fields and the private EAX input. Full replay returns zero
differences. Independent native review confirms 29 instructions through RET,
14 following CC bytes, the sole direct entry `0x004099F3`, and no exterior raw
branch or absolute interior candidate. Its origin remains indeterminate.
This acceptance is restricted to the slot reset; no tick bytes are credited.
