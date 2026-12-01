# ASCII glyph requests and direct sprite binding

DrawAsciiTextRequest4018F0 now has complete natural source in
AsciiTextRequest.cpp. Its reviewed1848-byte owner includes1787 instruction
bytes, one alignment byte and fifteen DWORD switch targets in five/four/six-
entry tables. Both actual callers supply owner/request stack words; RET8 and
ignored result remain separate from the unestablished original nominal type.
The analyzer's table-origin interior references are owned data references.
Full ownership must include those tables before any exact acceptance.

## Initial state and font metrics

Scan strlen before writing the VM. Set primary-VM flags to
(old & FFAFFFFFh) | 280001h, copy the request position and set both scales plus
flag8. The word currently named AsciiSceneView::digits at+18FAC supplies the
default character advance; its constructor sets9. Its role here is spacing,
not a decimal digit count. Existing shared names/layouts are preserved.

| Font | Initial advance, rounded to float | Line height | flags2 bit1 |
| --- | --- | --- | --- |
| 0 or outside1..5 | owner+18FAC * scaleX | 14 | Set unless scaleX equals1 |
| 1 | 7.0 * scaleX | 9 | Clear |
| 2 | 7.0 * scaleX | 10 | Clear |
| 3 | 12.0 * scaleX | 16 | Clear |
| 4 | 12.0 * scaleX | 16 | Set |
| 5 | 7.0 * scaleX | 10 | Set |

The7/12 constants are double; line heights are float. NaN scale does not compare
equal to1 in the default path. Other flag bits are retained. Do not force a
filter update per glyph: this initialization occurs once per request.

Horizontal mode0 centers; mode2 right-aligns; other values leave X unchanged.
Right alignment scans periods individually for fonts2/5 and commas for3/4,
subtracting4.0*scaleX for that character and the float advance otherwise.
Center alignment halves each such subtraction for font2 periods and font3/4
commas. Font5 centering instead uses strlen*advance*0.5, including periods.
Other fixed-width cases use one length multiplication. Preserve per-character
float stores in the special scans and the font5 asymmetry.

Vertical alignment0 subtracts half the unscaled line height;2 subtracts the
whole unscaled height; other values leave Y. Newline later adds scaleY*lineHeight
and resets X to the fresh, unadjusted request origin. Space adds the current
advance, including a narrow advance left by the preceding punctuation glyph.

## Sprite indices and drawing order

Characters are zero-extended for indexing. Fonts0/1 use byte-32 and byte+66.
Fonts2/5 reset advance to7.0*scaleX for each nonblank glyph; ordinary characters
use byte+179, with these explicit overrides:

| Character | / | : | - | * | % | $ | . |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Sprite | 237 | 238 | 239 | 240 | 241 | 262 | 242 |

Period sets the advance to4.0*scaleX after binding. Fonts3/4 reset advance to
12.0*scaleX and reset Y to the fresh request origin for each nonblank glyph.
They use byte+195 with /253, .254, s255, *256 and comma257. Comma changes advance
to4.0*scaleX and resets Y again to request.y+3.0, without scaleY multiplication.
Other font values bind no new sprite; drawing continues with the existing VM
sprite. No bounds, null, cleanup or fallback policy is invented.

Font3/4 reread the current character after storing Y. A cached byte before that
store fails a bounded overlapping-physical-view test: centering changes the
byte at the pen Y address, while the per-glyph reset restores it before native
instruction401DAF rereads it. The cached source fails glyph selection; the
retained explicit reread passes. This is a concrete native read boundary,
not a volatile slot or register directive.

Reload the owner's current file/sprite table at each binding site. SizeGlyph
loads the selected sprite's width/height and sets flag8. Shadow enabled by
request+124 uses black RGB and half the source alpha, adds double2.0 to X/Y,
builds and submits, then subtracts2.0 from the current post-call coordinates.
Reload the request color for the foreground. Each draw first builds all four
scratch corners, then reloads the current renderer and submits with flags1;
negative statuses are ignored. Advance X after the foreground call. The code
preserves live file, color, text, renderer and pen changes across these calls.

## Exact direct sprite/UV setter

BindAsciiGlyphSprite402390..4023E9 has independent complete90-byte/24-instruction
boundary review, three preceding/six following INT3 bytes, no analyzer interior
reference and indeterminate origin. Complete cold primary PE/MAP/PDB comparison
is90/90, exhaustive zero linked fields, zero differences and native EAX VM/ECX
sprite inputs. It is accepted independently of the larger request frontier.

Publish sprite+3F4 first, then copy UVs in this order: u0 to corners2/0, u1 to3/1,
v0 to1/0 and v1 to3/2. Ordinary chained C++ assignments reproduce all four native
single-precision temporary store/reload sequences. The helper changes no file,
script, size or flags and performs no file binding or busy check. Do not replace
it with the distinct392-byte AnimationDocumentView::BindSprite operation.
Original names, class spelling, authorship and production TU remain unknown.

## Complete cold results and next context

| Selected primary | Complete result |
| --- | --- |
| Glyph setter90 | Exhaustive empty field list; complete zero differences |
| Request1848 | Current immediate-caller graph: candidate1840, all63 fields role-bound,1351 full differing/missing positions including8 missing; strict size rejection |
| Text pass340 | All23 fixed fields, same6 stack-home differences |
| Overlay101 | All11 fixed fields, complete zero differences |

The request manifest includes18 local fields (three dispatch addresses and
fifteen table entries),20 direct calls and25 other external fields. The private
nonexact diagnostic preserves candidate-relative local destinations; it grants
no exact credit and does not change the strict comparator.

## Historical source and geometry controls

Before immediate-caller integration, the early VM-pointer source gives1836/
all63/full1719 (12 missing).
Direct owner field expressions with late method-receiver capture give1836/
all63/full1554; the retained character reread gives1840/all63/full1588 (8 missing).
Do not discard a correct read boundary merely for a smaller byte-difference
count. The setter stays90/full0 and overlay101/all11/full0 in every selected
cold graph. No Oracle infrastructure change or historical cohort replay was
needed.

A remaining real protocol gap is the geometry provider: candidate1100/native1141
receives the third corner on the stack and RET12, where native uses EBX and
RET8. The VM remains ESI and fourth corner EDI. Submission support is1335/native
1320. Neither support owner gains exact credit. The request retains EBX owner/
EBP request versus native EBP owner/EDI request and a different scratch frame.
Investigate actual geometry dispatcher/caller ownership/context before changing
logical argument order or adding a register/ABI workaround. Its canonical graph
also includes AnimationVmRotation.cpp, AnimationGeometryMode.cpp and the genuine
animation-geometry-dispatch context; these are not yet in this new request graph.

A bounded addition of those three providers and a genuine independent corner-
array dispatch input does not close the protocol. Its complete cold request
primary remains1840/native1848, all63 fields role-bound and1588 full differing/
missing positions. Geometry remains1100/native1141 with third corner stacked/
RET12 and two calls to the non-inline floor adapter; submission remains1335/
1320. Strict request size acceptance rejects it. This trial completed only the
request primary; the remaining three planned producers were stopped after the
hypothesis was disproven. The probe/recipes were restored to the prior source
checkpoint. Do not repeat this caller addition alone or infer exactness from
unchanged sizes. Raw native review confirms the same ESI VM, EBX third, EDI
fourth and two-stack-corner protocol at all five direct call sites, including
43E1C4 in the still-unsourced43DEC0 owner.

A separate /Ob2 override for only the geometry support TU in the unchanged
request graph does inline the two floor adapters, but geometry becomes1110/
1141 and still has a stack third corner/RET12. Request remains1840/all63/
full1588 and is rejected. This differs from the canonical array/quad geometry
graph's1104/1141 and native three-register/two-stack inputs after inlining;
see [the independent floor controls](ANIMATION_DRAWING.md#bounded-floor-inlining-controls).
The request probe still introduces four unrelated corner pointers through the
older drawing root. Adding the array dispatcher alone leaves that extra call
edge present. The combined control below separates that extra edge from the
floor-inlining result without changing the logical builder signature.

The combined control has also completed: replace the old drawing root entirely
with the real array/quad dispatcher, remove all four unrelated corner inputs,
and retain the geometry-only /Ob2 override. Its twelve meaningful root inputs
use no inert words or register declarations. The complete request still gives
1840/all63/full1588, geometry1110/1141 with a stacked third corner/RET12, and
strict size rejection. Thus the extra probe edge alone is not the cause; do not
repeat this replacement or claim that removing it repairs the protocol. All
trial source/profile/recipe changes are discarded. The retained checkpoint is
unchanged at that checkpoint. Its next source owner was immediate variadic
drawing4020A0/254; that owner is now exact, as described below. The43DEC0/872
direct geometry caller remains unsourced.

## Rebuild and source examples

The immediate formatter, request, glyph, pass and overlay share the actual
glyph/text/geometry/submission graph with independent meaningful inputs. Select
all five after shared source/probe changes; do not rebuild unrelated historical
renderer/camera primaries merely because their providers compile here.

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
scripts/repo-python scripts/test-ascii-immediate-text.py
```

The three-source real-CRT driver executes maintained request/setter code with
explicit geometry/submission fixtures. It passes all font/special-character
indices, unsigned high bytes, unknown-font sprite reuse, NaN/scaled filtering,
font5 alignment asymmetry, unscaled vertical alignment, newline/space state,
comma Y reset, odd/transparent shadow alpha and late file/text/color/renderer/
pen changes. A targeted negative/positive control covers the post-Y-store
character read. The fixture-backed text/overlay drivers' source inputs were
unchanged and their earlier passing results were not repeated. These source
examples do not establish lower-renderer exactness, original-game runtime
comparability or portability. Diagnostic anchor images are never executed.

## Current immediate-caller integration

The other direct caller4020A0/254 now has complete exact source in
AsciiImmediateText.cpp. Its real variadic member formats, copies/stamps a stack
request and invokes this owner directly. See [the immediate drawing contract](ASCII_IMMEDIATE_TEXT.md).
Its bounded real-CRT driver separately verifies late option reads and bypass of
the queue. The lower request/pass/overlay fixture sources are unchanged.

The retained complete immediate-caller graph changes the request frontier to
1840/native1848, all63 fields role-bound and1351 full differing/missing positions
including8 missing. Its native0Ch local frame is now restored, while EBX owner/
EBP request still differ from native EBP owner/EDI request. Geometry remains
1100/1141 with stacked third corner/RET12; submission remains1335/1320. This is
an actual source-dependency improvement over the older1588-difference context,
not an exact admission or reason to manufacture a frame/register assignment.
