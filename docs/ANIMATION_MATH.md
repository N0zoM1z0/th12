# Animation tweens and random wrappers

This group borrows TH11's natural animation tween algorithms and extracts four
small random wrappers from its interpreter support. It uses the already
reconstructed stage easing, timer view and random generator. Target identities,
complete boundaries and type/caller roles are reviewed independently. Original
authorship, original names and production TU partition remain indeterminate.

| TH12 entry | Complete extent | Source owner | Comparison |
| --- | ---: | --- | --- |
| `0x0040D660` | 50 | `AnimationRandomRange` | Exact |
| `0x00410920` | 56 | `AnimationRandomSignedRange` | Exact |
| `0x004589E0` | 768 | `StepAnimationIntVectorTween` | Open |
| `0x00458CF0` | 332 | `StepAnimationIntScalarTween` | Open |
| `0x00458E40` | 673 | `StepAnimationFloatPairTween` | Open |
| `0x00459100` | 331 | `StepAnimationFloatScalarTween` | Exact |
| `0x004592B0` | 52 | `ResetAnimationScalarTweenTime` | Exact |
| `0x00459300` | 39 | `AnimationIntVectorTweenFactor` | Exact |
| `0x00459330` | 39 | `AnimationIntScalarTweenFactor` | Exact |
| `0x00459360` | 39 | `AnimationFloatPairTweenFactor` | Exact |
| `0x00459390` | 39 | `AnimationFloatScalarTweenFactor` | Exact |
| `0x004645B0` | 36 | `AnimationRandomUnit` | Exact |
| `0x004645E0` | 42 | `AnimationRandomSignedUnit` | Exact |

The complete native bodies, references, calls and neighboring owners have no
external interior entry. The integer-vector query's instruction limit was
followed by a complete 768-byte read-only span review. The new mappings do not
assert reconstruction of the ANM instruction executor or the full VM owner.

## Tween roles and layout

The four types hold initial, target and two control values, followed by the
common 14h timer and duration/mode integers. Integer vectors have three integer
components and total size 4Ch; integer and float scalars are 2Ch; float pairs
have two floats and total size 3Ch. The scalar time view exposes only the shared
16-byte value prefix and timer, without choosing the scalar value type.

All four factor owners divide fractional time by duration and pass mode - 1 to
`EvaluateStageEasing` at `00464F80` only when its unsigned value is at most 15.
Several other functions share their byte shapes. The concrete caller chain
resolves the physical animation owners:

| Step caller | Factor call | Factor entry |
| --- | --- | --- |
| Integer vector `004589E0` | `00458C64` | `00459300` |
| Integer scalar `00458CF0` | `00458E1D` | `00459330` |
| Float pair `00458E40` | `00459082` | `00459360` |
| Float scalar `00459100` | `00459232` | `00459390` |

Integer loads/conversions, field strides and the aggregate result copies in
those callers independently establish the value roles. The stage factor at
`00406020` and secondary pair factor at `0041C3B0` remain distinct owners.
Identical factor code alone does not justify assigning their types.

[R04 C actor pair review](ACTOR_PAIR_TWEEN.md) independently establishes the
0041C020/673 and 0041C3B0/39 physical actor copies and reuses this natural pair
algorithm under distinct source symbols. Actor factor is cold exact at 39 bytes; its step
retains a complete 673/673 frontier. The historical ANM producers below remain
unchanged, and neither physical factor may replace the other's fixed binding.

The accepted scalar step advances time while duration is positive, clamps at
completion, and retains modes 7, 17 and 8 for accumulation, accelerated
accumulation and four-coefficient Hermite interpolation. Other modes interpolate
through the factor helper. Reset initializes the shared timer if needed, binds
the animation time scale at `004B2ED0`, and sets current/fraction to zero and
previous to -1. Native wrapping integer arithmetic and x87 operation order are
retained in the source.

## Random conversion and context

The four wrappers call the existing `RandomNext32` at `00464440`. Unit conversion
first rounds the unsigned integer to float, then scales by double 2^-32.
Signed conversion uses double 2^-31 and subtracts 1. The range versions multiply
the rounded unit by the supplied maximum. Keep the explicit intermediate float
rounding; do not infer exclusive upper endpoints from the names.

The target's 2^32 unsigned-conversion constant is at `004A3E10`, 2^-31 at
`004A3EA8`, 2^-32 at `004A3EB0`, and 1.0 at `004A3CE0`. Their stored bit patterns
were checked directly. The Hermite 3.0 at `004A3FD8` is also independently bound.

An ordinary dynamic switch probe, these four wrappers and `Random.cpp` suffice
to recover all four complete native owners. No interpreter reader, normal-COFF
bridge, VM layout or wide secondary-gameplay producer graph is required. Source
parameters remain conventional; the native random receiver convention emerges
through the linked call graph.

## Open step owners

The natural integer-vector candidate owns 768 bytes but differs at 21 bytes,
all in the final ordinary-interpolation path. The integer-scalar candidate owns
324 bytes versus 332 in TH12; its Hermite evaluation/spill sequence differs.
The float-pair candidate owns 677 bytes versus 673; mode-17 operand scheduling,
Hermite operand order and result-store scheduling differ. The complete source,
reviewed physical boundaries and exhaustive native manifests are retained for
these three frontiers. Equal size, apparent arithmetic equivalence and source
presence grant no exact credit. Recover the production caller/optimization
context and preserve floating-point behavior before promoting them.

These sources were compiled cold in `build/match-linked/AnimationTween` and
`AnimationRandomNatural`. Canonical passes bind complete primary-TU PDB
contributions, PE/MAP/PDB identities, source/header/tool/producer receipts and
every decoded linked field. Native reviews, caller disambiguation, floating
constant checks, diagnostic diffs and canonical reports are retained under
`.analysis/animation-math/`. The producer images remain non-runnable; this group
does not establish runtime ANM behavior or native product closure.
