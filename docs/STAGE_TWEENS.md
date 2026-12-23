# Stage vectors, fog and easing

The TH11 stage-tween source transfers to TH12 through a small natural VC9
producer graph. Complete target owners are reviewed independently of source
presence and code generation. Original authorship and production TU ownership
remain indeterminate. The accepted owners are recorded in `config/matches.csv`.

| TH12 entry | Extent | Source owner | Comparison |
| --- | ---: | --- | --- |
| `0x00405900` | 883 | `StepStageVectorTween` | Exact |
| `0x00405C90` | 737 | `StepStageFogTween` | Open |
| `0x00406020` | 39 | `StageVectorTweenFactor` | Exact |
| `0x00406050` | 45 | `StageFogTweenFactor` | Exact |
| `0x00406090` | 61 | `StageFogView::operator-` | Exact |
| `0x004060D0` | 64 | `StageFogView::operator*` | Exact |
| `0x00406110` | 61 | `StageFogView::operator+` | Exact |
| `0x00406250` | 171 | `StageFogView::Pack` | Exact |
| `0x004067E0` | 59 | `SetStageTimer` | Exact |
| `0x00464A80` | 83 | `AdvanceStageTimer` | Open |
| `0x00464F80` | 764 | `EvaluateStageEasing` | Exact |

## Native layout and behavior

A vector is three floats. The 4Ch vector tween contains four vectors, a 14h
stage timer at +30, duration at +44 and mode at +48. The 1Ch fog value contains
start/end floats, four channel floats and a packed DWORD. The 8Ch fog tween
contains four such values, a timer at +70, duration at +84 and mode at +88.
Packing converts each channel to an integer and stores its low byte, without
introducing a clamp.

The timer stores previous/current integer frames, a fractional float, a float
scale pointer and flags. Initialization chooses `g_AnimationTimeScale` at
`0x004B2ED0`, marks flag bit 0, and sets the previous sentinel to -999999.
Setting a frame preserves the native wrapping previous-frame arithmetic.
`SetStageTimer` is an out-of-line entry. `StageTimerFrame.hpp` supplies the
same assignment for the reviewed inline tween completions, scene transition
starters and damage/effect initializers. Keeping those source paths distinct
preserves the out-of-line animation event call.
Advancement tests the scale against double(float(0.99)) and float(1.01),
increments at near-unit scale, and otherwise accumulates and converts the
fraction. Its source is retained without an exact claim.

A positive tween duration advances the timer and completes when current reaches
duration. Mode 7 accumulates the target into the initial value; mode 17 also
accumulates target into the second control value. Mode 8 uses four Hermite
coefficients. Other modes interpolate the difference through the factor helper.
Native x87 operation order, including the vector Z addition, is retained.

The factor wrappers divide fractional time by duration and use the easing
function only when unsigned(mode - 1) is at most 15. Curve entries cover powers
2/3/4, their outgoing forms, doubled incoming/outgoing forms, linear, zero and
one. The vector factor also has a byte-similar lead at `00459300`; the call from
`00405900` identifies the stage owner at `00406020`.

## Easing boundary repair

The initial Ghidra inventory described only the seven-byte indirect entry at
`00464F80`. Target code uses EAX as a checked-by-caller index into sixteen
absolute pointers at `0046523C..0046527B`. The entry, all case bodies and this
inline table form the complete owner, ending before four CC bytes and the next
function at `00465280`. No other inventory owner occupies the recovered span.

Independent traversal from every table destination covers 698 executable bytes
and 21 RET4 sites. The remaining two bytes before the table are the native
`MOV EDI,EDI` alignment. All branches stay in the owner. The code-span review's
16 incoming interior references come from its own table; a byte-by-byte table
reference query finds only the entry's table-base reference. Thus the complete
owner has no external interior entry. The source's guarded 16-case switch
produces a complete 764-byte PDB contribution, including every table entry.
The maintained ledgers were corrected; the private Ghidra database was not
mutated to force the boundary.

The canonical recipe has 35 exhaustive fields: the table-base field, 18
floating constant references and sixteen local case pointers. Each local
pointer must retain its exact owner-relative destination. The floating pool
values 0.5, 1.0, 2.0 and the Hermite 3.0 were checked directly in TH12.

## Producer context and open differences

`StageTween.cpp` and `StageEasing.cpp` use ordinary C++ parameters and aggregate
returns. The linked probe supplies dynamic vector/fog inputs, caller-owned
outputs, timer operations and fog arithmetic. VC9 naturally selects the native
private calling conventions for the accepted owners: vector state EDI/output
EBX, factors EAX, and fog operator output ESI. No assembly, fake formal argument
or embedded target instruction payload is used. TH11's naked-assembly
`StageTimerExact.cpp` is deliberately excluded.

The small context leaves `StepStageFogTween` at 794 bytes, versus 737 in TH12.
The target inlines the first addition in mode 17 but calls the second addition;
the current candidate inlines both and allocates different aggregate temporaries.
The sole native caller at `004052BB` supplies a stack result buffer and then
copies seven DWORDs through the returned EAX pointer. Recover the actual caller
and inlining context before promoting this owner; matching the broad TH11
producer graph is not sufficient target evidence by itself.

`AdvanceStageTimer` has the correct complete 83-byte contribution, constants,
conversion call and ESI receiver, but still differs at twelve bytes. The
near-unit path uses LEA into EAX in the candidate, versus INC EDX and a later
MOV EAX,EDX in TH12. Equal size and equivalent apparent behavior grant no exact
credit. Its four decoded fields are recorded so the mismatch remains fully
replayable. Keep its natural source while recovering the caller/optimization
context; do not substitute the TH11 assembly owner.

Private evidence is under `.analysis/stage-tween/`: target reviews, table and
control-flow checks, cold build logs and canonical reports. Artifacts are in
`build/match-linked/StageTweenNatural` and `StageEasing`. Accepted comparisons
cover complete PE/MAP/PDB-bound primary-TU contributions, exhaustive linked
fields and source/tool/producer receipts. The producer probes remain diagnostic
and do not constitute a runnable game or prove runtime equivalence.

December 11 focused timer trials: current AdvanceStageTimer remains
83 bytes with eight non-address positional differences in the
near-unit path. Captured float/rounded result/scale forms do not
change that sequence. Local signed/unsigned increment variants
recover the native INC/store/MOV pattern but exchange the ECX
scale pointer and EDX prior-frame registers, producing ten or
thirteen differences; direct field increment also regresses to ten.
All rejected source variants remain private diagnostics; the
maintained shared timer source and canonical recipe are unchanged.

## The return type read in place by native callers

The callers at `0040C2E5`, `004139BF` and `00413A27` subtract from the returned
components directly through EAX. VC9 first copies a POD `CameraVector` return
to another temporary; a type with user-declared constructors is read in place.
The stepper therefore returns `StageVector3`, a `CameraVector` with a default,
a component and a `CameraVector` constructor (the `D3DXVECTOR3` construction
shape).

The accepted 883-byte stepper stays exact when its body keeps building
`CameraVector` values and each `return` converts with
`static_cast<const StageVector3 &>(value)`, which copies the aggregate instead of
running the component constructor. A body rewritten around `D3DXVECTOR3`-style
operators was also measured: with inline `+`, `-`, `*` and `+=`, a `previous`
copy and named results it reached 887 bytes with seven differing hunks. Those
forms are not retained.

At the two vector-tween call sites in the actor state updater the subtraction is
an inline function of the returned temporary and the position which returns
`StageVector3` through its component constructor. That gives the native
instruction sequence through the velocity store.
