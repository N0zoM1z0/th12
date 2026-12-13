# File ownership and sprite binding

The real file member BindSprite(VM, index) preserves the complete native
454B80/392-byte binding owner and closes ASCII initialization401090/391.
The file receiver reads its own data, busy state and sprite array. These are
actual uses, not an unused ABI argument. Original nominal method/class names,
authorship and production TU partition remain hypotheses.

## Receiver and unchanged physical contract

AnimationDocumentView gains one nonvirtual method and no data fields. Its138h
size and all existing physical assertions remain unchanged. The maintained
global BindAnimationSprite(file, index, VM) entry is an inline delegation to
that actual file member; it has no separate native owner or exact credit.
All affected fixed bindings name the emitted member body at454B80, rather than
an alias or a differently behaving wrapper.

The member rejects missing data or nonzero busy before changing any VM field.
Success stores the short sprite index, selects the72-byte sprite record,
publishes UV corners and dimensions, initializes both actual matrices, performs
the native double1/256 scale operations and texture ratios, and copies the
saved transform at its original point. It returns0/-1. The existing VM file
pointer remains untouched. No new index guard, ownership transfer, rounding
change or cleanup is introduced.

TH10's AnmLoadedView::SetSprite(VM, index) in AnmManager.cpp is the natural
source-shape reference. TH12's dimensions, UV handling, matrices and lack of a
VM-file write come from its own complete native owner. TH10 writes that field;
copying that operation would change TH12 behavior.

## Native evidence and complete codegen

The target-attested read-only Ghidra review retains the complete454B80..454D07
extent, no external interior reference and eight following INT3 bytes. Its
two-parameter fastcall hypothesis omits one of the real inputs. Native uses
EAX VM, EDX file and ECX index, with plain RET and observed0/-1 results. Existing
reviewed boundary and indeterminate origin classifications remain unchanged.

In the actual VC9 contexts, the meaningful member naturally retains precisely
that private convention. Its canonical complete392-byte primary PE/MAP/PDB
owner still passes every byte and its sole actual linked field with zero
differences. No register keyword, fake formal, byte payload or padding is used.

The two real ASCII calls now express file->BindSprite(VM,0/62h). This recovers
the native index-before-VM parameter preparation; the earlier file/index/VM
free helper moved the VM first and left ten differing bytes. The complete
ASCII primary now passes391/391 with all18 actual linked fields and zero
differences. Its existing factory remains69/all5/full0. Each primary retains
its own complete contribution and fixed native destinations; support equality
does not substitute for primary ownership.

## Actual affected scope

The other direct maintained callers are MenuJoystickDisplay, SessionHostEvents
and AnimationVmExecution. Their global source entry keeps the same meaning
through the inline delegation. Select their four configured contexts after
binding interface changes: apply-menu-joystick-bindings,
dispatch-session-host-event, dispatch-session-host-event-execution-context and
execute-animation-vm. These caller units were frontiers before this recovery;
their complete comparisons remain separate from the canonical binding and
ASCII results. Do not replay a historical rendering cohort merely because the
document header declares a member.

The bounded source verification scope is the four direct consumer drivers:
ASCII initialization, menu joystick display, host events and VM execution.
The existing standalone menu example supplies a file different from the VM's
stored file, checks both rejected states without VM changes, then verifies
direct member binding, UV/matrix outputs and preservation of that stored file.
Its original assertions remain intact; only the successful call now directly
names the meaningful member. Menu application still exercises the global
inline entry. Source examples do not establish original-game runtime or native
product closure, and the diagnostic address-anchor images are never run.


## Real execution-context baseline

The actual VM and host-event execution contexts retain a399-byte binding
support body rather than native392: VM is EAX, index ECX, file on the stack,
with RET4. The sole constant address is bound, but359 complete differing/missing
positions remain against native; this support receives no exact credit.

A bounded cold replay of execute-animation-vm using the exact81aaf39
pre-change source/recipe checkpoint also produces that399-byte body. Complete old/new
binding bodies, with their actual sole constant address replayed, have zero byte
differences. Both VM primaries are13744/native12992 with421/native435 decoded
fields. The399-byte support protocol is therefore an existing context frontier,
not a regression introduced by meaningful file membership. This does not
prove equality of the entire VM primary or native product closure.

In the newer 13,312-byte VM graph, force-retaining the actual menu page,
actual ASCII initializer, or both together retains the same 399-byte
binder and VM extent. The independent binder and ASCII initializer both
cold-replay exact. The combined diagnostic adds no surrogate argument caller.
In opcode 102, explicitly separating reference and literal integer paths
recovers a distinct load in three of four operand splits and changes the
interval from 212 to 241 bytes (native 240). The count still uses a stack
slot, native EBX; the file receiver still stacks, native EDX. Both lexical
operand-home forms give 13,360 bytes and 270 direct calls. Neither is selected.

The successful current VM family was preserved whole with its receipt while
that one old-interface baseline occupied the same fixed output. Restoring the
exact new inputs and complete current family keeps the original provenance;
no receipt is refreshed and no extra cold rebuild merely refills the cache.


## Complete direct-consumer results

| Selected primary | Candidate/native bytes | Decoded candidate/native fields | Strict result |
| --- | ---: | ---: | --- |
| apply-menu-joystick-bindings | 2399/2439 | 61/61 | Complete-size rejection |
| dispatch-session-host-event | 828/960 | 40/42 | Complete-size rejection |
| dispatch-session-host-event-execution-context | 884/960 | 42/42 | Complete-size rejection |
| execute-animation-vm | 13744/12992 | 421/435 | Complete-size rejection |

These inventories cover each complete primary contribution; decoded field
counts are not equality or exact credit. Binding support remains392/all1/full0
in the first two contexts and399/392/all1/full359 in the two actual execution
contexts. The bounded old/new comparison above addresses the latter protocol
without relaxing any primary guard. The four caller source bodies remain
unchanged; their actual inline global call entry delegates to the member.


## Source verification and checkpoint

All four direct consumer drivers pass with the actual modified source: ASCII
initialization, menu joystick display, host events and VM execution. The last
uses its maintained82-source dependency list and real CRT; other historical
integration drivers are not expanded into this verification scope. Actual
member/facade success, missing-data/busy canaries, preserved VM file and all
existing UV/matrix, script, callback and lifetime assertions pass.

Lightweight public CI, tracking/recipe validation, generated-progress
consistency and diff review pass. Only ASCII initialization newly enters the
exact ledger; binding and factory retain their previous canonical acceptance.
No Oracle/toolchain/Wine changes or full historical replay are involved.
Complete generated families and receipts, the one old-interface baseline and
scratch remain disposable under [artifact retention](RE_ARTIFACTS.md). Retain
these findings and source/recipe checkpoints in Git before cleanup.
