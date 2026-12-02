# Actor instruction popup drawing

DrawActorInstructionPopups43DEC0..43E227 has complete source in
ActorPopupDrawing.cpp. The physical80Ch owner has a file pointer at10, ring
index at14, embedded4B4h VM at18 and thirteen40h slots at4CC. The existing
43E250 publisher's10-slot ring is a prefix of this drawing storage, not the
complete draw traversal. The new view preserves both without enlarging the
publisher's old prefix or changing its source.

## State and per-popup operations

If runtime200 mask4 is clear and runtime990 is nonzero, flush the actual
renderer, read the current D3D device, clear runtime990, then call
SetRenderState(FOGENABLE,FALSE). These fields extend the partial runtime view;
the complete native runtime data owner is still open. Do not reorder the flag
clear past the device call or replace the device with a nominal renderer ABI.

Capture the reference owner4B4514 before traversing slots. Skip inactive slots.
For active slots, spacing is float(8.0 / timer.fraction) when timer.current<8,
otherwise8.0f. Preserve division by the fractional field, including the native
zero/nonfinite hazards; do not substitute the integer frame or clamp it.
Initialize VM offsetX to x-count*spacing*0.5+32.0+192.0 and offsetY to y+16.0.
OffsetZ stays untouched. Copy the popup color, calculate float XY deltas from
the captured reference, then truncate their squared length to a signed integer.
Alpha is48 at distance<=4096,208 above16384 and
`(distance-4096)*160/12288+48` between those thresholds. Keep squared distance,
signed division and store narrowing, rather than introduce square roots.

Traverse digits in reverse, from count-1 through0. Each character rereads the
timer. Below52, or for marker10 at any age, use sprite digit+196. Ages52..55 use
digit+207; ages>=56 use digit+217. Read the current file/sprite array and bind
sprite plus all four UV pairs. Replace only the color's high alpha byte, read
width from the bound sprite, set VM flag8, build the actual shared global quad,
then call the real renderer with flag1. Ignore that call's result and advance
VM offsetX by spacing. Preserve VM height, position, offsetZ and unrelated flags.

Reload4B4514 after each active nonempty popup has rendered, for subsequent
slots. Alpha is calculated once per popup and remains unchanged across its
characters. Active empty slots still prepare offsets/color/distance but perform
no geometry, flag update or reference reload. There is no native digit/count
validation, slot deactivation or timer update here. Return1 after traversal.

## Boundary and callback recovery

The complete872-byte/216-instruction boundary is already reviewed. Fourteen
preceding and eight following INT3 bytes separate neighboring code. Independent
raw scanning's apparent43CA27->43DF48 interior jump is an E9 byte inside the
actual43CA26 SUB-immediate instruction, not an exterior entry. The only actual
direct caller is43E241, in an adapter missing from the provisional inventory.

43E240..43E246 is a complete three-instruction callback: push the ECX context,
call the stdcall drawing owner, return its EAX. Nine INT3 bytes on each side
separate it from43E230's update adapter and43E250's publisher. Constructor/
initializer43DB40 stores its address into the draw chain at43DBE8, supplies the
owner context at chain+20 and registers drawing priority43. Canonical recursive
decoding and direct/absolute-reference scans find no interior entry. It is now
added to the function, boundary and origin ledgers; executable inventory closure
remains provisional. Source is the ordinary fastcall facade in
ActorPopupDrawingCallback.cpp. Original nominal class/member identity,
authorship and TU remain indeterminate for both owners.

## Verification scope

The popup unit has a separate TU/root and independent real geometry/submission
providers. The root now exposes the actual fastcall43E240 facade from
ActorPopupDrawingCallback.hpp and invokes it. The complete exact normal-COFF
callback source is a real provider, retaining its stack/RET4 call to43DEC0. The
drawing function itself no longer escapes as a synthetic registered callback;
no private register declaration is used. Popup-only changes select
`draw-actor-instruction-popups`; callback-only changes select
`actor-popup-drawing-callback`. Shared popup declarations select both. None of
the earlier ASCII source inputs or recipes was changed by this addition.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-actor-instruction-popups \
  --unit actor-popup-drawing-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-actor-instruction-popups
scripts/repo-python scripts/compare-coff-function.py --unit actor-popup-drawing-callback --json
scripts/repo-python scripts/test-actor-popup-drawing.py
```

The real-CRT driver uses the actual popup source and explicit geometry/renderer
fixtures. It checks slots10/11/12, reverse digits, fractional spacing, marker10,
52/56 sprite thresholds, alpha thresholds/interpolation, width/UV/color/flag
publication, quad pointer order, ignored renderer result, reference changes
between popups, unchanged popup records, offsetZ and empty/inactive behavior.
Runtime mask4 skips fog state in this bounded fixture; the D3D/fog path and
lower renderer are not executed. These examples are not original-game frame
comparisons, complete numeric-domain safety or portability claims.


## Complete codegen checkpoint

The seven-byte callback's complete cold normal COFF comparison is exact: every
byte and its sole relocation to the genuine stack/RET4 drawing owner agree.
This adds the independently reviewed executable gap to the provisional function
inventory; the neighboring update adapter/body are now supplied separately in
[the update checkpoint](ACTOR_POPUP_UPDATE.md), whose body remains nonexact.
The game's inventory remains open. Callback exactness does not grant its drawing provider
exact or runtime credit.

The drawing primary is854/native872, with all21 candidate fields genuinely
bound against22 native fields. Complete diagnostic comparison has777 differing/
missing positions including18 missing; strict complete-size acceptance rejects
it. The candidate retains a frame pointer and places the reference load inside
the active path, whereas native has18h locals without a frame pointer, an entry
reference load and another after rendering each nonempty slot. Real geometry/
submission providers are present. The selected sources contain no reference-state writer. Whether the production
writer/caller context explains this placement remains open; inspect that
context before register/stack spelling changes. The native geometry call also uses two stack
corner arguments and EBX/EDI corner inputs; preserve its genuine bindings.

The first source read the reference per active slot and produced843/native872/
all21/full791 with29 missing. Explicitly recovering the native entry snapshot
and nonempty-slot reload protocol yields the current854/all21/full777. The
source examples cover a provider changing the reference pointer between slots.
No stack padding, unused local, forced registers or target-code bytes are used.


## Actual registered drawing edge

The old root took the drawing owner's stdcall address directly, although the
initializer registers43E240's fastcall facade. The maintained root now exposes
and calls that actual facade, linking its exact normal-COFF source. Both selected
cold producers completed: callback7/all1 remains complete exact; drawing854/
native872/all21-vs22/full777 (18 missing) is byte-identical to the previous
primary. The real-CRT drawing/callback driver passes using the maintained
callback header. Keep this genuine registered edge; the former direct-address
probe is not an additional codegen solution.

A bounded write-access scan over tracked function extents locates4B4514 stores
at435A8C (constructor4359A0) and43634B (maintained destructor436270). The
constructor builds nested members, clearsC59Ch storage and then publishes its
receiver; the destructor clears the global pointer. Untracked code is outside
the scan's coverage. This identifies lifecycle publication, not a per-frame
writer to insert into a drawing probe. Whether the actual constructor/member/TU
context explains the remaining reference loads is still an open question.

The266-byte constructor first constructs VMs14/4C8, then clears timer flag bits
atA40/A54 and256 addresses fromA68 with78h stride. Its following eight groups
haveE4h stride, two vector-constructor calls per group (seven elements,8-byte
stride), and a timer flag at8328 plus the group displacement. Another loop
clears129 flag locations from89E4 with74h stride; C410/C430 are also cleared
before the whole-owner memset/publication. These are observed construction
operations, not a complete nominal member declaration. In particular, the
existing actor-reference projection starts its actor pointers atAAC; the timer-
bearing record starts atA58 and the actor pointer is54h into it. Do not turn
that shifted lookup projection into an owning array beginning atAAC when
recovering the full constructor. The two vector constructors402710/4395C0
both return their ECX receiver in EAX, but their distinct original types remain
unknown. The complete physical owner now supplies exact266/all10 constructor
source, with full EH/member/helper closure; see
[reference construction](SESSION_REFERENCES_CONSTRUCTION.md).

Existing shot/damage owners refine those observations. SecondaryShotView already
describes the full78h record atA58, with trackedActor54; its256-slot prefix ends
at8258. A contiguous eight-group physical candidate then ends at8978, leaving
the known tracked/locked words8980/8984 outside it. Relative to8258 plusE4h
group stride, the vector arrays are24/6C, quantized pair64, angleB0, animation
IDBC, timerC0 (flagsD0) and refreshDC. These offsets agree with the existing
one-based emitter projection and actual4385B0 ID/refresh accesses; original
nominal grouping remains unproved.

The damage-area pool starts8988, and its74h records carry timer4C/flags5C.
Thus89E4 is the first area timer flag, not a record start. Its128 live slots end
atC388; the constructor visits one additional area-sized position with flag
C3E4, ending atC3FC before the known grace timerC400. This permits128 pool slots
plus a separate constructed record, or129 physical records; it does not prove
which nominal declaration was original. The later flagsC410/C430 do not overlap
the129 area-sized positions. Reuse these actual member views rather than
inventing overlapping timer arrays from flag addresses alone.


A bounded callback-partition control linked this same facade under/GL instead
of as normal COFF, with the same source/profile/root and separate producer
family. The complete drawing body is again byte-identical854/all21/full777,
including its frame alignment and reference-load placement. Its full7-byte
support callback and sole actual drawing binding also compare with zero
differences as a diagnostic; canonical callback acceptance remains the separate
normal-COFF unit. This does not establish the original TU partition. The
maintained normal-callback recipe and its intact producer family were restored
and rechecked without rebuilding or refreshing receipts. Do not repeat that
partition switch alone; recover initializer/member/renderer ownership instead.

## Complete source publisher context

The current drawing recipe adds the actual exact reference constructor source,
real VM source and Stage arrays, with a root that exposes independent reference
construction, Stage construction and the existing registered drawing graph.
The constructor itself performs the real4B4514 publication after its whole clear;
the diagnostic root does not insert a guessed per-frame global write. No drawing
algorithm, callback ABI or dummy register-pressure argument was changed.

Cold drawing remains854/native872, all21 candidate fields against22 native,
full777 differing/missing positions including18 missing. Strict complete-size
comparison rejects it. In this same image, actual constructor266/all10/full0
and its full handler/FuncInfo/unwind/member/VM/vector-helper closure agree.
The normal-COFF registered callback remains7/all1/full0, with its actual draw
binding. Canonical constructor/callback acceptance still belongs to their
independent primary units; these support checks add no duplicate credit.

The complete source publisher does not by itself recover the native drawing
frame/reference-load placement. Keep the genuine owner graph, but do not repeat
writer-only or callback-partition changes as a proposed solution. Actual
reference startup435AE0/1557, factory436410/151 and the remaining renderer/caller
context are still open. This result does not establish original TU partition
or original-game runtime equivalence.
