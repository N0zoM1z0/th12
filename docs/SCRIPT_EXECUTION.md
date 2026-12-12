# Installed SCPT execution, call frames and scheduling

R04 B connects actual archive/resource/SCPT installation to the maintained
generic interpreter, frame entry, thread creation and scheduler. The real-CRT
driver has 35 owned translation units, the existing SDK forwarder and synthetic
input files. It passes in both lock modes, reusing R04 A's actual acquisition/
extension examples; no owned provider is replaced. Base manager virtual defaults remain
actual base defaults. Actor-specific instructions and global references are
separate R04 C/R06 services.

## Installed instructions and nested frames

The driver adds an encrypted `execution.ecl` entry to its prepared archive.
Actual Pbg I/O, cipher scatter, resource loading and program installation supply
nine sorted subroutines. Every executed instruction, subroutine name and frame
lookup points into the retained installed blob; the test does not build a
replacement program table. Actual program destruction releases the installed
table before the caller frees the input blob.

A parent reserves 32 local bytes, pushes typed float 7.75 and calls a child with
a referenced float-to-integer parameter. Saved top is 44, but evaluating that
same-VM typed-pop reference reduces current top to 36. Frame entry retains both
values, transfers integer seven and saves the post-evaluation snapshot. The
child reserves eight local bytes, computes integer twelve and square root three
with actual stack/reference/math owners, then returns. Parent resumes after the
call, pushes marker 99 and reaches its future time gate. Metadata still records
snapshot 36, caller time zero and the actual call pointer. The marker pop returns
top to 36. Trace formatting also consumes installed records through the actual
RET-only variadic trace owner.

This checks the three-word TH12 return metadata under actual execution rather
than a scheduler or interpreter fixture. It does not add malformed-input checks
or change the native stack-capacity policy.

## Thread publication and ownership

Two explicit-ID workers publish at the auxiliary-list head through actual
StartSecondaryThread. The scheduler snapshots next before running the parent,
so neither new worker executes during that first update. Fresh metadata is
zero/four/zero/zero; difficulty and owner come from the parent. The next update
runs both workers, creates their local frames and stores marker 37.

Installed control instructions set/clear bit zero without changing other flag
bits, update the selected thread's +1018 cell and null the other worker's
instruction. Actual scheduling unlinks and deletes the terminated VM/node,
repairs the root link and restores main as current. The survivor advances to
its timed return and is reclaimed. A separate installed stop program nulls both
workers and actual scheduling reclaims them.

Anonymous creation uses ID -1. FindSecondaryThread starts with the embedded
root/main, whose reset ID is also -1. A lookup for -1 therefore finds main before
the anonymous auxiliary worker in this setup. The driver checks that collision
separately and uses distinct positive IDs for targeted termination. This is an
observed lookup order, not a uniqueness guarantee or a new ID allocator.

## Failure publication and cleanup

Main termination returns -1 immediately and leaves its newly published worker
unexecuted and linked. Actual release followed by actual main reset performs
cleanup: release alone retains root links, while reset alone would discard a
live auxiliary allocation. No automatic failure cleanup is added.

A missing nested subroutine leaves caller instruction null and the already
written sixteen-byte fresh-frame metadata intact. A separate destination-VM
call checks the less visible publication consequence: failure leaves
manager.current pointing at that destination, with caller/destination instruction
null. Success restores the previous current context; failure does not roll back
the stack or current pointer.

```bash
scripts/repo-python scripts/test-script-execution.py
```

These are bounded maintained-source examples with real CRT/Wine execution over
synthetic inputs. Archive bootstrap, original global/data initialization,
concrete actor virtual services, whole-product closure, original/reconstructed
runtime parity and portability remain open.

## Complete native contexts

Four selected recipes retain the actual resource/program-to-scheduler root and
the complete lower graph. Actual allocation/deletion retains the derived/base
program vtables. An independent BeginLoad receiver preserves its real input
contract. Internal interpreter/frame/thread helpers have no extra diagnostic
entry arms. The math, polar and RET-only trace translation units retain the
historical ordinary-COFF boundaries; the remaining owned graph uses VC9 /GL.
These address-anchor images are never executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit run-secondary-script-resource-context --unit enter-secondary-script-frame-resource-context --unit start-secondary-thread-resource-context --unit update-secondary-scripts-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit run-secondary-script-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit enter-secondary-script-frame-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit start-secondary-thread-resource-context
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-scripts-resource-context
```

The interpreter manifest covers its full 7,194-byte owner, including the
62-entry jump table and 90-byte selector map, with all 198 native linked fields
and fixed local destinations. Frame entry, thread creation and scheduling retain
their complete 614/147/142-byte native owners and five/three/three fields. Cold
comparison and primary PE/MAP/PDB ownership are required independently of the
execution examples. Historical canonical recipes and exact entries stay intact.

The initial complete cold interpreter context was 7,202/7,194 bytes and failed
the strict complete-size guard. The [selected math-argument update](SCRIPT_INTERPRETER.md#outgoing-math-slots)
now has 7,170/7,194 bytes in this graph with the same 195 linked-field roles. Its full primary contribution decodes 195 linked fields
and the entire 62-entry table/90-byte map. The 90 selector bytes agree in full;
the native table/map offsets remain fixed requirements. The candidate has one
fewer PushSecondaryValue call and two fewer SecondaryFloatDestination calls:
shared store tails replace the two latter sites. This accounts for 195 versus
198 fields without treating missing calls as replayed fields. Its VM cache is
ESI versus native EDI, with changed dispatch/loop/register scheduling despite
the same fixed 120h stack allocation. Size and near-identical dispatch data do
not establish a complete match.

Frame entry is 588/614 bytes with all five candidate fields decoded. Destination
is ESI and skip EDX rather than native EAX and stack skip. Candidate uses a
rotating reference mask and different payload-load/loop scheduling. Native
reloads the per-iteration index for its variable shift. Thread start is 144/147
bytes with three fields; its complete native allocation/list protocol is
retained, but the changed frame-call interface removes native's final skip push
and destination move. No fake argument or register declaration repairs this.
Scheduler is 158/142 bytes with all three fields decoded. It retains the native
EDI manager and next-node snapshot protocol, but introduces an EBP/aligned frame
and stores the first-node flag on the stack instead of native EBP. None of the
four complete primary owners passes its native size guard in this resource
context. The [separate actor-state graph](SCRIPT_CALLS.md#scheduler-caller-context)
later closes the scheduler at 142 bytes without a direct scheduler or
internal-helper probe. The resource graph is unchanged.

| Complete owner | Native/candidate bytes | Native/candidate fields | Strict result |
| --- | ---: | ---: | --- |
| RunSecondaryScript | 7194/7170 | 198/195 | Complete-size rejection |
| EnterSecondaryScriptFrame | 614/588 | 5/5 | Complete-size rejection |
| StartSecondaryThread | 147/144 | 3/3 | Complete-size rejection |
| UpdateSecondaryScripts | 142/158 | 3/3 | Complete-size rejection |

A read-only instruction/operand audit corrects the earlier 197-field count to
198: native +82 is the absolute selector-map reference to 00468D30. Both native
interpreter manifests now include that fixed local field, alongside +89 and all
62 jump-table cells. This changes comparison requirements only; neither source,
producer contract nor accepted ledger changes. The original stripped PE has no
base-relocation directory, so this target audit uses decoded operand addresses
and the reviewed table/map layout, not the candidate-PE relocation decoder.
The latter still covers the complete candidate contribution. Existing cold
receipts remain bound to the unchanged producer; none is refreshed or forged.

All four selected cold contexts have complete primary ownership, full candidate
field decoding and classified strict rejections. Together with the actual
installed-program execution examples, **R04 B's bounded dependency gate passes**.
No new exact row is added. Proceed to R04 C actor construction/position/motion/
lifetime and genuine caller context; retain these private-ABI/TU/inlining/frame
frontiers for R09. Concrete actor virtual/global services stay explicit R04 C/
R06 obligations. Before cache cleanup all four producer receipts were verified;
recreate only selected units when they are needed again.
