# Animation VM execution — R02 B in progress

`AnimationVmExecution.cpp` supplies the complete first source candidate for
`00455630..004588EF`. It covers all 110 explicit opcode arms, default advancement,
event dispatch, frame updates and exits. R01 A/B/C and R02 A supply its lower
services. The real-CRT source examples pass. The source dependency gate remains
open pending actual helper caller-context checks; no exact acceptance is granted.

## Instruction and execution layout

`AnimationVmInstruction.hpp` supplies an eight-byte header and four-byte operand
union. Instruction length advances in bytes, not operand counts.

| Offset | Field | Native interpretation |
| --- | --- | --- |
| +0 | opcode | Signed word; dispatch adds one before unsigned <=111 guard |
| +2 | byteSize | Unsigned word used to advance the instruction pointer |
| +4 | time | Signed word compared to current VM time +6C |
| +6 | references | Unsigned word; each opcode decides which operands honor it |
| +8 | operands | Variable four-byte words, with integer, float, byte and halfword views |

Opcode 100 tests word masks 100h/200h at `004567B0`/`004567CD`, selecting
operands 8/9. This corrects R00's earlier byte projection. Opcode 65 instead
reads packed unsigned halfwords at +8/+A, attested at `004564DA`/`004564F3`.
Neither field permits generic reference resolution for every argument.

`AnimationVmExecutionState.hpp` supplies a VC9-checked 4B4-byte physical projection.
It preserves the argument, tween and scene layouts without claiming an original
nominal class. The +488 update, +48C draw, +4A8 execution and +4AC sprite-selection
slots remain distinct. The +524 additive vector aliases `g_MainRuntime`; the
vector rooted at `004CE8D0` is separate storage. Layout assertions also cover
saved timer/instruction state, both flag words and generated storage.

## Complete owner behavior

The captured instruction determines ordinary advancement even after callbacks.
Opcodes 0/64 and unsupported values advance through the default path. Jumps
reload the script base after the timer call. Event search retains the last -1
marker fallback, saves the full timer and instruction, and clears the pending
event. Wait subtracts one script frame but still performs motion, UV, tween,
geometry and hook work before the normal tick.

The sprite hook returns the selector used by binding. File and ASCII fallback
loads occur after that hook. Random sprite selection always uses the secondary
RNG and has no zero-span guard; integer random opcode 40 does have that guard.
Raw control fields, byte truncations, operand evaluation order, wrapped integer
arithmetic and writable destination fallbacks are retained per opcode.

Float comparisons use ordered C++ predicates. In particular, opcode 37's native
`FCOMPP`, `TEST AH,5` and shared parity branch at `00455A8A..00455B03` implement
ordered greater-than; a decompiler's apparent negated less-or-equal expression
would incorrectly accept NaN. Opcode 39 likewise uses ordered greater-or-equal.

Frame processing preserves motion before tweens, one-step UV wrapping, complete
color channels, parent-relative ribbon positions and generated strip closure.
The final timer update is inline, matching the absence of a native timer-advance
call there. Ordinary exits restore the captured global time scale. A nonzero
+4A8 hook result returns before both the tick and restoration; no unconditional
cleanup guard is introduced.

## First complete native comparison

The `execute-animation-vm` recipe cold-compiles the actual interpreter with 28
real provider sources, including the related/inherited factory, pool,
publication and script-binding recursion. It preserves independent exact
producer inputs. The diagnostic anchor PE is never executed.

The native manifest accounts for 435 fields across all 12,992 bytes, including
271 direct call sites to 40 targets and all 112 private table entries. The
non-address `AND ECX,600000h` operand is deliberately excluded. Fixed local
addresses remain fixed; they are not normalized into new candidate offsets.

The initial complete PDB contribution is **13,744 bytes**, versus **12,992**
native bytes. Full candidate decoding covers **421 fields**, including 113
local fields. The strict Oracle rejects its unequal complete extent. No prefix
comparison, size-only credit or exact ledger entry is used.

Candidate lowering merges some native suffixes: float reads have 84 rather than
92 call sites, and sprite binding and child lookup share tails. Conversely,
acos/atan have two sites each rather than one. One pooled double constant
(6.2831854820251465) lacks a unique MAP public; the other external candidate
fields resolve to manifest symbols with their actual addends. These are
codegen/ownership frontiers, not permission to relax acceptance.

## Source examples and next checks

`scripts/test-animation-vm-execution.py` passes with synthetic scripts/globals,
the actual interpreter and real lower/factory/pool/publication/binding owners.
Its only function fixtures are six unexercised D3DX SDK math entrypoints that
terminate the test if called. All owned drawing providers needed for linking
come from maintained source; no diagnostic anchor code is executed.

The driver checks entry/disabled ordering, fractional and forced clocks, the
early-hook scale exception, wrapped arithmetic, writable operand fallback,
zero-bound RNG consumption, packed opcode 65, high reference bits in opcode 100,
all six float comparison predicates with NaN, event fallback and timer restore,
wait-frame work, sprite-hook cursor/file mutation, negative sprite fallback,
secondary random sprite selection, real child binding/publication recursion,
ribbon/arc vertices and closure, and UV updates before velocity tweens.

The initial child test incorrectly expected flags2 bit 0 to survive binding.
Native `0046176F` sets it before `00461797` calls BindScript; BindScript calls
the complete VM reset at `00454D3F`. The existing exact reset clears that bit.
The test now checks zero after successful child binding, preserving the native
ordering rather than moving the write after reset.

Replay selected helper frontiers as primary owners in this real caller context,
retaining their independent contexts. R02 C replaces the interpreter fixture
in the relevant existing binding/update/event/host drivers. Source examples do
not establish original-game runtime equivalence or whole-product closure.
