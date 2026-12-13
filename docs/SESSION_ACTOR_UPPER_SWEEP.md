# Explicit owner upper-line sweep and actor continuation

The complete native owners at 0040CBE0--0040CCF2 (275 bytes) and
004150C0--004151EB (300 bytes) form a distinct pair. Their full decoded
extents, terminal RETs, CC separators, full-text relative scans and raw
image absolute interior scans establish the boundaries. The record
owner calls the continuation at 0040CCE5; its own original caller and
nominal source names remain unknown.

The explicit record receiver supplies 2000 slots at +64h, stride 9F8h.
Under distortion flag 1 in phases 96 through 99, round the half-width
after division by three. Skip empty/state-three records and, if requested,
filtered records. The X interval is center.x +/- halfWidth; the record Y
cutoff is inclusive. Reject only ordered out-of-range comparisons, so
unordered components can pass. The X bounds retain the wider arithmetic
rather than first rounding the computed bounds to float. For an accepted
record, invoke the maintained cleanup, then test its live position
against the actual screen bounds (2,2) before the optional type-nine
item. Always call the distinct actor continuation with the adjusted
width and original center.

The actor pass walks the current master's list, capturing the successor
before an item callback can change the current link. It requires bit
800h and ordered X membership, with a strictly lower Y than the cutoff.
Unlike the record scan, equality in Y and unordered comparisons fail.
Subtract 99999 using the observed wrapped/scaled counter protocol,
then test the separate actor screen-bounds provider and emit the item
when requested. The source preserves the target's comparison semantics
rather than conflating the two gates.

Initial cold contributions were 285/275 and 297/300. Explicit wider
X-bound arithmetic and the selected ordered operand spellings restore
the native unrounded x87 expressions. Moving the record cursor
advance before the remaining-count decrement gives a complete 275-byte
owner with all nine linked fields at their exact offsets and eight
differing bytes (51--54, 56--59), confined to the order of the cursor
LEA and constant loop-count load. Explicit separate position cursors
gave 38 differing bytes or 289-byte extent and were rejected. The actor
continuation is 300/300 with all six fields at native offsets and 130
differing bytes, largely register allocation. Both selected complete
cold replays report mismatch, not exact.

The expanded actual-counter VC9 CRT circle/upper-sweep fixture checks
both scans, X equality/outside, inclusive/strict Y and unordered
distinctions, optional filtering, phase-dependent scaling, final slot
and out-of-range sentinel, adjusted actor counters, captured successor,
live position after cleanup and an X-bound example where premature
float rounding would change the result. All pass. The cleanup/item
observation boundaries in this test do not replace their production
providers in the selected cold graph.
