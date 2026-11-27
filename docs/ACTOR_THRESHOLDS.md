# Actor life/time thresholds and script selection

R04 C now supplies the complete natural source for 0041A6F0, a 525-byte owner
called by actor state update at 00413840. All 140 decoded instructions are
reachable, returns and adjacent bytes are accounted for, and no external
interior reference exists. The actual caller passes the state owner in ECX and
consumes the returned script-name pointer. Attribution remains indeterminate;
physical behavior does not establish original authorship or nominal classes.

## First-active life selection

The helper copies current counter value to its +8 observation cell and clears
baseline at +10. It scans the eight existing state +16CC slots in order, skipping
negative life thresholds. Only the first nonnegative life threshold is examined:
the observation becomes wrapping value-minus-threshold and baseline receives
that threshold. If current value is greater, this scan stops and time selection
begins; a later life threshold cannot trigger during that call.

When value is at or below the selected threshold, current value is clamped back
to the threshold and that slot's life threshold becomes -1. The frame timer uses
the actual member ResetFrame(-1), state flag 800000h is cleared, and the helper
returns the slot's life script. There is no nonnull-script guard before these
mutations. A null script can therefore consume a threshold while returning null.
The modular difference is preserved, including signed-overflow boundary inputs.

## Countdown and time selection

A second ordered scan selects the first slot with nonnegative life threshold
and strictly positive frame limit. It calculates signed wrapping remaining
frames, then signed seconds/remainder hundredths using division by sixty.
The existing session owner at 004B43E4 receives seconds at +6D38 and hundredths
at +6D3C. Both become 99 only when seconds exceeds 99. Negative values have no
lower clamp; remainder division truncates toward zero. +6D40 is untouched.
These are two cells within the existing host projection, not a new global or a
renaming of the host loader's independent state fields.

If the actor's current frame is below the limit, the helper returns null without
advancing that clock. Otherwise, current life becomes the slot's life threshold,
that threshold is consumed, frame timer resets to previous -1/current zero and
state flag 800000h is set. An initialized timer retains its scale pointer; an
uninitialized one binds the actual global animation scale through the maintained
member reset. The helper returns this slot's frame script after the following
distortion/master operations.

## Distortion and master publication

The existing 004B43CC owner is projected through its actual timer at +24, flag
word at +7C and following word at +80. Flag bit 3 bypasses both the gate update
and clearing master's +18 cell. Otherwise, when bit 0 is set and gate time is at
least 60, +80 becomes zero and flag bits 1/5 clear. Before 60, the existing
004B43C4 owner's selection gate at +3C controls setting bit 5. No missing-pointer
fallback is invented. Other flag bits and storage survive. Master's +18 becomes
zero on every non-bypassed time-trigger path, including when gate bit 0 is clear.

The native state caller responds to a nonnull selected name by setting its
frame clock to zero, releasing auxiliaries, resetting main, looking up the
selected subroutine and running the actual generic scheduler. These observed
incoming operations constrain future integration; this helper does not itself
perform lookup or execution. Its borrowed script pointer remains in the slot.

## Complete comparison and bounded source execution

```bash
scripts/repo-python scripts/test-actor-thresholds.py
scripts/repo-python scripts/build-match-unit.py --unit select-secondary-actor-threshold-script
scripts/repo-python scripts/compare-linked-function.py --unit select-secondary-actor-threshold-script
```

The cold VC9 /GL complete primary PE/MAP/PDB contribution is 506 bytes against
native 525. All seven candidate fields decode over the full owner, versus native
six fields at 180/301/414/458/492/509. Candidate duplicates the master load in its
different branch tails, keeps a slot cursor across the two scans and uses
multiply/shift division where native retains a shared IDIV quotient/remainder.
Register/index/save scheduling also differs. The strict complete-size guard
rejects it; no bytes or fields are cropped/masked and no exact row is added.
Actual state caller/TU context remains the next codegen evidence.

The real-CRT driver executes the actual selector/member timer reset over prepared
physical receiver/session inputs. It checks empty/first-active priority, life
clamp and consumed null scripts, wrapping difference, clock non-advance, second
scan priority, countdown clamp and negative remainder, preserved adjacent host
cell, initialized/uninitialized scale and all distortion/master branches. It
does not construct an actor, replace an owned provider or execute the original
game. Full actor creation/state update, production global initialization,
original/reconstructed runtime equivalence and portability remain open.

This leaf's source/ABI/field protocol and classified complete comparison pass
its bounded dependency gate. Five direct state-update services remain without
mapped source. The pair tween 673-byte owner depends on its unmapped 39-byte factor
at 0041C3B0; recover that lower factor before the pair step. The 362-byte ending
service also reaches unmapped 451-byte counter handling and 1798-byte effect/item
creation, so its real dependency group must precede full state/factory execution.
