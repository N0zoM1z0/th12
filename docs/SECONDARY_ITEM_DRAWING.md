# Secondary item pool drawing (00427230)

The complete335-byte owner is called by the retained-pool draw callback
through its tail at004273D8. It visits the first 0xA58 (2648) records,
not the full 2664-record allocation. It skips state-zero records and
records whose primary VM lacks flag1. For an eligible record, the
primary position receives item X+32+192, Y+16 and Z, and the secondary
position receives the same vector. If the resulting primary Y is less
than 8, the secondary Y is set to24. The native alpha computation uses
the rounded difference from8 and the actual 1/32 and255 double
factors, truncates to a signed integer and stores its low byte (the
source uses the pinned VC9 unsigned-char conversion). No added clamp
to zero or absolute value is justified. The >=32 comparison chooses
255, although ordinary ordered inputs on this branch give a negative
difference. The native unordered Y path draws the primary VM. The
selected VM is drawn via the real DrawSceneAnimationVm body; only
afterward is the record's +9B8h selector written to1 (secondary) or0
(primary). Skipped and last16 records are untouched. Result is1.

A first full implementation used the allocation bound and a pointer-end
loop (366 bytes); the loop count was corrected to the observed 0xA58
before retention. An ordinary remaining-count loop and local reference
to the primary position recover the native EDI record and ESI Y-field
cursor, complete335-byte extent and floating-point arithmetic. The
selected cold PE/MAP/PDB contribution has all13 fields role-bound
and69 differing positions in the shifted-field diagnostic. Strict
comparison rejects the differing linked-field layout. The maintained
DrawSceneAnimationVm body participates in the selected link; its
transitive unresolved dependencies use the existing non-runnable
address-anchor harness, not replacement implementations. Its candidate
renderer is passed in ECX rather than the native stack word. The
remaining differences include vector transfer scheduling, two draw
call ABIs and the loop tail. No exact or original runtime claim.

## Focused source execution

The real-CRT fixture `scripts/test-secondary-item-drawing-and-tween.py`
checks active/inactive/disabled items, the ordered Y=8 boundary, the
secondary VM position and low-byte alpha conversion, draw selection,
post-draw marker writes and the excluded final16 records. A test-only
renderer observation boundary records the actual VM pointer and old
marker, and returns a failure value to demonstrate that the marker
write still follows the draw. The non-runnable comparison context
continues to link the actual maintained renderer body. This fixture
does not execute that renderer or establish original-game runtime
equivalence. All examples pass.
