# Script viewer construction, registration and factory

The complete790h owner now supplies constructor40EA30/155, task registration
40EAD0/195 and factory40EDF0/68 as complete exact ordinary source. The same cold
primary image preserves name cleanup40E850/83 and parent destruction40EBA0/462.
All4/10/5/2/47 fields and every byte agree, respectively. This closes these
native owners, not the startup frontier, main update/draw bodies or runnable game.

## Construction and physical storage

Worker10, three selectors3C/114/1EC and VM2C8 construct before the enclosing
790h clear. Each selector sets wrap1, depth0, current0, excluded count0 and
count999; other selection bytes remain untouched at that boundary. The worker
installs its vtable and clears handle/id/stop/active while leaving unknown014
and entry untouched. The VM constructor performs its own4B4h clear and sets
sprite id to-1 before the outer clear overwrites these member values.

`ScriptViewerSelectionStorage` adds ordinary construction to the existing
physical selection view; the D8h layout and existing startup projection remain
unchanged. This source reuse does not prove original nominal inheritance.
No overwritten writes were inserted into the outer constructor. After its
memset, the parent sets flag2 and publishes itself at4B43D0, then returns self.
The linked private ESI receiver follows naturally from the actual factory caller.

## Registration and allocation failures

RegisterTasks first points the existing asset-table slot4B452C at row0 of the
existing4AEBF0 table, then resets stage4B0CB0 and next stage4B0CB4. These are
shared established globals, not duplicate viewer-only storage.

Each24h chain element has its ordinary constructor, flags OR3, callback and
context assignment. The update chain uses callback40F650 and priority5; the
draw chain uses40F660 and priority46. The owner publishes each element only
after real chain registration. Those callbacks are typed fixed boundaries
in this creation checkpoint. The later [drawing checkpoint](SCRIPT_VIEWER_DRAWING.md)
supplies40F660/10 as exact source. The later [update checkpoint](SCRIPT_VIEWER_UPDATE.md)
supplies40EE80/1228 with an open spawn frontier and exact tail40F650/5.

CreateScriptViewer allocates790h, invokes the actual constructor, and calls
RegisterTasks. A nonzero result destroys/deallocates the captured owner and
returns null; success returns it. The native factory has no EH handler.
Throwing operator new before construction leaves all globals untouched.
Registration allocation exceptions propagate with the viewer already published:
failure on the first chain leaves no chain, failure on the second leaves the
registered update chain. The source deliberately retains that native ownership
behavior; it adds no automatic owner cleanup around registration.

## Independent review and native closure

The three recovered inventory gaps cover36/63/28 instructions and155/195/68
code bytes through their returns, with no undecoded or internal uncovered bytes.
Preceding/following INT3 runs are1/5,5/13 and1/12 bytes. Full-file raw exterior
interior-pointer and E8/E9 relative32 review found no candidates. Constructor
and registration entry references occur in the factory at40EE04 and40EE10;
the raw scan found no direct factory entry references. Lack of a known caller
does not remove its emitted body. Authorship, original nominal declarations,
per-unit production flags and link partition remain indeterminate.

The exhaustive operand review includes both DIR32 fields of the table-slot
store, BSS destinations, callback addresses and every direct call. The strict
Oracle checks target/source/tool/cold-producer binding and full PE/MAP/PDB
primary ownership before complete comparison. No masked diagnostic earns credit.

All five units share one36-TU producer. The parent uses its existing/EHs
profile with the real nonthrowing CRT free declaration; support providers retain
their explicit profiles. RuntimeWorkerLifetime uses the established TH12
title-constructor/Ob2 profile so actual automatic worker construction can inline.
TH10 is a source-pattern reference, not a compiler-profile authority.

The same-image full parent handler27/all3, FuncInfo36, map16, worker10/VM2C8
cleanup thunks11/14, actual worker destructor16/all2, VM destructor34/all1 and
Stop101/all3 all agree. Actual VM constructor107/all1 also agrees. These support
checks earn no duplicate canonical credit. See [lifetime proof](SCRIPT_VIEWER_LIFETIME.md)
for the full exceptional and normal destruction protocol.

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-script-viewer \
  --unit initialize-script-viewer --unit create-script-viewer \
  --unit clear-script-viewer-names --unit destroy-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit construct-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit initialize-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit create-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit clear-script-viewer-names
scripts/repo-python scripts/compare-linked-function.py --unit destroy-script-viewer
scripts/repo-python scripts/test-script-viewer-creation.py
scripts/repo-python scripts/test-script-viewer-lifetime.py
```

Select these five only after their shared primary/header/context changes.
Startup's independent two-unit producer needs no unrelated historical replay.
The diagnostic address-anchor image is never executed.

## Bounded real-CRT protocols

The new eight-source VC9 i386 CRT driver executes the actual parent constructor,
registration, factory, destructor, VM, worker and chain providers. Explicit unused
child destructor and callback fixtures separate untested child behavior.
Only the primary and VM translation units redirect memset to an observation
fixture; native comparison uses no such redirects. Redzones and A5 initial
storage expose member initialization order and untouched bytes before each
clear. The final790h clear, flag2 and publication are observed before chain
allocation. A stage mutation at the first allocation proves later code does
not repeat its initial reset. A6 chain storage verifies flags preserve other bits.

Five passing cases cover construction alone, successful creation, and allocation
failure at the owner, first chain and second chain. They check publication,
priorities, callbacks, real list insertion/removal, caller destruction of partial
owners and both clear boundaries. The separate lifetime driver exercises the
seven name/reload/child/member/unwind cases using the actual parent constructor.
These source protocols are separate from original-game runtime equivalence.
