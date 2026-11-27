# Animation execution consumers — R02 C in progress

R02 B supplies the complete interpreter and lower provider graph. R02 C connects
that source to existing consumers, preserving narrow boundary tests where their
synthetic reentrancy scenarios still serve a distinct purpose. Source integration
and exact codegen remain separate. This package's source gate is still open.

## Event propagation checkpoint

`tests/animation-events.cpp` now links the actual interpreter instead of defining
`ExecuteAnimationVm`. Each synthetic event VM has a checked complete 4B4-byte
backing allocation. A real instruction sequence performs fallback event lookup,
reference-based assignment and wait/frame processing, then reaches an installed
member observer at +4A8. The observer checks actual event consumption and saved
timer state. Test callbacks remain synthetic inputs; six unexercised SDK math
provider fixtures terminate the test if called. All owned providers use source.

The original signed-event, callback-before-store, parent suppression, changed
head, changed current payload/next, null callback, miss and nonrecursive
notification examples pass with real execution. A replaced node still notifies
the captured child but executes the fresh payload. Consequently the notified,
unexecuted child retains its event, while the replacement's previous event is
consumed and cleared. The old interpreter fixture could not establish that
last state transition.

Two explicit `-execution-context` recipes supply real VM/provider code to the
event owners' primary source context. Both were cold-built, with primary
PE/MAP/PDB attribution and exhaustive complete candidate decoding:

| Owner | Candidate/native bytes | Candidate fields | Result |
| --- | --- | --- | --- |
| Notification only | 106/102 | 2 | Full-size rejection; stack event/RET8 versus native BX event/RET4 |
| Notify and execute | 130/129 | 4 | Full-size rejection; real VM restores EBP/aligned frame and unconditional EDI save, but event remains stack/RET8 |

The original independent 102-byte exact notification producer remains unchanged.
The 113-byte declaration-only execution context remains an independent frontier.
The new context binds both calls to the real support-owned interpreter, not a
VM anchor. No prefix, alignment or size-only credit is accepted. Native origin
and boundary classifications are unchanged; no exact ledger row is added.

```bash
scripts/repo-python scripts/build-match-unit.py --unit signal-secondary-animation-event-execution-context --unit signal-and-execute-animation-event-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit signal-secondary-animation-event-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit signal-and-execute-animation-event-execution-context
scripts/repo-python scripts/test-animation-events.py
```

Both frontier comparisons return nonzero. Complete generated families are
disposable after findings are retained; cold-build selected units before replay.

## Remaining work

Complete actual outer host-event and settings-notification coverage. The update,
removal and factory driver below already supplies the next source checkpoint.
Keep unimplemented original hook installation
assigned to R05/R06 rather than inventing a script operation to install a hook.
Remaining ABI/TU frontiers feed R09, and original/reconstructed game runtime
comparison remains R10 work.

## Update, removal and factory source examples

`scripts/test-animation-update-integration.py` now passes with the actual
interpreter, pool, publication, both update paths, removal, binding and outer/
related/inherited factories. Existing `scene-animation-lifecycle` boundary
examples remain separate, retaining their synthetic reentrancy observations.
The new driver has no interpreter or owned-provider substitute; synthetic member
callbacks are protocol inputs, and only the unexercised SDK math boundaries
are service fixtures.

The primary path honors a nonzero update-callback result before interpretation.
The secondary path ignores it, executes the VM and clamps unsupported layers to
30. Both honor a terminal interpreter result, including actual opcode 2 before
the execution observer can run. Examples check saved traversal cursors,
ordered layer chains, processed counts, release-time link mutation, detached
children, pool and heap cleanup, and live critical-section exit conditions.

Actual scripts also execute during all related publication choices, inherited
binding and outer factory creation. A script writes the child's rotation before
the inherited factory overwrites it with the source rotation after binding;
its separate position write survives. Other examples retain file/script IDs,
pre-reset RNG flag clearing, shifted offsets and bind-at-position behavior.
These are source protocols, not original-game runtime equivalence.

Two selected primary-owner contexts were cold-built with the real execution and
removal providers. Complete PDB ownership and decoding give primary 241/227
bytes with 12 fields, and secondary 243/243 bytes with 11 fields. The primary
still lacks the native EBP/aligned frame and lowers its layer-tail loop
differently. The secondary reaches strict full replay with all 11 fields bound,
but 46 bytes differ in tail initialization/capture and store scheduling. Both
remain exact frontiers; independent historical contexts are unchanged.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-scene-animation-primary-execution-context --unit update-scene-animation-secondary-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-animation-primary-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-animation-secondary-execution-context
scripts/repo-python scripts/test-animation-update-integration.py
```

Both comparisons return nonzero. Outer host coverage is still pending.
