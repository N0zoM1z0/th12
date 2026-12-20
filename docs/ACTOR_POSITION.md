# Actor world position and shared reference state

Five complete TH12 owners now have natural C++ source derived from the TH11
position/lifetime implementations after independent native review. Each existing
extent has complete instruction/CFG/return/neighbor coverage and no external
interior entry. No candidate boundary or inventory denominator is changed.

| TH12 entry | Operation | Native bytes | Canonical status |
| --- | --- | ---: | --- |
| 00412570 | QuantizeSecondaryReferencePosition | 133 | 133-byte frontier, 38 byte differences |
| 00412610 | SetSecondaryReferenceRefreshFlags | 54 | Exact |
| 00412660 | TrackSecondaryActor | 21 | Exact |
| 00412690 | SecondaryActorReferenceStatus | 32 | Exact |
| 00413700 | UpdateSecondaryActorPosition | 306 | Exact |

## World composition and bounds

The world-position owner receives the actor state at +1040, rather than the
complete actor. It adds local +68 and offset +9C positions into a float-rounded
temporary, subtracts world +34 into another float-rounded velocity temporary,
stores world velocity +40 and calls the actual shared motion composer at
00464DB0. Replacing this chain with a direct sum changes cancellation cases
and bypasses the world's selected motion mode and XY quantization.

TH12 state flag **00010000h** enables bounds, replacing TH11's 00002000h. Bound
center X/Y is +15F4/+15F8 and width/height +15FC/+1600. Half-extents use double
0.5. Ordered, strict lower-then-upper comparisons clamp X and Y independently.
There is no sorting of negative extents, finite-value guard or Z clamp. In the
enabled branch, all three local position components are then recomputed as
world minus offset. The pre-clamp world velocity survives. With bounds disabled,
local position is left alone.

The actor state updater at 00413840 calls this owner after composing local and
offset motion. The instruction dispatcher at 004154D0 also calls it after
recomposition.

A shared world-position reference restores the native base for both vector
subtractions and the rounded delta stores. Selecting the flag byte through
ordinary integer narrowing restores the native test at +16BA without a new
flag representation.

### Match the complete world-position owner

Give the final local subtraction a shared reference to the offset position,
and spell the Y and Z sums with the local operand first. Together these
changes recover the native first loads of offset Y/Z and the final x87
Z subtraction before publication of local X and Y. Reordering the sums
alone, replacing the final aggregate assignment with `memcpy`, and writing
the aggregate component by component all leave the former 25 differences.
The scalar-store variant instead gives a 298-byte body and moves the frame.

With the actual composer, the selected cold primary is **306/306 exact**.
Both linked fields (composer at +100 and double half at +125) and all
bytes agree, including the ESI actor input and the bound path's store order.
The focused VC9/CRT position fixture passes. Boundary review still covers
the same complete extent; original TU and origin remain indeterminate.
Exactness of this primary graph does not transfer its private register
allocation to the dispatcher or the actor-state updater. Retained-object
relinks preserve the complete **17,624/17,740** dispatcher and
**4,654/4,773** state update, including their decoded field positions and
local destinations. Their position provider remains 306 bytes with both
native field positions; the role-bound byte differences fall from 57 to 38.
Both graphs still use EDI for the actor rather than the native ESI.
The affected `update-script-viewer-with-factory` cold replay retains all
1,228 bytes and 78 bound fields with zero differences.

## Reference position and refresh cells

The existing pointer at 004B4514 is reused with its existing C++ declaration.
`SecondaryReferenceStateView` is another partial physical projection of that
same owner, not a new global, allocation-size claim or original player-class
identification. Existing constructor/lifetime views and producers are unchanged.

Quantization caches that owner, multiplies input X/Y by double 128 and truncates
each result to signed integer at +988/+98C using the actual VC9 conversion
boundary at 004931E0. It writes normalized float X/Y at +97C/+980 by multiplying
the integer values by double 1/128. Input Z and destination Z +984 are untouched.
This is truncation toward zero, distinct from motion's downward floor to 1/100.

It then assigns **1**, rather than OR-ing a bit, to eight 32-bit refresh cells:
+8334, +8418, +84FC, +85E0, +86C4, +87A8, +888C and +8970. The independent
54-byte owner performs exactly those eight assignments on its supplied owner.
The quantizer contains its own stores rather than calling that helper. The
original record organization behind the E4h stride remains open.

The quantizer's sole identified caller at 0041AEFC supplies an XY position after
vector additions. The separate refresh call at 00436C07 follows a direct +98C
integer/+980 normalized-Y update. Native quantization finishes its two float
stores before refresh stores; the current equal-size compiler candidate
interleaves those stores. All five native address fields bind correctly, but
the complete replay still reports 38 byte differences. No partial match credit
is awarded, and FP exception-path equivalence is not established.

## Tracking and status

Tracking receives an actor in ECX and writes its identity to +8980 only when
byte +8984 is zero. It does not dereference that actor, allocate storage or check
the global pointer. A nonzero lock preserves the old pointer; an unlocked null
actor clears it. These offsets agree with actual actor destruction cleanup.
The real caller at 004143A4 passes state.owner and subsequently sets the lock.

The status owner returns integer one if signed status +C404 is nonzero or flag
bit one at +C414 is set; otherwise it returns zero. Other flag bits do not affect
the predicate. Its real actor-update caller is at 00413DF0. The status cell's
larger gameplay meaning remains unknown.

The two accessor owners pass pinned VC9 normal-COFF full-byte and complete
relocation replay. The refresh owner passes cold /GL PE/MAP/PDB-bound complete
primary ownership with its exhaustive empty address-field list. Frontiers retain
their full strict guards. No Oracle implementation changes are made.

## Source examples

```bash
scripts/repo-python scripts/test-actor-position.py
```

The executable links maintained position/reference and motion sources, actual
state-member construction and the real VC9 i386 CRT. It uses the separate TH12
runtime prefix and never runs a diagnostic anchor image. Examples exercise
negative truncation, same-owner input, untouched Z/adjacent storage, all eight
refresh assignments, locked/unlocked/null tracking and status-bit alternatives.

World cases cover Cartesian and polar composition, native clamp-bit selection,
negative extents, NaN comparison fallthrough, unchanged pre-clamp velocity,
local XYZ recomputation and a cancellation case where direct assignment would
return 1.25 instead of the actual source's 2.0. They also check surrounding
storage. These are bounded source-semantic examples, not proof of original
whole-game runtime equivalence, exception behavior or portability.
