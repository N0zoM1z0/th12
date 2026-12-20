# Actor ending, drop distribution and pooled item creation

R04 C's remaining ending service reaches a drop distributor and pooled item
factory. The math leaves, complete item factory and distribution now have
maintained source and passing actual-provider examples. Ending now also has its
complete body and bounded direct-path examples; its concrete callback/controller
cycle remains open. This register does not claim completed actor execution.

| Entry | Native bytes | Current operation/status |
| --- | ---: | --- |
| 0041C9D0 | 30 | SecondaryDropEllipse::Set; exact inline-asm FSINCOS primitive |
| 00427D00 | 30 | SecondaryItemVelocity::Set; exact inline-asm FSINCOS primitive |
| 004273F0 | 1798 | CreateSecondaryItem; complete source, cold 1761-byte frontier |
| 00412140 | 451 | DistributeSecondaryDrops; complete source, cold 463-byte frontier |
| 00414AF0 | 362 | EndSecondaryActor; complete source, cold 344-byte frontier; callback/controller execution open |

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

Both owners are exact as the inline `__asm` FSINCOS primitive (the ellipse
multiplies width and height separately and returns RET12). The earlier C
`cos`/`sin` forms emitted separate FCOS/FSIN and an EAX receiver. See [the knowledge base](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves).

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
exact credit. The velocity leaf itself is now exact as the inline-asm FSINCOS primitive. Native register allocation, timer/store scheduling,
embedded-bind setup and the nullable translated-position path remain codegen
work. Original TU/flags/nominal types and origin attribution remain open.

The real-CRT graph uses 48 maintained provider TUs, the actual ANM interpreter,
reset/binding/allocation/publication, sound enqueue, timer and math owners, plus
Wine SDK math forwarding. Prepared renderer/pool inputs are explicit and do not
claim executed pool bootstrap or a reconstructed game. Both lock modes pass all
ordinary/special numeric types, issue-threshold and ring-wrap/busy protocols,
linear exhaustion/last-free selection, unrelated-byte/timer-scale retention,
NaN X/Y preservation and nonpositive-Y signed-zero handling. This passes the
bounded factory source-dependency gate; the following distribution checkpoint
extends it, while ending/full actor execution remain open.

## Distribution source and actual-provider execution

`DistributeSecondaryDrops` now implements the complete 451-byte native owner.
The checked descriptor view overlays the existing 58h effect storage without
changing construction's maintained opaque member or its accepted producer.
Primary type and width/height survive; only the nineteen count words are cleared.
The loop still visits types 1..18, rereads count/dimensions/position around actual
creation and consumes its initial RNG value even when no positive count exists.
Full ordinary capacity still consumes both RNG updates per requested drop.

The native ellipse-output pointer and final item-position pointer select the
same twelve-byte temporary. The source models those common XY prefixes with
an explicit union view, writes Z afterward and passes the actual vector to
the factory. The initial separate offset/vector formulation was semantically
valid but did not retain this observed storage ownership; it is not retained.
The ellipse helper still owns only its reviewed eight-byte prefix.

```bash
scripts/repo-python scripts/test-secondary-drop-distribution.py
scripts/repo-python scripts/build-match-unit.py --unit distribute-secondary-drops
scripts/repo-python scripts/compare-linked-function.py --unit distribute-secondary-drops
```

The retained cold primary PE/MAP/PDB owner is 463/native 451, with exhaustive
decoding and all 26 candidate fields examined against26 native fields. Twenty-one
resolve through the declared canonical symbols. Three unsigned-to-double
corrections use a double 2^32 constant instead of the native float constant;
two pi references point to the correct eight-byte value without a public MAP
symbol. Neither issue is bypassed or normalized for credit. The strict complete-
size rejection and these open bindings keep the unit nonexact. Frame alignment,
private receiver/argument contracts, temporary storage and
count/descriptor registers remain different.

The first bounded context emitted 431/23 because every RandomNext32 call was
specialized to the text-global receiver. An independent actual generator input
restores its receiver contract and all three text-global fields, producing
463/26. The observed common-prefix temporary correction retains 463/26 while
reducing the local allocation from 28h to 20h; it is retained for faithful ownership,
not size credit. Recover the actual ending/creator context before more source/
profile convergence experiments. The historical math/factory producers are unchanged.

The 49-provider real-CRT graph executes actual RNG/ellipse/normalization/factory,
ANM interpreter/allocation/binding/publication, timer and sound source in both
lock modes. Prepared pool/renderer/script inputs remain explicit. It covers
all eighteen emitted types, nineteen cleared words, ignored negative/last
counts, empty and exhausted capacity, deterministic nonuniform geometry,
signed-zero Z, RNG calls/final seed, seven ANM publications and both sound queues.
No owned provider is replaced. These examples pass the bounded distribution
source-dependency gate, not original-game runtime or product equivalence.

Initial geometry expectations incorrectly used rotated RNG state words as
Next32's result. Native/maintained Next32 joins the unrotated high/low
intermediates and only rotates the stored state; Next16 returns that rotated
state. With input seed 5678, the first Next32 result is 5AF59892 and stored state
624A. Correcting the reference numbers preserves the geometry assertions and
unchanged RNG/distribution math. The examples then pass; the later native-
temporary source correction also passes with only the affected provider rebuilt.

## Ending callback introduces a real R06 cycle

The actor's +103C callback is not merely an unspecified optional hook.
Native44A92F stores immediate44A890 there after creator 412990 returns. The
eight-byte callback at 44A890 calls 44AF00, returns integer zero and ends before
eight INT3 bytes and the 44A8A0 owner. Controller44AF00 reloads global4B4534 and
its actor pointer+34, then calls creator 412990 again. Therefore the concrete
cycle is ending 414AF0 -> callback 44A890 -> controller 44AF00 -> creator 412990 ->
state 413840 -> ending. The callback entry was absent from the candidate inventory
when this focused producer review found it. It now has its own reviewed boundary
and indeterminate origin records. Its three instructions cover all eight bytes;
the previous owner ends at 44A889 followed by six INT3 bytes, and the next begins
at 44A8A0 after eight INT3 bytes. Full-PE absolute-pointer scanning finds only the
44A92F entry store and no interior pointer; canonical candidate fixed-control
decoding finds no entry/interior transfer. The indirect caller remains the actual
ending service. This closes the discovered inventory gap without source or exact
credit.

Keep this actual R04/R06 group explicit. A null callback or substitute test hook
cannot establish complete production ending/state/creator execution. Implement
ending's complete protocol, then close the concrete callback/controller and
remaining cross-system services as a mutually dependent package with the actual
creator/state owners. The distributor/factory gates alone do not close it.

## Ending body and explicit remaining execution gate

`EndSecondaryActor` now supplies the complete 362-byte native protocol, whose
90 instructions and indirect callback/return contract are reviewed. A checked
three-int projection names the existing state+1678 sound/script/file-index cells;
the existing construction header, storage and accepted producer are unchanged.
World position is actor+1074 and the existing drop prefix is actor+2660.

The optional positioned sound precedes the optional layer 4 ANM. The ANM file is
selected from the actual master slots beginning at+40; capture script/file and
world-position pointer, enter critical-section 9 when required, allocate/bind/
publish through actual owners, and reload the runtime flag before leaving.
The actual primary drop precedes distribution. Distribution always runs, even
for zero counts, and primary type is cleared only afterward. A nonnull actor
callback is invoked with the actor in its actual receiver contract; its result
is ignored before the native integer-one result. It is not replaced or removed.

```bash
scripts/repo-python scripts/test-secondary-actor-ending.py
scripts/repo-python scripts/build-match-unit.py --unit end-secondary-actor
scripts/repo-python scripts/compare-linked-function.py --unit end-secondary-actor
```

The retained /GL primary owner is 344/native 362 with complete MAP/PDB ownership
and exhaustive decoding of 20 fields. All 20 uniquely resolve to the native
destination multiplicities, including both imports and every actual lower
binding. Strict complete-size rejection grants no exact credit. The actor uses
an EBP/stack receiver rather than native ESI, register saves are scheduled
differently, the zero-position branch stores directly instead of copying a
three-word temporary, and private lower argument contracts differ. The probe
keeps independent actual distribution/RNG/factory inputs to prevent specialization
to one actor or default motion.

One bounded ordinary-COFF boundary diagnostic for the actual item-factory and
script-binding support TUs emitted 348/all 20 fields. It restores those two native
entry conventions, but also forces sound and VM-publication calls to ordinary
stack contracts, unlike their native private calls. It is not adopted: a smaller
size gap does not establish the original TU partition or all required callee
contracts. The final selected all-/GL context is cold rebuilt.

In the current cold actor-state graph, the ending provider is **346/362**
and still receives the actor on the stack. Dropping the probe's extra
direct call leaves both state call sites and the ending layout unchanged;
a member declaration likewise does not recover ESI. A typed zero vector
and an earlier capture of the actor position restore the zero-offset
copy shape and give a 364-byte warm contribution. Adding the real drop
and item creation providers brings that control to 363 bytes with all
20 roles, but does not recover the complete private ABI or field layout.
The actor-state owner retains its 139 roles. These are controls in a
real caller graph, not selected changes to the ending source.

The 50-provider real-CRT driver passes both lock modes for empty direct paths,
distinct indexed ANM files, translated publication, positioned sound, primary
and distributed ordinary/ring/special items, clearing and RNG consumption. Pool,
renderer, actor and master data are prepared inputs; actor/pool bootstrap is not
claimed. Crucially, these examples do not execute the known nonnull 44A890/44AF00
callback/controller cycle. No callback fixture supplies it, and **the complete
ending source-dependency gate remains open**. Source presence and passing direct
examples do not close full state/creator, native product or original runtime.

Next follow [the concrete cross-system register](ACTOR_CROSS_SYSTEM.md): recover
304 using existing lower owners, transition 561 before contact 244, then the real
timer/translation and dispatch prerequisites of damage 1438. Close these with
the callback/controller and genuine state/creator instead of disabling a path.
