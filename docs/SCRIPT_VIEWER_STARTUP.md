# Script viewer manager startup

InitializeScriptViewerManagers40ED80/111 and its registered loader facade
40ED70/10 now have complete ordinary source. The2C4h physical projection covers
state30, script-name pointers34 and two adjacent D8h MenuSelectionView objects
at114/1EC. It is a prefix of the790h allocation observed at40EDF0, not a new
complete allocation declaration or a claim about the original nominal class.

Native constructor40EA30 independently initializes both selectors: current114/
1EC, count11C/1F4, depth1A0/278, wrap1E4/2BC and exclusion count1E8/2C0. It then
constructs VM2C8 and clears the entire790h owner before flag2/publication4B43D0.
These offsets support using the existing complete selection type. That parent
constructor, registration40EAD0 and the790h lifetime remain separate source work.

## Required order and reads

Startup captures the actual4B43D0 viewer pointer before any factory. Its calls
then have this exact order:

1. `CreateSessionReferences` at `0x00436410`.
2. `CreateSessionActorFiles` at `0x004097F0`.
3. `CreateSessionOwner43c4` at `0x00406B20`.
4. `CreateSessionRetainedPool` at `0x00425B10`.
5. `CreateActorInstructionPopups` at `0x0043DD50`.
6. `CreateSecondaryMaster` at `0x004130E0`, using captured viewer34's name table
   and the freshly read file-selection current114.
7. `CreateSessionHost` at `0x0041DF40`.

No returned factory pointer is inspected or retained. Failure reporting belongs
to those owners; startup adds no invented early return, rollback or RAII cleanup.
The filename must be read after the first five calls, since those calls can
change the captured viewer's table/index. Replacing the viewer global does not
redirect the captured object's remaining operations.

After the last factory, startup freshly reads secondary master4B43DC, its
program64 and subroutineCount8. It stores that signed count at captured viewer
1F4, invokes the actual MoveMenuSelection464970 on1EC with1 then-1, sets state30
to1 and returns0. The moves are observable even though their results are unused:
for example, with nonwrapping count5/current4 they leave current3. Do not replace
them with no work or a presumed identity round trip.

The loader facade calls startup, ignores its result and returns0. Native40F195
stores this facade pointer for the actual worker-start464CB0 operation. The
logical facade has no arguments and RET; the existing native worker bridge is
the separate thread-boundary conversion, not a reason to invent a RET4 here.

TH10 ScriptViewer::InitializeManagers and ScriptViewerLoadThread have the same
factory sequence and selection-normalization pattern. They corroborate the
subsystem interpretation; TH12 retains its own790h layout, field offsets,
providers and VC9 context. They do not establish original authorship or TU flags.

## Complete native review and comparison

The maintained startup boundary review covers32 instructions/111 code bytes,
with no alignment, unknown bytes or established external interior entries. Its
only direct caller is40ED71 in the loader facade. The loader is an independently
recovered inventory gap: five instructions/10 bytes, two preceding and six
following INT3 bytes, sole raw pointer field40F195, and no raw full-file interior
pointer or REL32 entry candidate. Origin remains separately indeterminate.

Startup's exhaustive11-field manifest consists of both globals and all nine
calls, including the two distinct menu moves. The facade has its one fixed call
field. The two units share a single primary source/image and the actual loader
facade is the entry. A selected cold producer includes all seven actual factory
graphs and the actual menu selection/joystick graph, with existing diagnostic
ownership/registration contexts. It retains the established/EHs source profiles
for reference construction, actor files, retained pool, host and lower cleanup;
the startup TU uses/EHsc. Original partition, flags and link order remain open.
External boundaries remain typed anchors; this image must never be executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-script-viewer-managers \
  --unit load-script-viewer-managers
scripts/repo-python scripts/compare-linked-function.py --unit initialize-script-viewer-managers
scripts/repo-python scripts/compare-linked-function.py --unit load-script-viewer-managers
scripts/repo-python scripts/test-script-viewer-startup.py
```

These are new selected caller units, not replay requests for all historical
factory/helper units. Their same-image callees can be inspected diagnostically
without changing canonical acceptance for those independent owners.

## Current complete cold result and retained controls

Startup109/native111, all11 candidate/native linked fields, full102 differing/
missing positions including two missing bytes. Loader8/native10, all1 field,
full8 including two missing bytes. Both strict whole-size guards reject them;
neither enters matches.csv. Full instruction-sequence comparison after exhaustive
address-role binding finds only the native entry PUSH ECX and exit POP ECX absent
from each candidate. No native operation is omitted from the remaining sequence.
The native pair also restores incoming ECX; it must not be dismissed as inert
padding. Required preservation and the frame/context cause remain open. Do not
add inert locals, volatile, assembly padding or fake register arguments.

Native linked-field review must include the two absolute MEM globals at startup
4/58, in addition to the nine call fields. A native decoding pass without a
symbol table omits these BSS destinations; explicit canonical operand review
supplies their fixed4B43D0/4B43DC bindings. Candidate decoding is exhaustive.

Three bounded diagnostic relinks grant no acceptance credit and retain no source
or profile changes. Removing only seven independent factory probe callers leaves
the startup/loader and reference initializer/factory metrics unchanged. Passing
the real loader address through _beginthreadex, using the existing explicit
thread-boundary conversion, also leaves them unchanged. A TH10-style ordinary
member initializer with its actual global receiver caller produces identical
complete normalized startup/loader code to the maintained free-function form.
Do not repeat these context/type switches alone as an exact solution.

The same cold image retains reference initializer1568/1557/all43/full1502 and
factory150/151/all7/full122. Adding their real startup caller is useful source
closure but does not remove their prior receiver/frame differences. The complete
43c4 factory105/all7, secondary-master factory97/all6 and host factory150/all7
are zero-difference support contributions; this grants no secondary canonical
credit. Menu movement121/all0/full40 is unchanged. Retained-pool creation199/
198/all11/full49 and popup creation120/117/all7/full28 differ from their selected
canonical contexts; their historical accepted-source ledger entries remain.
Actor-file creation still calls its out-of-line constructor where native inlines
it; that nonnative call is absent from its native field manifest, so this
diagnostic does not claim exhaustive normalization of that factory.

## Bounded source protocols

The CRT driver uses actual startup/facade and MenuSelection source. Seven factory
boundaries are explicit fixtures. Header-constructed master/program objects
supply real field layouts; virtual script loading is never invoked. This is
owned PE32 code linked with the real CRT in TH12's separate runtime prefix.

Six normal cases exercise direct and loader entry, nullable ignored factory
returns, viewer-global replacement after capture, mutation of both filename
table/index before use, master/program replacement in the last factory, zero/
negative counts, upper clamping, wrap and exclusions. Three exception cases at
factories3/6/7 verify propagation and the absence of invented startup rollback,
menu writes or state completion after a throw. These checks describe source
protocols across explicit boundaries, not successful original-game startup after
a real dependency failure or original-game runtime equivalence. All nine cases
pass in the current three-source VC9 real-CRT driver.

## Next complete owner

The now-exact [name and parent cleanup](SCRIPT_VIEWER_LIFETIME.md), existing
worker layout and adjacent constructor give a concrete
790h lifetime outline: chains8/C, worker10, state30, names34/count38, selectors
3C/114/1EC, VM2C8 and final flags78C. VM generated storage is owner740. Native
40EBA0/462 clears names through40E850/83, removes both chains with fresh manager/
flag reads, and deletes captured owners in host/references/actor-files/master/
43c4/retained-pool/popups order. The VM generated-storage pointer740 is captured
before clearing the viewer global; its conditional release and pointer clear
follow, then worker10 stops. Its EH/member closure must be reviewed separately.
Native40E850 reloads the name table and signed count while freeing each nonnull
entry, then conditionally frees the reloaded table and clears its pointer. The
final unconditional pointer clear duplicates that store. Keep these reads and
captured-vs-fresh ownership distinctions when sourcing this next lifetime.
