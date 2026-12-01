# ASCII text pass and request-rendering boundary

DrawAsciiTextPass401790..4018E3 now has complete natural source in
AsciiTextDrawing.cpp and an exhaustive23-field native recipe. The actual low
callback forwards owner/pass0; the exact overlay forwards owner/pass1. Both
inputs are stack words and the complete body returns1 with RET8. Read-only
attested Ghidra review and canonical decoding retain all340 bytes, both return
paths, nine preceding/twelve following INT3 bytes and no external interior
reference. Origin, original nominal types and production TU remain unknown.

## Queue and camera state

Start cached camera mode at1 and traverse138h-byte requests from owner+97C.
Compare request+128 against the passed selector before touching camera state or
calling the request renderer. The loop uses the signed count at owner+18F7C;
it reloads that count after each request call, and increments both the index
and the physical request pointer. There is no pass-owned queue clear, capacity
check or normalization of a negative count.

The legacy request.flags field at+11C is a full-word camera-selection value on
this path. Compare the entire value with the cache. On change, capture it before
flushing the current renderer. Nonzero selects runtime camera0 at+204; zero
selects camera1 at+31C. Distinct nonzero values still cause distinct flush/apply
operations. This is not a boolean cache or a bitmask test. Keep the existing
queue field names/layout until a wider semantic/type review is warranted.
TH10's corresponding draw loop uses an int currentViewport and a signed
viewportIndex; its compiler/profile and source layout are not copied to TH12.

Each camera operation publishes activeCamera+54C before the actual perspective
apply, reloads activeCamera and current device afterward for SetViewport, and
publishes the selected camera index+550 after that SDK call. This matches the
exact overlay's live-pointer protocol. At the end, a nonzero cached mode flushes
and selects camera1; cached zero skips that final operation. Empty and negative
counts also start with cached1 and therefore perform the final restoration.

DrawAsciiTextRequest4018F0 receives the captured owner and current request as
its two actual stack inputs. This caller does not consume its result. The
maintained void declaration models that use; it is not a fabricated body or
claim about original nominal return type. Its complete implementation is now in AsciiTextRequest.cpp, with a1840/native1848
frontier; see [glyph request contracts](ASCII_TEXT_REQUEST.md).
The text and overlay diagnostic graphs now include one another's real source,
actual renderer/camera/math providers, the normal callbacks and independent
renderer/camera inputs. Their anchor images are never executed as games.

## Complete cold frontier and excluded forms

The first complete primary is340/native340 with all23 native linked fields in
their required positions, but strict replay has six byte differences at+24,
+34,+89,+221,+225,+242. They are the actual counter/cache stack displacements:
native keeps counter in its local frame and camera mode in the dead owner
argument's home; candidate swaps those locations. Equal sizes, matched fields
and the other334 bytes do not grant exact credit.

A separately declared counter initialized before the cache produces344/340,
all23 fields and67 full differing/extra positions including4 extra. Moving that
initialization back into the for statement restores340/all23/full6. A signed
camera cache, following TH10's logical viewport role, also leaves340/all23/full6.
Both forms were discarded, retaining the simplest unsigned-cache/for-local
counter source. Do not repeat those declaration/signedness trials or add a
volatile/inert slot. The actual request renderer now supplies that source context; it leaves these
six byte differences unchanged. Final selected cold replay of the retained source reconfirms
340/all23/full6. The overlay remains complete101/all11/full0 in every tested
actual-text graph; its original fixed callee bindings are preserved.

## Request owner and full extent

Do not replace the reviewed1848-byte4018F0..402027 inventory extent by the
analyzer's1787-byte instruction body4018F0..401FEA. Native RET8 ends at401FEA;
401FEB is one alignment byte and401FEC..402027 contains fifteen DWORD switch
targets in three tables (five/four/six entries). The analyzer's15 reported
external-interior references originate in those owned table bytes and point
into the instruction body. They are not15 independent external code entries.
Actual direct callers are401865 in this pass and402187 in the adjacent254-byte
owner. Recover and compare complete code/data ownership before accepting this
larger request renderer. Its now-sourced strlen scan, VM updates and glyph
drawing remain separate from the pass owner's queue/camera traversal. The
90-byte direct sprite setter is complete exact; the full request remains a
frontier. See [current results and the next geometry context](ASCII_TEXT_REQUEST.md).

## Scoped validation

Source edits now affect the five connected immediate/request/glyph/pass/overlay recipes,
because each uses the actual provider graph. Use the selectors in
[the request workflow](ASCII_TEXT_REQUEST.md#rebuild-and-source-examples). Existing
normal-COFF callback declarations and sources are unchanged, so their original
canonical units need no historical replay just because they compile as support.

```bash
scripts/repo-python scripts/build-match-unit.py --unit format-and-draw-ascii-text \
  --unit draw-ascii-text-request \
  --unit bind-ascii-glyph-sprite --unit draw-ascii-text-pass \
  --unit draw-ascii-text-overlay
scripts/repo-python scripts/compare-linked-function.py --unit format-and-draw-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-request
scripts/repo-python scripts/compare-linked-function.py --unit bind-ascii-glyph-sprite
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-pass
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-overlay
scripts/repo-python scripts/test-ascii-text-request.py
```

Run scripts/test-ascii-text-drawing.py after actual pass changes and
scripts/test-ascii-text-overlay.py after actual overlay changes. Those separate
fixture-backed source inputs were unchanged during the request follow-up;
their earlier passing results were not rerun merely for a new dependency in
the native comparison graph.

The new five-source real-CRT driver passes all six bounded examples using
maintained pass/overlay/callback/flush code with explicit request/camera fixtures.
It covers empty/negative
counts, selector filtering, full-word mode changes2->1, count growth/shrinkage
inside a request, mode mutation during flush, current-renderer replacement,
late camera/device/viewport reads and the actual overlay callback chain. It
asserts that cached zero leaves pending vertices unflushed. These examples do
not render glyphs or prove original-game runtime equivalence or portability.
