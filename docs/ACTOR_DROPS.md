# Actor ending, drop distribution and pooled item creation

R04 C's remaining ending service reaches a drop distributor and pooled item
factory. Their lower geometry/motion helpers now have maintained natural C++
source. Distribution, factory and ending bodies remain unmapped at this
checkpoint. Their source/producer work follows in that dependency order after
the helpers; this register does not claim completed actor execution.

| Entry | Native bytes | Current operation/status |
| --- | ---: | --- |
| 0041C9D0 | 30 | SecondaryDropEllipse::Set, maintained source; cold 26-byte frontier |
| 00427D00 | 30 | SecondaryItemVelocity::Set, maintained source; cold 32-byte frontier |
| 004273F0 | 1798 | Pooled item factory; source next |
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
behavior still to preserve in source. The special type groups differ in Y,
angle, speed, timer and VM publication. Types 4..7 additionally create a real
layer 23/script 100 ANM and queue sound 50. Other script selections use type+A5/B9.
Do not drop one path or leave optional pointers null to claim factory closure.

The velocity helper is the only previously missing direct factory callee.
Actual VM reset, timers, sound enqueue, script binding, allocation/publication,
VM-ID creation and Win32 locking already have maintained providers. Preserve
captured pool/file inputs and later global reloads across real ANM execution.
Finalize every field/callback/return contract before source acceptance; static
decompiler hypotheses alone do not prove original runtime behavior.
