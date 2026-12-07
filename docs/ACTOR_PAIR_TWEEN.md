# Actor pair tween and its physical factor

R04 C reuses the maintained natural animation pair algorithm for two distinct
physical actor owners. Native actor step 0041C020/673 has the same nonfield bytes
as ANM step 00458E40/673 after accounting for the four decoded address operands.
The actor step binds its own factor 0041C3B0/39; ANM binds 00459360/39. Both factors
reach actual EvaluateStageEasing at 00464F80. Target-copy evidence supports source
reuse but grants no exact credit or original authorship/class/TU identification.

Both actor extents have independent complete native CFG/return/neighbor review:
all 221 step instructions and 16 factor instructions are reachable, with six/one
return sites and no external interior reference. Four actual state-update call
sites supply pair records at state +324/+39C/+360/+3D8 and an eight-byte aggregate
result area. These are the first four of the six existing construction pair
records. Their physical layout agrees with AnimationFloatPairTween's3Ch view.
No extra actor allocation or fake return-area ABI parameter is introduced.

## Actual pair/timer/easing protocol

The pair step advances the existing Stage timer only while duration is positive.
Completion sets current/fraction to duration, previous to duration-minus-one
and duration to zero. Mode 7 returns initial at completion; other modes return
target. An initialized timer retains its scale pointer. If its flag was clear,
completion initializes the existing timer through the same global scale/member
contract; Advance itself still requires the supplied scale pointer.

Without completion, mode 7 adds target into initial. Mode 17 adds control2 into
initial and then target into control2. Mode 8 evaluates the four Hermite float
coefficients and rounded vector products/sums. Other modes interpolate target
minus initial through the factor. The factor divides fractional time by duration,
rounds progress to float and invokes easing only for unsigned(mode-minus-one)
at most 15. Outside that range it returns progress. No zero-duration safety guard,
mode normalization or new exceptional-value behavior is added.

The natural pair implementation is kept in a separate actor TU with distinct
source symbols. Historical ANM source, recipes and accepted producers are left
intact. This preserves fixed physical callee identities without routing actor
calls to the ANM factor or replaying its whole historical source cohort.

## Source execution and complete cold comparison

```bash
scripts/repo-python scripts/test-actor-pair-tween.py
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-pair-tween-factor --unit step-secondary-actor-pair-tween
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-pair-tween-factor
scripts/repo-python scripts/compare-linked-function.py --unit step-secondary-actor-pair-tween
```

The real-CRT driver links four actual owned TUs: actor pair, Stage timer, easing
and actor state construction. No owned provider is replaced. It checks ordinary
and eased interpolation, fractional clock scales, initialized/uninitialized
completion, accumulation and accelerated accumulation, Hermite values, unsigned
factor range and actual construction pair storage with adjacent fields retained.
These bounded source examples pass; original-game runtime/FP exception-path
equivalence, production actor execution and portability remain open.

The first complete cold factor is exact at 39 bytes with its one easing call field fully
replayed. The complete step is 673/673 with all four fields replayed but 52 differing
bytes in mode17 and Hermite operand/store scheduling. Equal size grants no credit.
Full primary PE/MAP/PDB ownership and current source/tool/producer receipts bind
both results. A bounded natural-vector diagnostic is 677 bytes/four fields and
fails the complete-size guard. A narrower native-order operand diagnostic also
produces 677 bytes/four fields. Both have complete primary ownership and full
candidate decoding, receive no credit and are not adopted. The maintained source
remains unchanged. Production caller/TU evidence is the next codegen question;
do not repeat syntax variants without new evidence.

The complete 39-byte factor enters the canonical exact ledger after reviewed
boundary/origin and the cold zero-difference replay. The 673-byte step remains
nonexact. Complete source/interface/field contracts, classified native comparisons
and passing actual-provider examples close this pair package's bounded dependency
gate. Four direct state-update services still require source before full actor
state/factory execution; the ending service's lower group is next.

## December 7: mode-17 in-place pair accumulation

The actor step's mode 17 now expresses the native state transition directly:
first accumulate `control2` into `initial`, then accumulate `target` into each
`control2` component. This replaces two scalar helper results, a temporary
pair aggregate and a whole-pair assignment with ordinary C++ compound updates.
The selected VC9 i386 build owns a 661-byte PDB contribution versus 673 native
(12 bytes shorter). The focused real-CRT pair-tween examples pass after the
change. The strict linked comparator still rejects the contribution because
its complete owner extent is short; disassembly also retains x87 operand/load
ordering and return-pair scheduling differences in mode 17, Hermite mode 8 and
the linear path. A snapshot-temporary variant returned to 673 bytes without
closing those differences and was discarded. No assembly or padding was used.
