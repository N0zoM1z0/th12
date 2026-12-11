# Session owner4528 filename list cleanup

The complete reviewed owner43E380/83 is recovered in SessionFileNameList.cpp.
Its observed receiver is ESI and the physical fields are a char** list at34h
and signed count at38h. Actual caller43E8D0 frees the previous list at43EAE4
before Win32 directory enumeration: it counts matches, allocates count*4
and each NUL-terminated filename separately. The actual destructor43E520
calls the same cleanup at43E54E. Both callers remain separate source owners
to be reconstructed. Original nominal declaration and authorship are unknown.

If the list is null, do nothing. Otherwise walk the signed count, capture
each filename pointer, free non-null strings and clear the reloaded list
slot. Then reload the array pointer, conditionally free and clear it, and
clear it again. The count is unchanged even after freeing the array. This
retains native conditional and duplicate stores without synthetic padding.

The first cold candidate was87 bytes because it tested a memory operand and
loaded the filename separately. Capturing the current pointer before the
null check gives the native EAX test and CRT argument. A fresh selected
cold build yields the complete83-byte primary PE/MAP/PDB owner, both
external free fields, and zero differences. No original runtime parity or
whole-product closure is asserted.


## Independent script preview controller and loading worker

The two complete reviewed owners43E8D0/934 and43E720/277 are recovered
in SessionScriptPreview.cpp, with a new independently bounded 8-byte
worker callback43E710. The worker is published at43EACE, calls the actual
loading owner and returns0. Its adjacent padding and whole-file raw
interior references were reviewed; none were found.

The 2E4h physical owner at4B4528 is distinct from the larger gameplay
ScriptViewer. The three D8h menu selections begin at3Ch/114h/1ECh,
worker at10h, state at30h, filename array/count at34h/38h, position at
2C4h, limit/flags at2D0h/2D4h, resource program/manager/data at
2D8h/2DCh/2E0h.

State0 clears the prior file list through the actual exact43E380 owner,
counts Win32 directory entries, allocates and copies their names, initializes
menu counts and wrapping, and sets state1. State1 processes actual input
pressed/repeat masks and independent selection operations, starts the
real resource worker from the file menu, constructs the actual secondary
manager from the entry menu on release, or requests next runtime mode3.
State4 advances the actual scheduler by1 and destroys a completed manager
before returning to state1. Unrecognized states leave the owner unchanged.
The loading worker captures the singleton, formats the selected filename,
releases the old manager and data, calls the real resource loader in archive
mode, allocates the established 1098h program owner, invokes installation,
and resets the subroutine selection and state. The native overwrite of the
program pointer is retained without an invented prior-program delete.

Selected cold comparison: the worker8/8 is exact with its one loader
call field. The load owner277/277 has10/10 role-bound fields and12
normalized positional differences, including the vtable-store offset;
strict field-offset comparison rejects it. The controller918/native934
has35/41 fields, all candidate fields role-bound, with762 shifted
positional differences. Five native pressed loads are optimized away
and the fixed runtime receiver is specialized in the selected graph.
The complete actual direct service bodies are included; unresolved
transitive diagnostic imports and data anchors are not executable game
providers. No runtime equivalence, whole-product closure, or exact credit
for the larger owners is asserted.


## Path storage and independent runtime input

The loading owner's native 108h frame contains a MAX_PATH (260-byte)
filename buffer plus the cookie, rather than the previous 256-byte buffer.
The corrected selected candidate remains277 bytes, all10 fields bind and
normalized positional differences decrease12 to8 (remaining constructor
vtable/store and push scheduling). The probe also preserves the actual
SetNextRuntimeMode service with independent runtime and mode inputs rather
than letting LTCG eliminate the fixed receiver from the caller. The selected
controller grows918 to934/native934, restores the actual runtime address
field (36/41) and decreases shifted positional differences762 to470.
The 8-byte worker remains zero-difference in the same selected context.
A trial volatile input projection restored all41 fields but increased
size to966 and differences to798; it was discarded rather than imposing
unproved volatile semantics. These are selected incremental diagnostics
with unchanged support objects, not new exact receipts.
