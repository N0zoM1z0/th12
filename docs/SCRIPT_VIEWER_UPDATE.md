# Script viewer update and native services

The full Update40EE80/1228 and registered tail callback40F650/5 now have ordinary
source and are exact in their respective selected contexts. Update with the
actual actor factory binds all 78 fields; the callback binds its sole jump.
This graph also supplies exact chain suspension40E810/30, reference suspension
40EA10/31 (nonexact), exact mode selection40F720/30 and exact worker
start464CB0/56. Native comparison
and runtime protocols are independent gates. The complete target is still not
runnable; diagnostic address-anchor images are never executed.

## State and input contracts

State0 clears the old names before two independent FindFirst/FindNext passes over
`../../data/*.ecl`. It counts every returned item without filtering attributes,
closes the first handle even when invalid, publishes the first count, allocates
an uninitialized pointer table and reopens the search. Each second-pass name gets
strlen+1 storage and a fresh table/slot read after allocation. It calls FindNext
even after the last bounded iteration. A shorter second pass leaves the original
count and untouched remaining pointers. A failed second FindFirst still leaves
the first pass's last filename in the local WIN32_FIND_DATAA and does not bypass
the bounded copy loop. No error repair, table initialization or filtering is added.
It then sets menu/file/entry counts3/count/1 and wrapping1, selects0 with the
observed signed-count rules, enters state1 and writes position77C/780/784 as
0/32/0 plus value788=1000. Selection previous/saved/excluded fields are preserved.

State1 snapshots each active selection's current into previous before moving it.
Down/up use freshly tested pressedC or repeat8 bits20/10; file/entry movement uses
80/40. Both directions are independent tests. Menu2 acts only on pressed mask
80001 and asks the actual runtime mode service for3. Menu0 releases host,
references, files,43C4,pool,popups and master in order, clears preview bit2,
starts the actual worker10 with LoadScriptViewerManagers40ED70 and this context,
then enters state2. Boundary callbacks can replace globals or set flags during
these calls; the captured viewer still receives the final state write.

Menu1 requires a nonnull master, updates entry selection, then tests physical
input10 for80001. On confirmation it suspends references and refreshes emitters,
resets references, suspends/resets files, pauses/clears master, suspends host,
suspends/resets pool and creates an actor from the current master's program8C
subroutine table. Its50h parameter block is cleared, XYZ explicitly set0 and
counter14 set10000. The CreateSecondaryActor result is ignored; state4 wins after
that call. New globals and entry selection are read after earlier services.

State4 overlays the existing input storage with ReplayInputRepeatView: old118
goes to11C, raw000 goes to118, actual repeat update40F690 runs, then raw pressedC
overwrites debug pressed124. Only bit100 resumes the owner graph. It resumes
references, resets them, resumes/resets files, resumes/clears the captured master,
then captures the retained pool, resumes its chains, clears all666FC0 record
bytes and zeroes count666FD8/cursor666FE0 on that captured pool. State becomes1.
The held/repeat overlay is not a second input global. TH10 corroborates the broad
state shape, but its input masks and record layouts are not TH12 evidence.
Other states only return1.

## Service boundaries

SuspendScriptViewerOwner40E810 guards each chain independently and ORs bit2.
SuspendScriptViewerReferences40EA10 intentionally dereferences both chains
without guards and calls existing stack/RET4 RefreshSecondaryReferenceEmitters
4385B0 on the captured reference owner. That1968-byte emitter body is unsourced.
Reset references436100/324 now has complete source in a separate selected
context; see [reference reset](SESSION_REFERENCES_RESET.md). It remains a fixed
boundary in this update producer. Host suspension41D560/1108 remains unsourced.

SetNextRuntimeMode40F720 reads existing MainRuntime flags590: bit2000 forces
mode558=2; otherwise it stores the requested mode. StartRuntimeWorker464CB0
calls real Stop first, stores routine18/active10=1/stopC=0 and invokes actual
_beginthreadex with context,0 flags and threadId8. It then publishes the returned
handle4. Its logical C++ signature is ordinary; native EAX worker/EDI routine/
stack context must follow from the real caller/provider context. The loader's
existing no-argument function is cast to the CRT callback type, as in the actual
gameplay startup. No worker entry is executed by a source test.

## Review and comparison scope

Update's existing reviewed extent has334 reachable instructions/1222 code bytes
and6 internal alignment bytes. Linear decoding also sees the single skipped
alignment instruction. Exhaustive operand review finds78 fixed fields, including
all raw/debug input offsets on the same global, function/import calls, cookie,
pattern and float32 constant. The sole direct entry reference is the5-byte
callback. Whole-file raw exterior interior-relative review finds none; the lone
absolute candidate at file5D729 is the overlapping opcode/displacement encoding
of45E329's call462420, not an established pointer to40F2E8.

The recovered callback has one JMP instruction and11 following INT3 bytes; its
preceding bytes belong to Draw's local table, and the next10-byte draw callback
is independent. Complete whole-file exterior interior-pointer/REL32 review finds
no callback candidates. Its address is published by exact registration40EAD0.
Boundary review and indeterminate origin are maintained separately.

Both update units share one47-TU producer with actual lifetime/release/cleanup,
selection, replay input, chain, VM, worker and the new service sources. It retains
the established normal-COFF master precleanup boundary and explicit per-provider
profiles. Only the two selected units are cold-built; the older exact lifetime,
startup and drawing cohorts are not replayed for the new Update member declaration.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-script-viewer \
  --unit script-viewer-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit update-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit script-viewer-update-callback
scripts/repo-python scripts/test-script-viewer-update.py
```

The source-semantic driver uses real selection, repeat, worker Stop/start,
mode selection, name cleanup, chain suspension and pool reset sources. Manager,
actor-creation and OS boundaries are explicit fixtures; only owned CRT-linked
source is executed. Target codegen, protocol evidence and whole-game runtime
must be reported independently once the selected producer and driver finish.

## Directed codegen observations

The first complete selected cold graph produces Update1228/native1228, all78
candidate fields role-bound and493 differing positions. Strict field-layout
comparison rejects it. Callback5/all1 is complete zero-difference with fixed
actual Update binding. The body already naturally reproduces the native EBP
frame,8-byte stack alignment,19Ch locals, captured ESI owner and the state4
resume path; no alignment declaration or invented member was needed.

The three direct current-to-previous stores use owner-relative addresses rather
than the native captured selection pointer. Entry/file displacement lengths add
six bytes before state0, changing real loop alignment and field offsets. The
next directed source uses an ordinary RememberViewerSelection pointer helper
and one typed16-byte position/value overlay within the existing opaque tail.
These physical roles follow native reads/writes without changing the790h layout.
The fresh complete result is recorded below.

The first same-image service contributions are worker56/all2, mode30/all0,
owner suspension30/all0 and reference suspension29/native31/all2. Sizes alone
are observations, not exact acceptance. The reference helper lacks native entry
PUSH ECX/exit POP ECX, the same preservation question already retained for viewer
manager startup. The actual1968-byte emitter provider remains unsourced; adding
an inert slot or fake parameter is not a valid closure.

The native reset324 service's next actual dependency can be followed without
inventing frame alignment: timerC420 is an ordinary StageTimer-style Set(-1)
(current/fraction=-1,previous=-2), whereas contactA30/secondaryA44 use their
existing SceneVmTimer SetFrame(-1) (current/fraction0,previous=-1). The later
435900/78 helper visits eight emitter records ofE4h, addresses owner8310/8314
per record and sends event2 before clearing C418; it is separate from the
unsourced1968-byte emitter refresh. These are follow-up source obligations,
not acceptance inferred from their neighboring owners.

The selection-pointer helper and typed tail restore every native field position
and reduce the full normalized body from493 to36 differences. Complete1228-byte
strict replay now binds all78 fields and rejects only offsets601..639 within
actor-parameter/name evaluation. All enumeration, menu movement, release/start,
resume, tail initialization and frame bytes outside that block agree. Callback
5/all1 remains zero. The remaining counter14 store is scheduled before resolving
program64/subroutine8C, whereas native resolves the name first and stores10000
after pushing the two actual call arguments. The next directed spelling captures
the real selected name before the final counter assignment.

Full same-image worker56/all2 and owner-suspension30/all0 agree. Mode30 has the
opposite branch order (JE/store2 then requested mode versus native JNE/requested
mode then2); its logical complement is the next ordinary source control. The
reference helper29/31 remains rejected, including its missing ECX preservation.
These support observations have no independent exact ledger credit.

## Source protocols

The20-case owned VC9 CRT driver uses sixteen actual source/test translation
units. Six enumeration examples cover invalid first search, full lists with old
name cleanup, a shorter second pass, failed second search, an extra second-pass
item and replacement of the table during a name allocation. Directory attributes
are deliberately returned and Shift-JIS bytes copied unchanged. Rejected/short
searches preserve the native count and A5 pointer tail; fixture cleanup frees only
known allocations and does not run name cleanup on those partial invalid tables.
Close failure is ignored, and the first close observes the old count before the
body's new count publication. The old table is freed before enumeration.

Other cases cover inactive states, both independent movement tests with input
mutation after the first real Move, pressed-only mode selection with/without
runtime flag2000, no-master entry preservation, the released10 confirmation path,
all seven releases, worker Stop/start with null and existing handles, the exact
state4 raw/debug input overlay and100-vs8 resume mask, and captured-pool clearing.
A later reset replaces the files global, master cleanup replaces the pool global,
and the clear observer replaces it again; counters must still clear on the
captured pool. A thread close observer re-enables preview bit2, which must survive
the later worker start and final state2 write.

Only primary update allocation/find/move/input/memset reads, old name frees,
worker OS/thread start and explicit manager/actor services are observation
boundaries. The input accessor returns134 bytes of physical fixture storage for
the two established overlapping views; it does not create another target input
global. Real selection, repeat, mode, worker, suspension, pool reset and name
cleanup execute. Unused lifetime/sound/bomb/selection symbols are explicit failing
fixtures required to link complete existing TUs; no diagnostic anchor is used
in this executable. These bounded source examples are separate from original-game
runtime and malformed-input safety. The final retained source passes all20 cases in the sixteen-source CRT driver.

The explicit capture-name control gives1228/all78/full54, worse than36, and is
discarded. A cached-support diagnostic (primary recompilation/relink only, no
receipt and no exact eligibility) places all parameter initialization in a
shared inline helper; it stays1228/full36. A second diagnostic uses the same
numeric vector-value construction idiom as Draw and gives1244/native1228,
strict size rejection. Both are excluded. The retained source is the ordinary
scalar initialization with selection-pointer and typed-tail ownership; the
final selected cold replay must establish its actual complete result anew.
No stale receipt is refreshed and neither diagnostic can enter matches.csv.

The four new services also have their own three small primary producers:

```bash
scripts/repo-python scripts/build-match-unit.py --unit suspend-script-viewer-owner \
  --unit suspend-script-viewer-references --unit set-next-runtime-mode \
  --unit start-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit suspend-script-viewer-owner
scripts/repo-python scripts/compare-linked-function.py --unit suspend-script-viewer-references
scripts/repo-python scripts/compare-linked-function.py --unit set-next-runtime-mode
scripts/repo-python scripts/compare-linked-function.py --unit start-runtime-worker
```

These independent-input roots retain ordinary signatures and actual worker Stop;
they do not force private registers or add unused ABI arguments. Their complete
cold primary results must be accepted separately from same-image support checks.

The other two direct40EA10 calls occur at4228C8/4229DC within the now-sourced
4227C0 [runtime session update](RUNTIME_SESSION_UPDATE.md). Its actual17-TU cold
context leaves reference suspension29/31/full29 and reset322/324/full264 unchanged;
adding this caller alone does not recover ECX preservation. Other worker-start callers411420/43E8D0/
4466A0 are likewise unsourced. These native callers are recorded rather than
simulated with fictitious ABI arguments or a manually retained stack word.

For the remaining36-byte-difference spawn block, the real CreateSecondaryActor
412990 source already exists but is currently a fixed ordinary stack/RET8 boundary
in this producer. Its actual factory/construction/update graph is the next
available interprocedural source context before any new profile or register
control. Reset436100 now has source and a separate complete comparison;
host41D560 and emitter4385B0 remain unsourced owner obligations. Caller4227C0
now has complete source and its own rejected989/all101/full528 comparison.

## Historical cold results without the actor factory

The retained scalar/selection-pointer/typed-tail source reproduces Update1228
with all78 fields in the final complete cold PE/MAP/PDB primary contribution.
Strict replay rejects exactly36 positions at601..639 in spawn parameter/name
scheduling. Every byte outside that block agrees. Its5-byte callback/all1 is
complete exact. No primary update credit is granted.

Independent cold primary service contexts reproduce owner suspension30/all0,
mode selection30/all0 and worker start56/all2 with zero differences. The native
mode branch order follows the ordinary not-2000-first source. Each complete
boundary/origin review is retained; these three services and the callback enter
the exact ledger separately. Full actual Stop101/all3 also agrees in the worker
producer. The final update image preserves actual name cleanup83/all2 and
Stop101/all3; these support observations add no duplicate credit.

Reference suspension remains29/native31/all2/full29 in its own selected cold
image and fails strict size comparison. Its only normalized instruction-sequence
difference is absent native entry PUSH ECX/exit POP ECX, not inert padding. Source
presence, complete body comparisons, exact service codegen, tests and whole-game
closure remain separate. No compiler-profile change implements these results.

## Actual actor-factory context control

A selected cold79-TU graph added the actual actor factory412990 and its existing
construction/update/support graph to the47-TU update context. The new independent
entry takes a dynamic name, parameters and actor state through the actual factory
probe, while retaining all existing update operations. AngleMath remains normal
COFF, with provider-specific profiles preserved. No private-register declaration,
unused ABI argument or Update source/profile change was introduced.

Full PE/MAP/PDB ownership locates the real factory in its support contribution:
610/native582 bytes, rather than an address anchor. Complete Update remains1228,
all78 decoded fields bind by role, and full diagnostics find304 differing
positions; strict field-layout comparison rejects it. Callback5/all1 still agrees.
Adding this real graph alone does not close the spawn scheduling frontier.

The canonical47-TU update/callback recipes are restored exactly to their prior
checkpoint. Their historical36/zero results remain historical acceptance evidence;
no fresh canonical replay or receipt refresh is claimed. The79-TU graph is retained
separately as `update-script-viewer-with-factory`, output
`build/match-linked/ScriptViewerUpdateWithFactory`. The earlier diagnostic at
the old output path was not used for acceptance.

## Exact Update with the real creator

The actor-relative creator and constructor profiles added for the dispatcher
also restore the viewer's spawn block without changing `ScriptViewerUpdate.cpp`.
A selected cold VC9 build of the factory context yields the complete 1,228-byte
primary PE/MAP/PDB contribution. Strict target replay binds all 78 fields and
reports zero differences. The call displacement at +641 resolves to the
actual `SecondaryActorFactory.cpp` support owner, not an anchor; both name
and parameters are on the stack, with native `RET 8`. The earlier 47-TU
recipe without that factory remains a diagnostic baseline.

The native sole direct entry is the callback's tail jump at 40F650h. Prior
boundary review covers the full extent, including the six alignment bytes,
and original authorship remains indeterminate. Exact Update does not accept
the factory body or prove that all lower services execute in the reconstructed
game. Review the selected owner with:

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-script-viewer-with-factory
scripts/repo-python scripts/compare-linked-function.py --unit update-script-viewer-with-factory
```

The earlier temporary comparison family was removed after recording its
finding. The existing 20-case Update CRT fixture uses an explicit creation
boundary and is separate from the selected cold comparison. The real factory
fixture also remains bounded; neither establishes full game runtime parity.
