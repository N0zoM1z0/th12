# Script call frames, thread creation and scheduling

[Installed SCPT execution](SCRIPT_EXECUTION.md) adds actual resource/program,
interpreter, frame and scheduler integration. The focused fixture tests below
remain separate contract examples; their interpreter fixture is not used in
that integration driver. Historical producer results below retain their named
contexts.

TH11's natural script helpers provide the starting structure, but TH12's actual
call-frame protocol differs. Four native owners now have independent complete
instruction/CFG/return/neighbor review, maintained source and current native
comparison units. Existing candidate boundaries remain unchanged, including the
single unreachable alignment NOP inside frame entry. No external interior entry
was identified.

| TH12 entry | Operation | Native bytes | Cold candidate/status |
| --- | --- | ---: | --- |
| 00466F00 | EnterSecondaryScriptFrame | 614 | Native-size cold primary frontier; field offsets differ |
| 00469110 | StartSecondaryThread | 147 | Exact (primary cold graph) |
| 00468D90 | UpdateSecondaryScripts | 142 | Exact with the actual actor-state caller and interpreter |
| 00466EA0 | TraceSecondaryScript | 1 | Exact |

Frame entry and thread start retain strict complete-size rejections. In this
linked context frame entry takes the destination in ESI and skip in EDX,
instead of native EAX destination / stack skip. Thread start consequently calls
that different boundary. The complete interpreter source is now present and
remains a [nonexact owner](SCRIPT_INTERPRETER.md).

### Scheduler caller context

The complete 142-byte scheduler has 60 decoded instructions, two `RET 4`
sites, and INT3 padding on both sides. The direct calls at `0x00413C63`
and `0x00413F0C` come from actor state; `0x0043E916` comes from the script
preview. The target scan found no absolute pointer or additional entry or
interior call/jump candidate. No nominal source type or origin is inferred.

The canonical actor-state probe retains the two real calls without adding
a direct scheduler root. VC9 keeps the manager in EDI, the first-node flag
in EBP and a fixed one-word frame without an aligned prologue. All 142 bytes
and the interpreter call and two deallocation fields cold-replay with zero
differences. The isolated scheduler-root resource graph is still 158 bytes
with a dynamically aligned frame. Receipt-checked controls with the actual
preview caller alone and with both owners also give 142 bytes and complete
zero-difference field replays. Only the cold actor-state recipe is canonical;
the actor-state and interpreter bodies themselves are not exact.

```bash
scripts/repo-python scripts/replay-exact-units.py --unit update-secondary-scripts-actor-context
```

## TH12 frame metadata

Frame entry at 00466F00 receives destination VM, caller VM and skip count.
It saves the destination's original stack top before any parameter evaluation.
For an initially empty stack it pushes the zero prefix and places transferred
arguments at byte **16**. For an existing stack, arguments begin at savedTop+12.
TH11 instead starts these areas at 12 and savedTop+8.

The extra TH12 word is a snapshot of the destination's **current** stack top
after argument evaluation. For a fresh frame that snapshot is four. With an
existing stack, raw-pop the saved frame word, restore the original top and its
last word, then push the snapshot, caller time bits and caller instruction
pointer. A fresh frame writes the snapshot followed by two zero words. Argument
storage follows these three words, but is not added to stack.top by this helper.
The stack frame field itself is not reset here.

Original top and snapshot are deliberately separate: a reference read from the
same VM can pop typed values before the snapshot is captured. Combining them
would corrupt the call protocol. Each metadata push retains the native strict
top+4 < 4096 test and wrapping integer addition. Argument writes do not gain a
new capacity check. Take the live time and instruction words only after each
push's capacity check. At `004670A8` the native time read is a DWORD move,
not an x87 load. Copying the raw word preserves its NaN payload and removes
the candidate's unconditional load/round before the guard. The focused
real-CRT example checks the stored time bits, the instruction pointer and
the skipped writes when only the first metadata word fits. This source is
not a malformed-bytecode safety claim.

Both cold frame-entry graphs are 580/614 bytes and retain all five native
field roles. The two interpreter graphs remain 7,234/7,194 with all native
roles; the polar pair and actor-context scheduler both replay exactly. The
resource and installed-script real-CRT fixtures pass with the typed extension
document slot. Native entry calls at `0046734D` and `00469198` come from the
interpreter and thread starter. The stack skip and the per-argument shift
remain open in those actual callers' graphs.

## Typed argument transfer and context publication

The first payload word selects the typed-record offset; skip advances both that
offset and the argument index. Records advance by eight bytes, outputs by four.
Source tags `f` and `g` select float; other source tags select integer. Target
tag `f` selects float storage; other target tags select integer storage. The
reference bit uses the actual argument index. References resolve in the caller
VM through the maintained integer/float readers, including local, typed-pop and
virtual global reads.

The destination tag is reloaded from caller.instruction **after** a reference
read. The instruction pointer and argument count are also read again at their
observed points. A virtual read can change them; caching the old record's target
tag as in the borrowed source would change observable behavior.

After metadata publication, the caller's manager.current becomes the destination
and the actual program lookup selects payload+4. The selected current VM receives
the returned instruction and time zero. Success restores the previous context.
On a miss, the RET-only variadic trace is called with the name, caller.instruction
becomes null and the function returns -1 **without** restoring manager.current.
There is no stack rollback or new lookup-failure cleanup.

## Thread ownership

StartSecondaryThread at 00469110 allocates an actual 1024h VM and Ch list node.
The VM member constructor initializes stack top/frame. The body sets time, ID,
owner, null instruction and inherited difficulty; it does not zero the remaining
VM storage or invent allocation-failure recovery. The new node is inserted at
the auxiliary-list head, repairing the old first node's previous link, before
calling real frame entry. Its return status is ignored. A failed call therefore
leaves the allocated thread published and retains frame entry's failure context.

Existing lifetime release/reset operations own subsequent cleanup. The embedded
main VM and borrowed program are not separate thread allocations.

## Scheduler boundary

UpdateSecondaryScripts at 00468D90 starts at the embedded root node. Each next
pointer is snapshotted **before** interpreter execution. A thread inserted during
that execution need not run until the next update. The manager publishes the
node VM as current before calling the interpreter with the supplied delta.

Failure of the first/main execution returns -1 immediately and preserves the
auxiliary list. Failure of a later execution deletes manager.current, unlinks
and clears the node's links, and deletes the node. Successful iteration completion
restores manager.current to embedded main and returns zero. The distinction
between manager.current and node.vm is retained at the deletion point.

RunSecondaryScript at 00467170 now has complete maintained source in
SecondaryScriptExecution.cpp. The current root graph retains its EAX VM / stack
delta entry shape, but register/frame generation and complete interpreter and
scheduler bytes still differ. No fake register parameters are introduced.
Exact closure and original-game runtime equivalence remain open.

## Validation scope

TraceSecondaryScript at 00466EA0 is a real one-byte RET owner with variadic call
sites. Its empty C++ implementation has normal-COFF full-owner comparison.
Frame producers compile that actual trace TU as normal COFF to retain the
observed call boundary. A source-only LTCG empty trace could remove the call;
no invented output behavior is added.

All linked units retain exhaustive native callee fields, current source/tool
receipts and complete primary-source PE/MAP/PDB ownership. Size equality and
masked diagnostics grant no exact credit. Diagnostic anchor images are not run.

```bash
scripts/repo-python scripts/test-script-calls.py
```

Source examples link actual frame/start/scheduler, reference/lookup and
release/reset implementations with the real pinned VC9 i386 CRT. The actual
program TU supplies its base vtable; test load/extension overrides abort if
invoked and never execute.
The interpreter is an explicit test fixture that returns selected statuses and
can call the actual thread creator. No fixture interpreter is production source.

Cases cover all four type conversions, local/virtual references, skip indexing,
instruction mutation during a virtual read, fresh/nested metadata, same-VM
typed-pop snapshot capture, blocked metadata pushes, lookup miss publication,
allocation/list insertion/difficulty inheritance, main versus auxiliary failure,
next-node snapshot behavior and actual lifetime cleanup. Whole-interpreter,
original-game runtime, exception-path and portability equivalence remain open.

### Separate byte-tag and word cursors and recapture the lookup owner

The native frame transfer advances a byte offset for each pair of tags
and a separate unsigned byte cursor divided by four for the aligned
value word. The source now chooses the stored type before loading its
word, captures the resolved scalar, and rereads the destination tag
after the reference callback. Keep both cursor increments and the
original skip calculation. After publishing the destination as
manager.current, reload caller.owner before the real subroutine lookup
and publish the result and zero time through that captured manager's
live current VM. This preserves the native lookup and publication
sequence without introducing a fake calling convention.

In the retained-provider scheduler/dynamic-stack graph, the complete
frame owner improves from 580 to **618/614** bytes, all five native
field roles; thread start improves from 144 to **146/147**, all three
roles. The native 10h frame versus candidate 18h and the private
frame parameter placement remain open. The same graph restores the
large interpreter's EDI VM receiver and four register-save prologue;
its extent remains 7,174/7,194, 120h frame, all 198 fields, 90 selector
bytes and interval deviation 45. Word-index-only, scalar/union and
owner-only controls were compared; the combined separate-cursor
form preserves the native source captures and improves the two
provider lengths while restoring the interpreter receiver. This is a
retained-provider diagnostic, not new cold evidence or exact credit.

The real CRT call fixture now checks 18 mixed-alignment and skip
examples (nine format lengths, both skip counts), with independent
byte tags, aligned words, both conversion directions and untouched
following argument storage. The existing callback replacement,
metadata, failure and thread cases and the full interpreter fixture
pass. No target-runtime equivalence is claimed.

The selected cold run-secondary-script graph now reproduces the
618-byte frame and 146-byte thread-start provider extents, with
all five and three native linked roles respectively. The receipt
verifies; neither provider is exact. The directly affected canonical
script-polar-pair (30 bytes) and update-secondary-scripts-actor-context
(142 bytes, all three fields) also pass independent cold replay with
zero differences. The independent resource graph and standalone
frame/thread primary recipes were not rebuilt.

### Recover the stacked skip and common integer publication

Select the current reference bit by shifting the zero-extended mask
right and testing its low bit. The pinned VC9 i386 hardware masks the
count, as in the native left-shift predicate. This natural equivalent
prevents rolling-mask induction from taking the argument-index register
and restores the native 10h frame and stacked skip parameter. The two
integer destination conversions join one common raw-word store, while
float destinations keep their separate typed stores and live tag reload.
No dummy arguments or register declarations are used.

The retained-provider scheduler/dynamic-stack graph gives frame entry
**616/614**, all five roles, and thread start **147/147** with all three
fields at native offsets. The independent start-secondary-thread cold
primary build passes strict comparison with zero differences. Its actual
frame provider also has 616 bytes. This accepts the complete thread-start
owner, not the still-nonexact frame provider. The interpreter has the
native 21-byte opcode 11 call interval (stack skip, EAX/EDI arguments),
7,174/7,194 bytes, all 198 roles and 90 selector bytes, original 120h
frame and EDI receiver. Interval deviation falls from 45 to 43. A fresh
selected interpreter cold build is still required. The right-bit-only
control produces 625 bytes for frame entry; explicit masking produces
a different frame and thread call ABI. The common integer-tail form is
selected because it also retains the native result-publication structure.

The real VC9 CRT call fixture passes four new 34-argument packets
covering integer/float sources, mask boundaries and hardware count
wrapping, raw integer outputs, callback counts and untouched following
argument storage. These are pinned x86 source behavior examples, not
a portable C++ shift or malformed-input safety claim. Existing call and
full interpreter fixtures pass.

The selected run-secondary-script cold producer reproduces the 616-byte
frame and 147-byte thread-start providers, with all five and three
native linked roles. Its receipt verifies; the frame retains the native
10h local frame and RET4 exits, but remains nonexact. The large primary
interpreter retains the 21-byte opcode 11 call interval, native VM
receiver and 120h frame. Both directly affected historical exact units,
script-polar-pair (30 bytes) and update-secondary-scripts-actor-context
(142 bytes and three fields), pass independent cold replay with zero
differences. The independent resource graph and standalone frame primary
recipe were not rebuilt. Thread start has its separate complete cold
primary exact comparison.

### Capture and publish the final guarded frame word

The native existing-frame and fresh-frame paths check capacity separately
for the time word and final instruction word, and converge on the final
word publication. Preserve the two paths, read the instruction pointer
only after its own capacity check, and capture the actual destination
slot in each path before writing the selected pointer or zero and
advancing top. A capacity miss proceeds directly to subroutine lookup,
not a frame rollback. This is an ordinary typed pointer and live stack
slot capture, not a new call or artificial padding.

The independent enter-secondary-script-frame cold primary build now
produces the complete native **614-byte** extent (prior 616 in the
scheduler graph), all five linked roles and native 10h local frame
and stacked skip. The final two fields match their original offsets
537 and 568; the first three remain at 154, 228 and 259 instead of
169, 244 and 275. Summed field-offset deviation decreases from 51 to
47. Strict comparison rejects the exhaustive field manifest; no exact
credit. The same primary graph retains the 147-byte thread provider
with all three native offsets. Retained-provider scheduler diagnostics
retain the 7,174-byte interpreter, all 198 roles, native 120h frame,
EDI receiver, 90 selector bytes and interval deviation 43. Various
loop and metadata controls did not improve this result.

Four new real CRT nested-frame capacity cases (initial top 4080, 4084,
4088 and 4092) check all three independent metadata guards, preservation
of the old frame word and untouched final stack word, lookup and restored
current context. The first test run exposed an incorrect fixture
assumption after the preceding deliberate lookup failure: reset current
before each independent trial. With that correction the call and full
interpreter fixtures pass. Original-game runtime equivalence remains
open. A fresh selected interpreter and exact dependent replay are
still required.

The selected run-secondary-script cold producer also reproduces the
614-byte frame with the same five native roles and offsets
154/228/259/537/568, and the 147-byte thread provider with all three
native offsets. The independent primary start-secondary-thread,
script-polar-pair and update-secondary-scripts-actor-context recipes
all pass scoped cold regression at 147, 30 and 142 bytes with zero
differences. The independent resource graph was not rebuilt.

### Guard the transfer cursors and retain the checked metadata index

At `00466F03` and `00466F4D` the frame entry reads the incoming skip slot
separately for the tag byte offset and the first argument index. Keep those
samples around the initial frame setup. The native bound test precedes the
argument output and word cursor setup; each iteration then captures the
active instruction for the source tag, word and reference mask, but reads
the destination tag and next argument bound after the callback. For the
last metadata word, both capacity paths share the indexed store, using the
stack index tested before the instruction pointer/zero selection.

The selected cold frame primary and the provider in `run-secondary-script`
are both **614/614** bytes, with the native 10h local frame and stacked skip.
All five roles bind, at **156/230/261/537/568**, versus native
169/244/275/537/568. In a full role-bound diagnostic the equal suffix
starts at +1CCh, up from 115 to 154 consecutive bytes. Summed field-offset
deviation improves from 47 to 41; same-offset differing bytes rise from
431 to 436. The first three call fields move closer, but strict field-layout
comparison still rejects the owner. The large interpreter's extent, frame
and field roster do not change.

A retained-object relink using one typed cell for the raw and resolved
argument puts the first call one byte after native +169, but yields a
623-byte entry and shifts the two metadata fields that already agree.
An explicit left-shifted reference mask expands the entry to 652 bytes.
Forcing a separate instruction reload immediately after the initial bound
test moves the previously aligned fields by three bytes. None of these
controls replaces the selected source.

The real VC9 CRT call fixture passes four empty-transfer cases (fresh or
existing frame with skip zero or one), comparing all stack bytes and the
lookup result. Two replacement cases verify that a reference callback can
shrink or extend the remaining transfer while changing the current
argument's destination tag. The complete interpreter fixture also passes.
Scoped cold replay retains `start-secondary-thread` (147/147),
`script-polar-pair` (30/30) and `update-secondary-scripts-actor-context`
(142/142) with zero differences. No original-game runtime equivalence or
exact frame/interpreter credit is claimed.
