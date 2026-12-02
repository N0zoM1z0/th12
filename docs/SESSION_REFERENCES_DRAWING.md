# Reference drawing and registered callbacks

The complete84-byte owner437600 has ordinary source in
SessionReferencesDrawing.cpp. It returns1 on both paths. State2 at ownerA28
skips drawing and all VM writes. Other states update the primary VM14's offset:
The renderer pointer is captured before those writes. X is float-rounded
`(double(position.x)+32.0)+192.0`, Y is float-rounded
`double(position.y)+16.0`, and Z copies position.z. Actual45C900 receives the
renderer4CE8CC and that VM; its result is ignored. Keep the two double X adds
and the final float rounding: separate float adds differ for large coordinates.

The native drawing interface is EAX owner, EAX result, RET. Its exhaustive5
linked fields are renderer4CE8CC, double constants4A3D70/4A3D28/4A3D68 and actual
45C900. VM offset430/434/438 and position97C/980/984 must not be confused with
the VM's own position424/428/42C. Nominal original types remain unproved.

Initializer435AE0 registers the update facade437660 at435B93 and drawing facade
437670 at435BE8. Both callbacks receive real context in ECX. Update7 pushes that
receiver, calls actual stack/RET4 service436BA0 and returns its EAX value; this
complete normal-COFF unit is exact with its sole relocation. The2652-byte update
state machine remains unsourced. Drawing10 moves ECX to EAX, pushes ECX, calls
437600, restores its caller stack word and returns the result. Its public
fastcall declaration and ordinary source body preserve the logical interface;
register scheduling and exact codegen are checked separately.

Both callbacks were missing inventory entries. Canonical-byte review recovers
the complete3-instruction/7-byte and5-instruction/10-byte extents. Update has12
preceding and9 following INT3 bytes; drawing has9 preceding and6 following.
Bounded whole-image absolute-word and .text near-transfer scans identify the
actual initialization stores435B96/435BEB and no exterior interior entry.
Raw long-conditional and short-transfer scans also find no exterior interior
candidate for either callback.
437600's maintained boundary review covers17 instructions/84 bytes, with no
alignment or unknown bytes; its actual call is437673. Origin remains
indeterminate for all three owners.

The first small drawing context contained actual SceneAnimationVmDrawing.cpp
but no independent renderer source input. Its whole drawing contribution was
77/native84/all4-vs5/full68 including7 missing; renderer input was specialized
away. Adding the existing independent SceneVmDrawingProbe restores all5 fields
and gives83/native84/full65 including1 missing; private receiver/renderer
registers and scheduling still differ. The callback remains5/native10/all1/
full10 in both contexts. Neither diagnostic has exact credit. The maintained
recipe now supplies the full existing drawing-provider graph, including its
established normal-COFF math providers. Drawing and its callback share one
primary source/image, so selecting both performs one cold build. Do not repeat
the provider-free or independent-renderer-only contexts as a proposed fix.

The full provider graph restores the actual service's EAX VM/stack renderer
interface and84-byte caller extent. Before the renderer snapshot correction,
all5 fields are present but50 complete byte positions differ: receiver is ECX
and the global renderer load is late at offset60 instead of native offset15.
The callback remains5/10/full10. The native load precedes all VM offset stores;
the source now captures that pointer explicitly before those writes. This is a
real read/write ordering observation, separate from obtaining an equal size.
The selected cold replay after this source correction is byte-identical to
the prior full-provider contribution:84/native84/all5/full50, with the same
ECX receiver and late scheduled renderer load. The callback is5/native10/all1/
full10. Strict comparison rejects drawing field offsets and callback size.
Early source capture alone does not constrain the pinned compiler's scheduling;
do not repeat that hoist, add volatile or change ABI declarations to force it.
The actual initializer/chain caller graph remains the next substantive context.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-session-references \
  --unit session-references-draw-callback --unit session-references-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-session-references
scripts/repo-python scripts/compare-linked-function.py --unit session-references-draw-callback
scripts/repo-python scripts/compare-coff-function.py --unit session-references-update-callback
scripts/repo-python scripts/test-session-references-drawing.py
```

The real-CRT source driver uses actual drawing and callback sources with explicit
drawing/update service fixtures. It checks state2, other positive/negative states,
double-to-float rounding at536870912, negative-zero Z, offsets, ignored drawing
status, update return forwarding and bytewise preservation of all other owner
storage. An explicit renderer-read accessor in the drawing test TU also observes
the global-read point before any VM writes; state2 performs no such read. The
other fixture TU uses the real pointer variable. It exercises owned source only;
renderer internals and original-game
runtime equivalence remain separate. Initialization/factory observations are
retained in [the next owner notes](SESSION_REFERENCES_INITIALIZATION.md).

The current three-source real-CRT driver passes. One bounded old late-read source
control, compiled with the same observer and fixtures, is rejected with the
expected exit42 and diagnostic before the drawing service runs. The membrane
validates source-level snapshot order; it does not make the uninstrumented native
comparison exact. Lightweight CI, generated progress and diff checks pass. Raw
comparison/test families and the private control source are removed after
terminal verification under the artifact policy.
