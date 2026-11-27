# Animation VM execution — R02 B in progress

The interpreter at `00455630..004588EF` remains a pending complete-source owner.
R01 A/B/C and R02 A supply its direct lower services. This document records
bounded implementation checkpoints; it does not grant partial opcode coverage
source-dependency or exact acceptance. Existing ledgers remain authoritative.

## Instruction layout checkpoint

`AnimationVmInstruction.hpp` supplies the supported eight-byte header and
four-byte integer/float operand union. Native instruction length advances in
bytes, not operand counts. Opcode and time are signed 16-bit fields; byte size
and reference mask are unsigned 16-bit fields. Layout assertions were compiled
with the pinned VC9 i386 compiler.

| Offset | Field | Native interpretation |
| --- | --- | --- |
| +0 | opcode | Signed word; dispatch adds one before unsigned <=111 guard |
| +2 | byteSize | Unsigned word used to advance the instruction pointer |
| +4 | time | Signed word compared to current VM time +6C |
| +6 | references | Unsigned word; individual operands may honor selected bits |
| +8 | operands | Variable number of four-byte words, interpreted per opcode |

R00 described +6 as a byte because most arms test only its low byte. Opcode 100
also tests word masks 100h and 200h at `004567B0` and `004567CD`, selecting
operands 8 and 9 at instruction +28/+2C. Treating +7 as reserved would silently
lose these references. The dependency register is corrected to a word. Do not
infer that every operand of every opcode resolves references merely because a
corresponding mask bit exists; each native arm determines where it applies.

The helper methods expose the original operand storage and advance by the
actual unsigned byte size. They add no decoder validation, opcode behavior or
interpreter stub. No native owner mapping, recipe or exact ledger entry is
created by this header checkpoint, and no existing producer includes it yet.
Consequently there is no affected accepted function to replay at this step.

## Remaining work in this package

The next layout checkpoint adds `AnimationVmExecutionState.hpp`, a checked
4B4-byte execution projection, including the distinct +488 update, +48C draw,
+4A8 execution and +4AC sprite-selection hooks. It preserves the existing
argument, tween and scene projections rather than defining another allocation
or claiming an original nominal class. The +524 additive vector aliases
`g_MainRuntime`; the vector at `004CE8D0` is separate storage.

Operands also expose four bytes and two unsigned halfwords without changing
their four-byte size. Opcode 65 reads the packed halfwords at instruction
+8/+A, rather than two four-byte arguments. These headers compile with VC9;
no accepted producer includes the new execution projection yet. The complete
110-arm body has passed its initial VC9 compilation in private scratch, but
still needs its maintained producer, complete comparison and source examples.

Implement all native dispatch arms and exits as a complete natural C++ owner.
Use the actual related/inherited factory and script-binding cycle; preserve
captured instruction pointers, late operand/global loads and callback results.
Keep the native +4AC sprite selection and +4A8 early terminal path distinct from
event/update/draw slots. Preserve explicit time-scale restoration on the native
paths, including the documented early-hook exception, rather than introducing
an unconditional cleanup guard.

Compile the first complete body early. Its full comparison must cover 12,992
bytes, the 112-entry private table, all local destinations and every external
binding. Preserve existing independent exact producers and add the actual VM
context separately for R02 A's float reader and R01 B/C helper frontiers. Then
exercise the owned interpreter with the relevant consumer protocols in R02 C.
No anchor executable is a runnable game and no fixture can close a missing
opcode or required source service.
