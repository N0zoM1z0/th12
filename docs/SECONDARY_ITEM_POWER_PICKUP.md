# Secondary item power pickup

The complete189-byte owner426FF0..4270AC is recovered in
SecondaryItemPowerPickup.cpp as SecondaryItemView::ApplyPowerPickup. Its
receiver is the existing item record, with position96C; no new item storage or
constructor is introduced. The member declaration leaves its ordinary C++ ABI
to VC9/LTCG. Native takes the item in EAX and uses RET. Original class/method
names, production TU and authorship remain unknown.

## Settings and external operations

The settings projection names existing cells only: score4B0C44, power4B0C48,
adjustment4B0CCC, limit4B0CD0 and step4B0CD4. Score is the same canonical cell
as g_SecondaryActorScore, accessed here through the existing g_SessionSettings
base plus4. The helper's current/limit/step fields retain that storage identity.

When signed power is already at or above its limit, increment score once with
native32-bit wrap, then cap signed results at999999999 when at least1000000000.
Publish popup value100 at the item's position, with value018 FFFFFFFF. Return
without adjusting power, refreshing emitters, sound or the adjustment cell.
The displayed100 does not change the native score increment from1.

Otherwise call the actual settings helper with amount1. Even when it returns0,
its power increment remains visible. A nonzero threshold-crossing result first
refreshes the current reference owner through4385B0, then publishes popup -1
with value018 FFFFFF40, then queues positioned sound13. The sound position is
read after popup callbacks. Read adjustment after the sound call, add12 with
native32-bit wrap, and clamp signed results to[-1024,1024], testing the upper
bound first. Callback writes are not replaced with values captured earlier.

RefreshSecondaryReferenceEmitters is the observed stack/RET4 service4385B0;
its full1968-byte body remains unsourced. The declaration records an actual
callee boundary, without claiming its original nominal identity or exactness.
The popup and sound services keep their existing complete source and separate
nonexact comparison contexts. The pickup's actual settings return use is a
missing incoming edge in the earlier cleanup/event diagnostic.

## Boundary and origin

Independent recursive CFG accounts for all57 instructions/189 code bytes;
every instruction is reachable, with no internal alignment or data. The four
direct callers426A66/426CA6/426CE2/426D33 lie inside425C20's5072-byte owner.
The preceding16 bytes are that owner's jump-table tail, not part of this item
function. Three following INT3 bytes separate4270B0. Raw near-transfer review
finds no exterior interior entry.

One raw absolute interior-address hit is unaligned4A4041, crossing float60.0
at4A4040 and its following float. The actual4058CF instruction loads the
aligned float for the already reconstructed Stage transition. This is not a
pointer or an interior entry to427000. The maintained origin classification
stays indeterminate; behavior and exact codegen do not establish authorship.

There are16 native linked fields: eleven absolute globals and five direct call
sites. The target has no base relocations, so the absolute fields were reviewed
from decoded operands as well as the direct transfers. Every candidate field,
full primary PE/MAP/PDB ownership, callee inputs and full native extent remain
acceptance obligations. Equal field counts or sizes grant no exact credit.

## Scoped comparisons and source examples

The maintained ordinary member produces185/native189/all16/full149, including4
missing positions. It receives the item in native EAX but conditionally saves
EBX around settings and does not reproduce the native entry saves or sound
constant reuse. Strict full-size comparison rejects it. The first free-function
projection has the same185/all16/full149 frontier; changing this owner form
alone does not close the body. The member is retained as an item-local operation,
without claiming proof of the original nominal declaration. No register
declaration, inert local or padded frame is used.

Native pickup and settings90 both preserve ECX; current pickup185 and settings86
do not. Both native services have actual incoming calls from the unsourced
425C20 owner. Its real register liveness is the next context evidence, not a
reason to add unused service arguments or force an ECX spill. Recovering that
caller may test this inference; the present graph does not prove its cause.

The isolated cleanup/event graph now also contains this actual settings caller,
real popup source and real positioned-sound source, with independent sound
inputs to preserve that service's actual variable argument. Only pickup and
destroy-session-vm-owner-43c4 use this new context. The four exact lower
recipes and the existing item factory/body layouts are unchanged; merely
adding a member declaration does not replay a historical item cohort.

```bash
scripts/repo-python scripts/build-match-unit.py --unit apply-secondary-item-power-pickup \
  --unit destroy-session-vm-owner-43c4
scripts/repo-python scripts/compare-linked-function.py --unit apply-secondary-item-power-pickup
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-vm-owner-43c4
scripts/repo-python scripts/test-secondary-item-power-pickup.py
```

The real-CRT driver links the actual pickup, actual settings helper and real VM
construction for the physical item fixture. Reference refresh, popup, sound and
cap notification are explicit boundaries. Examples cover full/over-limit power,
score cap and wrap, noncrossing increments, signed quotient crossings, both
adjustment limits and wrap, and callback-modified position/adjustment reloads.
The current VC9 i386 real-CRT examples pass. The paired cleanup producer remains
482/native482/all45/full27 after this genuine caller integration; its strict
field comparison still rejects it. Lightweight CI and generated progress checks
are separate from those native comparisons.
These fixtures do not execute the original item pool, emitter refresh, rendering,
sound queue or original-game frames; those dependency/runtime gates remain open.
