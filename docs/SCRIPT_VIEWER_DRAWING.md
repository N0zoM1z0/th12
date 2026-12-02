# Script viewer drawing and callback

The complete native Draw40F350/768 and registered callback40F660/10 now have
ordinary source in `ScriptViewerDrawing.cpp`. Callback10/all1 is complete
exact. Draw768/all59/full408 remains nonexact with strict field-layout rejection.
These are separate from the
exact constructor/registration/factory/name/destructor primary context. A new
Draw member declaration leaves its physical790h layout unchanged; no historical
header cohort is selected for that declaration-only extension.

## Native behavior

Every call first queues `SprtView\n` at0/0/0 through actual small-font
formatter401720. It then freshly reads state30 and switches states1..4:

| State | Native behavior |
| --- | --- |
| 1 | File/no-file at42/16; subroutine name or signed index at42/26; Quit at42/36; cursor at32/(current*10.0+16.0); restore white; optional VM draw |
| 2 | SetFFFF4040, Loading and selected filename at32/16; restore white; return1 |
| 3 | SetFFA0A0A0; signed truncated position77C/780 as `Pos %.3d %.3d` at32/16; restore white; optional VM draw |
| 4 | Signed master count70 as `Enemy %d` at500/240; return1 |

Other states return1 after the heading. State1 tests signed count for nonzero,
not positive. Entry names come from actual master64/program8C/subroutine stride8.
Native rereads the published ASCII receiver for every request and color reset;
formatter boundaries may replace it. State and selection fields are also read
after earlier requests. Menu cursor arithmetic uses double10 and double16 before
its single float store; converting the integer to float first loses information.
The coordinate status reads use real VC9 ftol2_sse4931E0.

Only states1/3 reach flag78C bit2 and VM2C8 drawing. The VM position424 becomes
320/240/0; native reads renderer4CE8CC before storing the final Y/Z fields and
calls actual DrawUnrotatedAnimationVm45A9F0. Its result is ignored; viewer returns1.
The callback receives ECX, saves EDI, moves context to EDI, calls Draw and restores
EDI. A direct-only diagnostic caller cannot prove this address-taken callback ABI.

The source uses the established full owner, selection and VM fields, plus a
read-only CameraVector projection within unknown77C. A local numeric vector
constructor expresses value initialization; it does not establish original
nominal ancestry. Recovered textual constants are ordinary source strings with
explicit symbols. TH10's related Draw corroborates the state/format structure;
TH12's native offsets, arithmetic and compiler context remain authoritative.

## Extent, fields and source context

Draw has176 instructions/749 code bytes through RET,3 alignment bytes and a
16-byte four-entry table. The table maps states1/2/3/4 to40F3F0/40F38E/40F57C/
40F536; both table address and all four destinations are fixed owner-local roles.
There are5 preceding INT3 bytes; the following40F650 tail is a separate5-byte
update callback, not padding. Complete whole-file raw exterior interior-pointer
and E8/E9 relative32 scanning finds no candidates. The sole raw draw entry call
is40F663. Existing reviewed Draw boundary and indeterminate origin remain.

The recovered draw callback gap has5 instructions/10 bytes,11 preceding and6
following INT3 bytes, one call and no unknown/interior bytes. The actual
registration40EAD0 publishes its address. Its independent boundary/origin review
adds no authorship attribution. The current public inventory still has gaps.

The native manifest accounts for all59 fields: globals, floats/doubles, textual
constants, nine formatter calls, two CRT conversions, VM draw and five owner-local
fields. Callback has one direct field. Exhaustive native operand review is
independent of the candidate decoder. Full PE/MAP/PDB ownership and cold receipts
are required; size equality and masked diagnostics are insufficient.

Both units share one selected12-TU producer with actual small/ordinary formatter,
queue, unrotated renderer, geometry/state/batch/math providers and independent
provider callers. The chain-element callback edge must expose the actual address,
not just call it directly. Diagnostic address anchors are never executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-script-viewer \
  --unit script-viewer-draw-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit script-viewer-draw-callback
scripts/repo-python scripts/test-script-viewer-drawing.py
```

## Directed comparisons

The initial direct-only callback root gives Draw676/native768,55/59 decoded
fields and420 differing/missing positions including92 missing bytes. The common
post-switch VM tail is merged instead of duplicated for states1/3. Callback8/
10/all1/full10 also rejects: its internal direct caller permits EDI preservation
to move outside the callback. These are strict size failures, not exact units.
No padding, register declarations, fictitious parameters or copied bytes close
them. The next cold producer adds actual callback/context publication through a
caller-supplied ChainElement; its verified result follows below.

The callback-address escape closes the complete callback10/all1 with zero
differences while leaving Draw676/768/all55/full420 unchanged. Same-image
actual small formatter103/all4, ordinary formatter80/all4 and queue207/all0
also have complete zero-difference support contributions; no duplicate canonical
credit follows. The direct-only root is discarded.

The initial late-renderer source is rejected by the bounded source observation
with expected exit42: it reads renderer after VM Y/Z writes. The current directed
source moves renderer capture before VM assignment and calls a shared inline
preview helper from states1/3. This preserves the native conditional calls and
result1 without a manufactured ABI or inert operations. Its cold result is checked over the complete Draw and callback, including all
local fields, as recorded below.

## Bounded source protocols

The four-source VC9 i386 CRT driver executes actual Draw, its callback, small
formatter and queue. A single explicit DrawUnrotated rendering fixture observes
VM identity/final coordinates, captured renderer and ignored failure status.
Only the drawing TU redirects its renderer-global read to an accessor; only
the small formatter TU redirects vsprintf to an observer that calls real CRT
formatting first. Neither redirect appears in native comparison.

All thirteen cases pass in the final real-CRT driver. They cover four out-of-range states; menu with no file/master, signed
negative file count and real program names; loading; signed enemy count; status
with and without VM drawing; nondefault x87 rounding; and two request-boundary
mutation protocols. Raw viewer bytes remain unchanged except the established
VM position and explicit fixture mutations. ASCII record fields, copied options,
font1 and outer redzones are checked.

A heading observer replaces the ASCII global, changes state0 to2 and selects
the second file; the loading observer replaces ASCII again and changes state
back to1. The heading/Loading records must stay on their originally captured
receivers while final white restores the current receiver. The path must return
without drawing despite the later state mutation.

The menu observer replaces master/program and selected subroutine after the
file request, then replaces ASCII after the entry request. Quit changes the
folder selection to16777217. Cursor then replaces ASCII, enables the preview
flag and changes renderer. The expected cursor Y bits4D200002 distinguish native
double arithmetic from an early int-to-float conversion. Entry names distinguish
the newly published master/program from a cached one. Final white and rendering
must use the current globals; the renderer accessor changes its global after
returning the captured pointer. These protocols do not establish original-game
runtime or malformed-input behavior.

The per-state preview control restores the full768-byte contribution and all59
candidate fields, preserving callback10/all1/full0. Complete normalized Draw
still has408 differing positions and strict field-layout rejection. Its cursor
path reclaims Quit's4-byte argument before the cursor request and another4 after,
where native defers one8-byte reclaim. This adds three live code bytes and shifts
later blocks/fields by three, replacing the native final3-byte alignment. Loading
and enemy returns also have different instruction scheduling. Equal total extent
therefore earns no exact credit. The final bounded spelling makes the preview
helper void and leaves the real result1 at the outer owner. Its fresh cold result
stays768/all59/full408 and callback10/all1/full0; this control does not improve
codegen. Do not repeat a void/int helper change alone. The final actual small
formatter103/all4, normal formatter80/all4 and queue207/all0 still replay fully
with zero differences in this image. Only callback40F660 enters matches.csv.
The later [update checkpoint](SCRIPT_VIEWER_UPDATE.md) supplies40EE80/1228 and
its exact tail40F650/5. Its spawn block retains a separate scheduling frontier.
