# ASCII drawing callbacks

The now-sourced [ASCII initializer](ASCII_INITIALIZATION.md)401090/391 stores
two previously untracked callback addresses in separate draw-chain nodes. They are distinct native owners:

| Entry / end | Complete bytes | Reachable instructions | Source operation |
| --- | ---: | ---: | --- |
| 4014D0..4014D8 | 9 | 4 | Text pass with context and selector0 |
| 4014E0..4014E6 | 7 | 3 | Overlay with context |

Target-attested read-only explicit-span review and independent canonical decode
cover every byte and plain RET. Ten/seven preceding and seven/nine following
INT3 bytes separate their neighbors. Native startup instruction401159 stores
the first address in its field40115C; instruction4011AE stores the second in
field4011B1. Full-PE raw pointer/interior, fixed REL32 and bounded canonical
neighbor-control scans find no external interior entry. The analyzer project
is preserved without adding functions or changing mapped bytes.

The overlay entry value also occurs unaligned at rdata4A977D. That raw pattern
is not established as a pointer by this review, and is not an interior entry.
Do not classify surrounding numeric data as a callback table from coincidence.
Original nominal callback names, author and production TU remain indeterminate.

## Inputs, results and fixed targets

The framework's ordinary one-input fastcall callback convention supplies context
in ECX. Both native bodies push that value as their drawing owner's stack input.
The first additionally pushes pass selector0; the overlay invokes the text pass
with1 internally, so this selector has a real consumer. There is no unused EDX
formal or invented register ABI.

Text-pass target401790/340 reads owner and selector from the stack and has RET8
on both return paths. Overlay target402030/101 reads its stack owner and has
RET4. Its renderer-flush and camera calls take their independently reviewed
ESI renderer and EDI camera inputs from globals. These are the actual standard
stack arguments described by the declarations in AsciiSceneCallbacks.hpp.

The callbacks forward each real target's EAX result with plain RET. Source does
not manufacture a constant result, call a stub or supply a byte payload. The
text-pass body now has complete source and a340-byte/six-difference frontier;
the overlay has complete exact source below. Initialization391 is complete
exact. See [pass traversal and source scope](ASCII_TEXT_DRAWING.md).

## Cold exact comparison

Both complete functions pass pinned VC9 normal-COFF comparison with current
source/header/tool/target receipts and every relocation. The nine-byte owner
has its sole REL32 at+4 bound to401790; the seven-byte owner has its sole REL32
at+2 bound to402030. Both have zero differences and are accepted in matches.csv.
One cold object supplies both selected owners; no historical ASCII/rendering
cohort or Oracle infrastructure changes are involved.

```bash
scripts/repo-python scripts/replay-exact-units.py --unit ascii-text-draw-callback \
  --unit ascii-text-overlay-draw-callback
```

Select only these two after their shared source/header changes. The previously
accepted22-byte update callback uses its unchanged source and headers and was
not rebuilt merely because the new header also declares it. Native game runtime
and drawing semantics remain open beyond these complete static comparisons.


## Exact overlay owner

DrawAsciiTextOverlay402030..402094 now has complete natural source in
AsciiTextOverlay.cpp. Target-attested read-only review and canonical decoding
cover all26 instructions/101 bytes and RET4. Eight preceding and11 following
INT3 bytes separate neighbors; its actual entry reference is the seven-byte
callback's CALL at4014E1. The analyzer reports no external interior reference.
Its inferred float argument is not adopted: the real callback forwards context,
and the body forwards that stack word as the text-pass owner. Original nominal
names, types, authorship and production TU remain indeterminate.

Flush the current renderer, draw text pass1, then reload and flush the current
renderer again. Select runtime camera1 at+31C and publish activeCamera+54C before
ApplyStagePerspectiveCamera430A70. Reload activeCamera and the current device
after that call, pass the live viewport+CC to SetViewport, then publish index1
at+550 and return1. The text-pass result and SDK HRESULT are ignored. Do not
replace the perspective service with the distinct ApplyCamera430910, cache
the first renderer/device, retain a stale viewport pointer, or move index
publication before the SDK call.

The six-support-source diagnostic uses actual RenderBatch, perspective camera,
base camera/math and normal-COFF callbacks with independent renderer/camera
inputs. Complete cold primary PE/MAP/PDB comparison is101/101 with all11 linked
fields and zero differences, now accepted. Actual flush support remains213/
all8/full0; perspective support is361/all12/full15, separate from this primary's
acceptance. ESI renderer and EDI camera inputs arise naturally. The actual
text-pass declaration binds401790/RET8 with two real stack words. Its new actual
340-byte source is now linked in both contexts and still has six complete byte
differences, while the overlay retains101/all11/full0. Request rendering1848
now has complete source and a1840-byte/63-field frontier; its90-byte direct
sprite setter is complete exact. See [the actual request graph](ASCII_TEXT_REQUEST.md).
No diagnostic image was executed.

The four-source real-CRT driver executes maintained overlay/callback/flush code
with explicit text-pass and camera fixtures. Direct and callback cases check
selector1, ignored positive/negative drawing returns and failing SDK results,
current-renderer replacement during text drawing, camera/device replacement
during apply, live viewport forwarding, exact vertex stride and post-SDK index
publication. Both pass. These bounded source protocols do not render game text,
prove the original game's runtime or close the remaining text/request owners.
The new actual text-pass integration has its own
[focused source driver](ASCII_TEXT_DRAWING.md#scoped-validation).

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-ascii-text-overlay
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-overlay
scripts/repo-python scripts/test-ascii-text-overlay.py
```

At initial acceptance only the new owner was cold-built. Existing normal-COFF
callback inputs were unchanged; their actual object was compiled as support without replaying the
historical canonical callback units. Select the overlay after separate TU/root
edits, and providers' actual canonical/consumer contexts after provider edits.

After linking actual immediate/request/glyph sources, select the five connected units
listed in [the request workflow](ASCII_TEXT_REQUEST.md#rebuild-and-source-examples)
for shared source/root changes. The separate overlay TU occurs in each context. Do not rerun only the old declaration-backed
context after changing either actual body. The normal callback source/header
inputs remain unchanged; no historical canonical callback replay is needed.
