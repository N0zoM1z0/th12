# Actor ending, drop distribution and pooled item creation

R04 C's remaining ending service reaches a drop distributor and pooled item
factory. Their lower geometry/motion helpers now have maintained natural C++
source. The complete item factory now has maintained source and passing actual-
provider examples. Distribution and ending remain unmapped; implement them in
that dependency order. This register does not claim completed actor execution.

| Entry | Native bytes | Current operation/status |
| --- | ---: | --- |
| 0041C9D0 | 30 | SecondaryDropEllipse::Set, maintained source; cold 26-byte frontier |
| 00427D00 | 30 | SecondaryItemVelocity::Set, maintained source; cold 32-byte frontier |
| 004273F0 | 1798 | CreateSecondaryItem; complete source, cold 1761-byte frontier |
| 00412140 | 451 | Drop distribution; depends on the actual factory |
| 00414AF0 | 362 | Actor ending; depends on distribution/factory and existing sound/ANM services |

## Native helpers and complete comparison

Ellipse output is two floats: cosine(angle) times width, sine(angle) times
height. Item XY velocity uses the same speed for both products. Native helpers
take their output in ECX, keep the receiver through a stack cell, execute one
FSINCOS and return RET12/RET8. Both complete 30-byte owners contain eleven
reachable instructions, one return, no address fields and no external interior
references. Ellipse is called only by 451; velocity is called by 1798 and pool
update 425C20. Original nominal types, authorship and TU/source form remain unknown.

```bash
scripts/repo-python scripts/test-secondary-drop-math.py
scripts/repo-python scripts/build-match-unit.py --unit secondary-drop-ellipse --unit secondary-item-velocity
scripts/repo-python scripts/compare-linked-function.py --unit secondary-drop-ellipse
scripts/repo-python scripts/compare-linked-function.py --unit secondary-item-velocity
```

The retained VC9 /GL /fp:fast context emits complete 26/32-byte primary PE/MAP/PDB
owners, both with zero decoded address fields. It uses separate FCOS/FSIN and an
EAX receiver rather than the native FSINCOS/ECX contract. Strict complete-size
rejection grants no exact credit. The hardware-trig profile is explicit evidence
for this context; original flags and source form remain open. No copied x87
instruction sequence, forced receiver, dummy argument or inert local obtains a
match. Genuine distribution/factory callers are the next producer evidence.

Real-CRT examples execute the maintained helpers with /fp:fast over actual
nonuniform ellipse/velocity inputs, negative magnitude, quarter-turn and
negative-zero cases. Test input construction uses /fp:precise: the first driver
compiled its negative-zero literal under /fp:fast, which emitted FLDZ at the
call site and failed the sign-bit assertion. Inspecting that actual call proved
the input was positive zero. Preserving the data's sign bit fixes the test input;
the helper source and its fast profile stay unchanged and the original assertion
passes. This does not prove original-game runtime/FP exception equivalence or
close the FSINCOS/private-ABI frontiers.

## Distribution is not counter cleanup

Complete native 451 CFG covers all 122 instructions and no external interior
entry. The earlier planning label "counter handling" was provisional. It reads
the 58h area that construction calls an effect prefix: a primary type word,
nineteen count words and width/height at +50/+54. It visits only the first eighteen
count words, emitting numeric types 1 through 18; its final 76-byte clear includes
all nineteen count words. Primary type and dimensions survive. Preserve that
visited-versus-cleared distinction rather than extending the loop.

Its actual logical inputs are the descriptor on the stack and a position in
EDI. Decompiler placeholder ECX/EDX parameters are not additional API inputs.
The text RNG at 004CE568 supplies one initial angle even when no drops are
emitted. Each emitted drop directly consumes two further random values for
radius and angle update; called item/ANM services may consume their own RNG.
Counts and dimensions are reloaded around actual item creation, so callbacks
must not be bypassed by caching them at entry.

The signed RNG conversion here retains unsigned 32-to-double scaling/subtraction
before its float store. The existing signed-unit wrapper rounds the unsigned
value to float earlier, so reuse the generator rather than substituting that
wrapper's different rounding boundary. The signed unit is rounded before pi
multiplication; the radius uses a separately rounded unit and 0.5+0.5*unit. Native
Z adds double positive zero to position Z. Angle update uses float-rounded
signed-unit times pi, then quarter scaling and the prior angle plus half-pi,
before actual NormalizeAngle. No copied random return, safety clamp or skipped
last clear supplies those operations.

## Reuse the actual retained pool and ANM graph

Complete native 1798 CFG reaches all 457 instructions with no external interior
entry. Its record stride 9D8 and both embedded VMs agree with the maintained
[2664-record retained pool](SESSION_RETAINED_POOL.md); reuse its existing global
declaration at 004B44F0. No new item-pool global or allocation is warranted.

The existing records partition into 600 ordinary records at +14, sixteen special
records at +171254 and a 2048-record ring at +17AFD4. Numeric types 10..15 scan the
special group and publish state 6; types 16..18 use that group with state 8; type 9
uses the ring/state 5; other types scan the ordinary group/state 1. This explains
the complete allocation without a new capacity claim. Ring issue/index cells
and their signed arithmetic need their native semantics, not a replacement
unsigned-index policy.

A full linear group returns its end pointer instead of adding a null result.
A busy ring entry can be returned while the issue/index cells still advance.
The ordinary/special X bounds are -192/192, with actual unordered comparison
behavior is preserved by ordered comparisons, retaining NaNs. The special type groups differ in Y,
angle, speed, timer and VM publication. Types 4..7 additionally create a real
layer 23/script 100 ANM and queue sound 50. Other script selections use type+A5/B9.
Do not drop one path or leave optional pointers null to claim factory closure.

The velocity helper is the only previously missing direct factory callee.
Actual VM reset, timers, sound enqueue, script binding, allocation/publication,
VM-ID creation and Win32 locking already have maintained providers. Preserve
captured pool/file inputs and later global reloads across real ANM execution.
Finalize every field/callback/return contract before source acceptance; static
decompiler hypotheses alone do not prove original runtime behavior.

## Complete item factory checkpoint

`SecondaryItemFactory.hpp` projects the existing pool's opaque record ranges;
static offset/size checks agree with both maintained lifetime views. It adds no
storage/global and changes no existing accepted pool producer. The complete
factory retains all four groups, both full-group end pointers and the busy-ring
return/issue/index protocol. Variant selection uses the signed ring index with
moduli 4/8/16/32 and offsets 0/4/8/16 at issue thresholds 256/512/1024.

Types 10..15 increment the captured pool cursor and queue positioned sound 55
before capacity search, alternate quarter/three-quarter-pi motion at speed 1.5,
reset both timers and bind only the embedded primary VM. Types 16..18 clamp
nonpositive Y to positive zero, initialize only the first timer, and create a
separate layer-23 ANM with null position and flags zero. Its returned ID, not
the decompiler's apparent float argument, goes to record +968. The embedded VM
is only recolored on this path; its other bytes and the second VM/timer survive.

Ordinary items reset only their first timer. Types 4..7 additionally execute the
actual inlined allocation/bind/publication protocol for layer23/script100 and
queue sound50. Captured file input, pre-bind offset/layer, critical-section9,
post-execution runtime flag reload and subsequent actor-file reloads are retained.
The two embedded VM resets and +49D/+49C byte writes precede their actual binds,
even though binding may reset them again. No whole-record clearing substitutes
for the branch-specific writes.

```bash
scripts/repo-python scripts/test-secondary-item-factory.py
scripts/repo-python scripts/build-match-unit.py --unit create-secondary-item
scripts/repo-python scripts/compare-linked-function.py --unit create-secondary-item
```

The cold complete primary MAP/PDB owner is 1761/native1798, with exhaustive
decoding and 46 linked fields. All 46 uniquely resolve to the same native
destination multiplicities, including both imports and every global/constant/
callee; positions and code differ, so the strict full-size rejection grants no
exact credit. The actual factory caller still leaves the supported velocity
owner at 32/native30 bytes with separate FCOS/FSIN; this context does not close
the math leaf's private ABI. Native register allocation, timer/store scheduling,
embedded-bind setup and the nullable translated-position path remain codegen
work. Original TU/flags/nominal types and origin attribution remain open.

The real-CRT graph uses 48 maintained provider TUs, the actual ANM interpreter,
reset/binding/allocation/publication, sound enqueue, timer and math owners, plus
Wine SDK math forwarding. Prepared renderer/pool inputs are explicit and do not
claim executed pool bootstrap or a reconstructed game. Both lock modes pass all
ordinary/special numeric types, issue-threshold and ring-wrap/busy protocols,
linear exhaustion/last-free selection, unrelated-byte/timer-scale retention,
NaN X/Y preservation and nonpositive-Y signed-zero handling. This passes the
bounded factory source-dependency gate; distribution and ending still require
their actual source/producer work before full actor execution.
