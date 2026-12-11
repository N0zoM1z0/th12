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


## Full Spt Test lifetime and callbacks

The separate script preview is the already recovered Spt Test drawing
owner43EC80. Its existing exact DrawScriptTest body is reused, not
duplicated. Eight additional gap entries were bounded with full decoded
returns/tail jump, neighboring INT3 and exterior interior references
reviewed. The pre-existing reviewed destructor43E520 is also sourced.
The 2E4h object uses the existing worker and selection constructors, clears
the entire owner, sets flag2 and publishes4B4528. This includes the native
whole-object clearing of the just-constructed member storage; no nominal
original class identity is claimed. Registration makes real chain elements
with flags3, actual callback pointers and priorities5/46. The factory
allocates and constructs, registers, and directly destroys/frees on error.
The update callback tail-forwards to the actual frame owner; draw forwards
to the exact existing drawing service.

The destructor clears the filename list first, removes both chains under
critical section0, frees data, deletes the program then the secondary
manager, destroys/frees renderer document slots6 and5 in that order,
clears the singleton, and automatically destroys the worker last. The
original order and absence of extra null/reset checks are retained.
The independent program and owner release wrappers return the incidental
original allocation address or test null as the native body does.

| Owner | Native/cold bytes | Strict result |
| --- | --- | --- |
| ConstructSessionScriptPreview | 142/131 | Extent rejection |
| InitializeSessionScriptPreview | 173/173 | Exact, 6 fields |
| DestroySessionScriptPreview | 439/447 | Extent rejection |
| DestroyAndFreePreviewProgram | 47/47 | Exact, 3 fields |
| CreateSessionScriptPreview | 68/68 | Exact, 5 fields |
| DestroyAndFreeSessionScriptPreview | 18/18 | Exact, 2 fields |
| DeleteSessionScriptPreview | 18/18 | Exact, 2 fields |
| SessionScriptPreviewUpdateCallback | 5/5 | Exact, 1 field |
| SessionScriptPreviewDrawCallback | 10/10 | Exact, 1 field |

A single complete selected cold graph compiles all nine owners with the
actual lower worker, chain, program, document, scheduler, draw and text
services. The seven exact owners have zero complete replay differences.
Constructor still calls the worker constructor out of line; destructor
has a different document-slot address/store schedule. The load and frame
contributions in this separate lifetime context are275/277 and921/934;
the dedicated better diagnostic context remains the prior checkpoint.
No full product execution or original runtime equivalence is claimed.


## Exact preview constructor

The native worker member construction is inlined (rather than a separate
call), as in the previously established ScriptViewer worker profile. The
three Spt Test selection members initialize depth, current, excluded count,
wrapping and count999 in the native order. The independent constructor-
bearing menu projection has the same D8h physical size as MenuSelectionView.
Changing the actual worker support's inlining profile first gives142/142
with14 positional differences; restoring the menu member initialization
order gives zero. The complete selected large-graph cold attempt was
interrupted before its receipt. A separate reduced constructor context
retains genuine placement/factory callers and actual worker construction
and stop providers; it is used solely to accept the constructor, not
other owners with unresolved transitive dependencies. Its fresh selected
cold receipt passes all142 bytes and all three fields (worker vtable,
memset and singleton). The seven previously accepted lifecycle owners
retain their original recipes; no new cold claim for them after this
header change. No synthetic source padding or original runtime claim.


## Exact full preview destruction

The earlier 447-byte destructor emitted an extra eight-byte EH state store
before automatic worker destruction. The actual nonthrowing CRT free
contract is now visible before the inline member definitions. The worker
constructor uses the established /Ob2 /EHsc support profile; Stop, chain
removal and document destruction use /EHsc support profiles, as in the
existing ScriptViewer graph. An /EHsc-only primary trial left447 bytes;
the combined real dependency/profile correction produces439/native439
and all36 fields, zero normalized differences. A fresh selected reduced
destruction context retains the actual filename cleanup, chain register/
remove, program/manager lifetime, animation document destruction and
marking, worker construction/stop and both preview callbacks. The official
cold comparison accepts the complete439-byte contribution, including the
parent EH-handler field. The other lifetime units retain their existing
recipes; deeper transitive diagnostic anchors are not runnable code.
The parent handler field match is not a proof of all EH metadata or
original-game runtime parity.


## Focused Spt Test source execution

`scripts/test-session-script-preview.py` builds the actual preview owner,
filename cleanup, menu selection, worker, chain registration/removal,
drawing, ASCII queue, animation document destruction/marking, resource,
program and script scheduling providers with the pinned VC9 i386 CRT.
The test runs inside its dedicated ignored build/tests/session-script-preview
directory, with a nested working directory and generated data files; it
never touches a game/user script directory. The actual two-pass Win32
enumeration is exercised for zero and two matches with an ignored non-ECL
file. Tests cover registration and callback identity, menu count/wrap and
pressed/repeat navigation, mode3/mode2 selection, ASCII queue contents,
loading display, initialized manager scheduling and completion, real
document slots6/5 release, both VM release marks, worker wait/close,
singleton and list clearing, and all twelve critical-depth balances.

The interpreter is a controlled test-only observation boundary. Archive
reading asserts if entered; logging is a test-only no-op. The fixture uses
an already populated program and initialized manager for the corresponding
selection and scheduling examples. It deliberately does not invoke the
full resource load or manager factory paths: the native program constructor
clears the just-installed vptr before the later indirect call, and the
manager initialization/runtime contract remains open. The test neither
repairs these behaviors nor claims original-game parity or product closure.
The actual resource provider is linked, not a replacement production owner.

Additional load-owner trials: explicit local program pointer, /EHs and
omitting /Oi each retained277 bytes and eight normalized positional
differences; /Os gave229 bytes,250 differing positions, and explicit
allocation/placement construction gave273 bytes,94 differing positions.
No trial improved the maintained MAX_PATH source; they were reverted.
