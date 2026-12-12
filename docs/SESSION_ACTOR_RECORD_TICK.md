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

### Axis-aligned contact

The state-2 and state-1 calls at `0x00409B42` and `0x00409E47` target the
366-byte owner `0x00437810`. Its extent argument is a pair of float width
and height values in EAX, with the position in ECX. It rounds the four
half-extent edges to float, compares against the reference owner's bounds
at +9CCh/+9D8h, and, if separated, retries with a fixed 24-unit half-extent.
A touching edge does not separate the boxes. The original x87 parity/zero
branches also accept an unordered comparison on that axis; an ordered
separation on the other axis can still reject it. The inner path applies
retained-animation, state, flag and grace-time gates before invoking the
actual contact transition. The near path does not apply those gates.

The first candidate was 376/366 and delayed some edge calculations until
comparison. Storing the four results in one typed edge object, with the
reference bounds first in the predicates, restores all four stores before
either overlap test. Direct half-extent expressions remove the extra
alignment frame introduced by named double temporaries. The selected cold
`--unit classify-secondary-contact-rectangle` matches the full 366-byte
primary owner and all five fields, with the real tick and transition bodies.
The sole transition call at +219 resolves to `SecondaryContact.cpp`, not a
stub. The two tick calls are the only direct incoming edges; no interior
entry or literal address reference was found, and origin remains indeterminate.
The source fixture covers all four touching edges, near-edge equality,
separated and unordered edges, gated hit versus graze, and the real transition.

## Live providers and retirement

The active pass checks live control flags in order 1, 4, 20000000h, 8, 10h,
40h, 20h, 100h, 800000h, 2000000h, 8000000h, 400h, 1000h. The first twelve
accumulate each called worker's completion status; 1000h either clears its bit
and contributes one or advances its timer by -1. Filter decrements once in
an active-mask pass, then the decoder runs again when the completion sum is
nonzero. Worker flags are not frozen across calls. The numeric worker names
identify reviewed flag bindings only; they do not assert nominal names or
provide a replacement for still-unsourced control bodies.

### Control 20h: timed retargeting

`StepSessionActorRecordControl20` at `0x0040BC20` owns 329 bytes. Its only
reviewed direct caller is the live bit-20h test at `0x00409D26`, passing the
record in EAX. Timed slot 3 starts at +79Ch. While the timer is below the
interval, the worker computes `speed - speed * fraction / duration` with
x87 arithmetic and uses the narrowed result for polar XY without changing
the record's stored speed or Z velocity.

On reaching the interval, it queues a nonnegative followup sound,
increments the retarget count, adds the stored offset to the live reference
angle, sets the saved magnitude as speed and resets the slot timer. Both
paths write polar XY. A retarget that reaches the limit clears only bit 20h,
returns one, and does not advance the reset timer. Other paths advance the
timer after writing velocity and return zero. An initialized timer preserves
its scale; a fresh reset selects the animation scale and previous frame -1.

The standalone cold build with the actual tick caller owns 321/329 bytes
with native EAX input and all seven decoded fields: six direct calls and the
timer scale. The same 321-byte support owner in the cold tick graph
moves the tick from 1,630 to 1,628/native1,586, retaining all 56 native
fields and 30 direct calls. Both strict comparisons reject their extents.
The worker uses a four-byte spill rather than the eight-byte frame and
reserves the two angle-add arguments separately. The real-CRT fixture uses the actual sound queue, reference-angle,
angle-add, polar and timer providers. It exercises fractional deceleration,
retarget with sound and a preserved half-rate scale, and final retarget with
sound suppressed and no timer advance.

### Control 40h: exact fixed-heading worker

`StepSessionActorRecordControl40` at `0x0040BAF0` is the adjacent 297-byte
owner. It shares control 20h's fractional deceleration, sound, timer reset
and polar/completion order, but loads the configured heading directly and
clears only bit 40h on completion. The sole external direct edge is the tick
call at `0x00409D14`. The full body ends with RET at `0x0040BC18`; no external
interior entry was found. The one raw interior address hit is a byte sequence
straddling two renderer-constructor instructions, not a reference. The
original authorship remains indeterminate.

The retarget functions share one typed implementation and one cold linked
producer. With the actual tick caller, control 40h is exact across the full
297-byte primary PE/MAP/PDB extent, EAX record input, four direct calls and
the time-scale field. Control 20h still differs and the exact claim covers
neither the parent tick nor runtime equivalence. The selected full tick
producer reaches 1,626/1,586 bytes with all 56 field roles. Its 40h support
owner uses an eight-byte frame and is 303/297; its 20h support owner now
uses the native eight-byte frame and is 327/329, differing in preparation
of the two outgoing angle-add arguments. Exactness is recorded for 40h
only in the selected primary comparison. The real-CRT fixture confirms
that moving the target reference affects 20h but not 40h.

```bash
scripts/repo-python scripts/build-match-unit.py --unit step-session-actor-record-fixed-retarget-control
scripts/repo-python scripts/compare-linked-function.py --unit step-session-actor-record-fixed-retarget-control
scripts/repo-python scripts/compare-linked-function.py --unit step-session-actor-record-retarget-control
```

### Control 10h: exact additive-heading worker

`StepSessionActorRecordControl10` at `0x0040B9C0` adds the slot's offset to
the current heading without normalization, otherwise sharing the 20h/40h
motion, sound and timer sequence. The only direct incoming edge is the tick
at `0x00409D02`, with no interior entry or absolute references; the complete
body ends at the RET at `0x0040BAEE`. Original authorship remains
indeterminate. A fresh selected `--unit step-session-actor-record-additive-retarget-control`
matches all 303 bytes and five fields and reconfirms the 40h match from the
same executable. The 20h primary result is still 321/329.

The complete diagnostic tick relink replaces only the checked retarget
object, dropping the tick to 1,624/1,586 with all 56 field roles; the 10h
support owner is 309/303. The focused source fixture passes all three
variants, including addition beyond pi with no wrap.

### Controls 01h and 08h: opening boost and angular acceleration

`StepSessionActorRecordControl01` at `0x0040B670` temporarily adds
`5 - 5 * fraction / 16` to the magnitude passed to the polar velocity
setter. It does not write the record's base speed or heading. The
comparison of the timer's integer part is inclusive at 16; after that,
it toggles bit 01h and returns one without advancing the timer.
`StepSessionActorRecordControl08` at `0x0040B920` adds time-scaled angular
and speed increments from slot 2, wrapping the angle through the actual
`AddAngles`. It writes the new base speed and heading before rebuilding
polar XY, then advances the slot timer. At the deadline it clears only
bit 08h. Both polar writes leave Z unchanged.

Decoded direct entries are the tick's calls at `0x00409CB7` and
`0x00409CF0`, respectively. Both spans fall between CC padding, with no
additional relative or relocated interior entry. Origin remains
indeterminate. Cold `--unit step-session-actor-record-opening-boost-control`
produces both exact workers from one object: 113 bytes with four fields
and private EDX, and 155 bytes with five fields and private EAX. The 08h
unit selector is `step-session-actor-record-angular-acceleration-control`.
An opaque normal-COFF polar setter leaves 01h at 116/113 and forces an
EAX input and extra ESI save. Giving LTCG visibility of the actual polar
setter permits EDX to stay live across the call and restores the native
conditional save. Both exact claims are for the respective complete
primary PE/MAP/PDB contribution, not the caller.

### Controls 04h and 20000000h: velocity increment

`StepSessionActorRecordControl20000000` at `0x0040B800` reads the slot-11
interval at +964h. Below the interval, it adds the time-scaled magnitude
to speed and adds the time-scaled, float-rounded XYZ vector to velocity.
The heading refresh uses `atan2(y, x)` only when either absolute XY
component is ordered above `0.0001f`. Then it advances the independent
stage timer. Once the interval is reached, it clears only bit 20000000h
and returns one without changing motion or advancing that timer.

The sole direct caller is the tick at `0x00409CDE`, passing the record in
EAX. The selected cold primary owns 269/273 bytes and all five roles:
two loads of the time scale, the epsilon, `__CIatan2` and the real timer
advance. The required alignment frame, rounded heading scratch and reloads
of the stored velocity channels still differ. The strict extent guard
rejects it. The real-CRT fixture covers two half-rate steps, nonzero Z,
strict XY threshold and no additional writes on completion. The selected
full tick with this actual provider and the actual contact transition is
1,588/1,586 with all 56 fields and 30 calls. The velocity and rectangle
support extents are 269/273 and 366/366 respectively; the parent still fails
the strict extent guard.

Native slot 1 at `0x0040B6F0` duplicates this computation, with a
different displacement and a shorter mask for bit 04h. Its only reviewed
entry is the EAX call at `0x00409CC9`, and it has no interior references.
The shared inline implementation gives selected cold 266/270 and
269/273 respectively, with all five field roles in each worker. Passing
the record pointer through the shared implementation preserves the
previous 20000000h codegen extent; passing the projected field reference
instead introduced eight extra bytes. The extended focused fixture runs
both flag/slot combinations. Neither worker is exact.

### Controls 20000h and 40000h: axis wrap

The last two sprite-only control calls in this tick, `0x00409F85` and
`0x00409F98`, wrap X and Y respectively. Both first test the complete
sprite rectangle against the non-extended playfield. Only a center
strictly past its own axis boundary wraps by the field span plus the
corresponding sprite dimension. A wrap decrements its independent timer
and can enqueue the live follow-up sound. An outside result due solely to
the other axis still checks expiry but neither decrements nor plays
sound. Expiry toggles only the current wrap flag.

Each entry is separated by CC padding; no other decoded relative or
relocated entries were found. Origin remains indeterminate. Cold
`--unit step-session-actor-record-vertical-wrap-control` is exact over all
183 bytes and six linked fields. LTCG visibility of the actual bounds
provider preserves ECX and EDX for the position/sprite uses; expressing
the timer and sound in both vertical direction branches recovers the
compiler's backward tail from the high-side wrap. Applying the same
source shape to the horizontal arms recovers the native early ESI save,
the timer compare and the distinct forward join. A fresh selected cold
`--unit step-session-actor-record-horizontal-wrap-control` is exact over
161 bytes and all eight linked fields, and replays vertical wrap with zero
differences from the same producer. The real-CRT fixture checks overlap,
both directions, sound/no-sound, fractional decrement and the other-axis
expiry path. The receipt-checked full tick relink retains the same 1,630
code bytes apart from resolved links, with the same 56 linked field roles,
including all nine runtime-globals addends.

### Controls 800000h and 8000000h: homing and translation

Slot 8's homing worker `0x0040C170` combines its angle offset with the
live reference bearing, then uses the record-specific wrapped difference
from the current heading. It scales that gap by the slot's gain and frame
scale, wraps the resulting new heading, and updates XY velocity at the
unchanged speed before advancing the timer. At expiry it clears just bit
800000h. Its sole decoded incoming call is `0x00409D50`. Using direct
record-relative slot accesses restores the private EAX input and keeps
48 instructions. The selected cold owner is 185/191, with all seven
field roles, but still reserves the first outgoing argument and local
scratch differently. Strict extent rejects it.

Slot 10's `0x0040C3B0` adds a float-rounded, time-scaled XYZ displacement
to position. On a live update it calls the inline `SceneVmTimer::SetFrame(-1)`,
not ordinary timer advance. At the deadline it returns one and applies
the native mask FFFFFFF5h: this clears bits 02h and 08h but does **not** clear
bit 8000000h. The translation worker must not be used to infer that the
caller's redispatch terminates for an arbitrary injected slot state.
The sole decoded incoming call is `0x00409D7A`. Both workers have native
CC boundary separation and indeterminate origin. Selected cold translation
has native EAX and all 207 bytes of extent. After replaying its two scale
fields, nine bytes still differ in the Z addition's x87 operand order.
The source fixture passes live reference movement, fractional time,
three-axis displacement and the two completion masks. Neither worker
earns exact credit. A selected cold full tick with both real providers
is 1,580/1,586 with all 56 fields and 30 call roles. Both support
extents agree with the standalone results; the tick still needs its
native frame, register allocation and exit layout.

### Control 2000000h: position tween

`StepSessionActorRecordControl2000000` at `0x0040C230` is the 369-byte
worker for timed slot 9. Before its deadline, it snapshots the record
position, steps the actual vector tween at +9A8h, and writes the float
difference as velocity. An ordered comparison of either absolute XY
component against the double promotion of `0.0001f` selects whether
to refresh the heading with `atan2(y, x)`. The worker clears Z velocity,
advances the separate slot timer, and returns zero; the tick owns position
integration.

On expiry it clears only the active 2000000h bit, copies all three saved
target components into position, restores the slot's saved speed, and rebuilds
XY velocity using the current heading and that speed. It clears Z velocity
and returns one for the tick's live redispatch. This path leaves both timers
and the vector tween unchanged.

The sole direct caller is the tick at `0x00409D65`. Selected cold builds
of the worker and the full tick graph each produce its complete 379-byte
candidate (native 369) with the private EAX input and all five native field
roles. The calls to the actual tween and polar helper keep their native
register and stack protocols. The candidate still copies the aggregate
tween result before subtracting and lacks the native dynamic frame
alignment. Strict replay rejects the extent. The focused CRT fixture
covers tween steps, heading threshold, saved speed and target restoration,
and the independent countdown; it does not run the tick or the original game.

### Control 400h: offscreen travel

`StepSessionActorRecordControl400` (`0x0040C480`, 1,062 bytes) subtracts one
through the actual stage timer service. Timed slot 12's generic `duration`
field at record+998h acts as a mode flag here: when zero, or when the ordinary
sprite rectangle still overlaps the field, only the countdown decides.
Otherwise the worker builds the unit heading from the record angle and four
rays from the record position to the sprite-expanded field corners (top left,
top right, bottom left, bottom right). It normalizes each ray with D3DX and
stores cross and dot projections in separate four-float arrays. Both closed
sides of the heading must contain a forward corner; a zero cross product
qualifies on either side. The predicate and the positive countdown must both
hold to continue. Completion toggles only bit 400h and returns one.

The tail runs controls 20000h and 40000h only with a sprite present. Unless
400h is active or protection is positive, it asks the actual extended bounds
owner using the current sprite's width and height. A cull recycles without
executing animation. Otherwise the tail decrements filter once more and
positive protection once, then calls the actual embedded VM interpreter.
A nonzero interpreter result also recycles. The now-sourced caller
`UpdateSessionActorRecordPool` at `0x0040A020` owns the six rebuilt draw lists
and scans 2,000 slots. A dialogue pause with bits 2 and 400h skips the tick but
still publishes the nonfree record and advances its first timer. Otherwise,
a recycled record is skipped. The native timer path adds exactly one when the
live scale is strictly in the 0.99–1.01 band; otherwise it rounds the fractional
addition to float before truncating to the integer frame. The callback wrapper
that invokes the pool remains a separate boundary problem.

## Selected verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit tick-session-actor-record
scripts/repo-python scripts/compare-linked-function.py --unit tick-session-actor-record
```

The manifest declares all 56 native linked fields, including the two repeated
contact forks and the shared publication tail. The native RET4 and local
destinations are comparison obligations. Inline active-state notification,
a shared early recycle exit and explicit live redispatch remove the extra
notify and decoder calls from the first candidate. The motion helpers now
write into the two vectors directly, eliminating the standalone time-scale
spill while preserving both float rounding stages. State 2 uses its position
base for all three writes and both contact forks put the rectangle path
first. The cold tick with those motion changes and the actual pool caller
was 1,590/1,586. It reaches 1,588/1,586 after adding the velocity worker
and the actual contact transition. Adding the 01h and 08h workers with the
real LTCG-visible polar setter takes the selected tick to 1,584/1,586, with
all 56 fields and 30 direct call roles. The integrated calls use EDX and
EAX respectively, with both support extents preserved. Strict extent still
rejects: the candidate has a 1Ch dynamically
aligned frame instead of the native 18h frame, a different record register
and a sunk recycle exit in that earlier context. With all control workers
present, a worker-only relink owns 1,570 bytes but specializes the direct
VM event helper to the tick's constant event, dropping its DI input.
The selected cold recipe also links the music-room update with both of
its actual calls to that helper. The helper now has its native 25 bytes,
and the record tick materializes the signed event in DI. With the full
visible control and notification contexts, selected cold tick is
1,630/1,586 and still has all 56 field roles and 30 calls. Its 24h aligned
frame and EBX record are not native; the true 18h frame leaves EBP
available for the record and EBX for the control completion count.
Sharing the motion vectors, the publication zero vector or the ID home,
and duplicating the publication call in both hit arms did not restore
the frame or static exit layout. Strict extent still rejects. Replaying
the linked support fields reconfirms zero differences in vertical wrap
and both opening/angle acceleration workers in this graph, without
crediting any part of the tick.

The real transition restores the rectangle support's 366-byte extent
and five field roles (359/366 without it).
The rectangle's exact ledger entry is for its selected primary comparison. The complete linked pool support owner
is 257/native265 bytes with six decoded fields and the native ESI owner input;
the upper timer threshold is currently emitted as double rather than float.
The pool has not been accepted in a separate cold primary-owner unit. The new context uses the actual
existing decoder, ANM interpreter, contact, graze, bounds, timer, allocation and
publication providers where supplied. All direct control workers now have
source, but further transitive bindings and exactness remain open.
This linked diagnostic cannot be run as a game or as a source runtime fixture. The extent and linkage comparison do not close the
worker bodies, the pool's callback wrapper or runtime parity.

The separate selected `recycle-session-actor-record` cold context takes the
actual tick caller and reproduces all 162 bytes at `0x00409350`, including
both time-scale fields and the private EAX input. Full replay returns zero
differences. Independent native review confirms 29 instructions through RET,
14 following CC bytes, the sole direct entry `0x004099F3`, and no exterior raw
branch or absolute interior candidate. Its origin remains indeterminate.
A fresh selected cold replay after the tick redispatch edit also passes.
This acceptance is restricted to the slot reset; no tick bytes are credited.

```bash
scripts/repo-python scripts/build-match-unit.py --unit step-session-actor-travel-control
scripts/repo-python scripts/compare-linked-function.py --unit step-session-actor-travel-control
scripts/repo-python scripts/test-session-actor-travel-control.py
```

Control 400h's separate selected cold result is 1,060/native1,062 with native
EDI input, a 38h frame, both projection arrays at their native homes, and every
one of the 28 external fields accounted for (seven call sites). The position
pointer is formed only in the optional bounds check. The heading and ray
stack homes are exchanged and x87 scheduling still differs; strict comparison
rejects the extent. The real-CRT fixture exercises the countdown, bounds
bypass, inward/outward and tangent headings with the actual timer, polar and
bounds providers and Wine's D3DX normalization. The comparison PE instead
uses diagnostic anchors and is not runnable. Adding the actual worker to the
full tick graph changes its candidate from 1,634 to 1,632 bytes in both the
retained-object relink and the fresh selected cold build. Adding the actual
2000000h worker reduces the selected cold tick to 1,630/native1,586. All 56
tick fields and 30 call occurrences remain accounted for. These owners
are nonexact.

Replay the position worker independently with `--unit step-session-actor-record-position-control`
in both `build-match-unit.py` and `compare-linked-function.py`. The fixture
command above covers both workers.
