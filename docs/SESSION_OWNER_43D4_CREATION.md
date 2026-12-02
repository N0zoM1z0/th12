# Session43D4 resource owner initialization and creation

Outer startup421CD0 requires40FB00/95 to create the owner rooted at4B43D4.
The complete40F940/238 initializer, actual factory and two registered callbacks
now have ordinary source in SessionOwner43d4Initialization.cpp. The existing
193-byte cleanup remains in SessionLowerCleanup.cpp and is a real provider.
Source presence, reviewed boundaries, indeterminate origins, codegen acceptance
and native product closure remain separate gates.

| Owner | Native extent | Instructions | Required linked fields |
| --- | --- | --- | --- |
|InitializeSessionOwner43d4 |40F940..40FA2D /238 |81 |11 |
|CreateSessionOwner43d4 |40FB00..40FB5E /95 |38 |5 |
|SessionOwner43d4UpdateCallback |40FBC0..40FBC5 /6 |2 |0 |
|SessionOwner43d4DrawCallback |40FBD0..40FBD5 /6 |2 |0 |

## Physical ownership and publication

The native factory allocates24h and initializes all nine DWORDs, sets state
flags0 mask2h and publishes g_SessionOwner43d4 before initialization. The new
complete asserted view names update/draw chains08/0C and file10. Its remaining
storage is physical allocation data: the existing retained-effect creator
40FBE0 treats18/1C/20 as a three-field list-head prefix. The16 bytes from14 are
kept opaque in this view; they are not padding added to reproduce a frame.
No virtual table or nominal original class has been inferred.

The initializer captures its stack receiver and calls actual
AcquireAnimationDocument45FE60 for slot6 and `bullet.anm`. The cached-document
path is meaningful because gameplay-document loading already acquires that
slot. The returned pointer is stored at10 before testing it. A null result
appends the distinct49F8B8 screen-configuration error through ordinary AppendLog
464220, then returns-1. It does not use AppendErrorLog, set the error flag,
register chains, restore the previous file or roll back the singleton.
The filename and error string remain independently bound external data owners.

Success constructs two ordinary24h chain elements. Constructor mask1h clearing,
callback/auxiliary initialization and intrusive links retain the established
pattern. Configuration installs callback/context and writes flags
(flags&~2)|1. Update registration uses priority24, draw uses33. Each corresponding
owner pointer is published only after registration returns; return statuses
are ignored. The other owner bytes are retained when initializing an existing
object. Allocation or resource exceptions propagate with completed prefixes.

The factory calls this actual initializer, returns its captured owner on zero,
and deletes it on every nonzero result before returning null. The inline source
destructor delegates to the existing actual DestroySessionOwner43d4. That body
captures the **current** renderer, marks matching file animations, removes both
chains and clears the singleton unconditionally. A replacement singleton is not
restored. A startup exception after construction has no new local owner cleanup.
Do not add guards for native null-allocation paths or invent rollback behavior.

## Callback and origin review

The actual initializer instructions40F9B5/40FA0A publish the two callback
addresses through fields40F9B8/40FA0D. Target-attested read-only spans plus
independent straight-line CFGs cover each two-instruction/six-byte extent.
Ten preceding and ten following INT3 bytes separate each callback. Whole-PE
raw pointer/interior and fixed REL32 scans find only those two entry fields;
12 canonical neighboring functions/552 instructions find no external interior
control. The mapped target and analyzer project are unchanged.

Each callback is actually constant-one with plain RET. The framework supplies
the ordinary fastcall context in ECX, which these bodies ignore. These are the
complete observed owners rather than substitute implementations of unknown
handlers. Both native addresses are distinct and both source addresses escape
through real chain registration. Adjacent similar6-byte bodies remain separate
unreviewed obligations and receive no credit here. No original symbol/archive
establishes authorship, nominal declaration or production TU partition.

## Compiler contexts and controls

All four scopes share a33-TU primary PE/MAP/PDB producer. It contains actual
animation-document acquisition/resource/ANM/texture providers, ordinary/error
logging, registration/removal, file-animation marking and the established
shared cleanup implementation. Independent registration calls use the existing
ChainRegistrationProbe with real unknown elements/priorities. These preserve
the shared registration interface; all inputs have actual consumers.

An initial32-TU context had only the two constant registration priorities. LTCG
elided the priority parameters, hoisted constructor mask-2 into EBX and emitted
231 bytes versus238, with all11 fields bound and168 differing/missing bytes.
Keeping independent priorities restores the238-byte extent and native registration
inputs. The initial helper still stored flags before callback/context, retaining
29 full normalized differences and shifted callback fields. The maintained
helper expresses callback/context configuration before the flag write, following
the native store order. No ABI declaration, register directive, inert local,
return or target-byte payload was introduced to close those controls.

Final selected complete comparisons are recorded below and in the ledgers.
Equal sizes and excluded controls grant no acceptance. Required native callee
and data destinations remain fixed; support functions receive no new credit.
Never execute the diagnostic address-anchor image as a game.

| Complete primary owner | Candidate / native | Fields | Differences | Acceptance |
| --- | --- | --- | --- | --- |
|Initializer |238 /238 |11 |0 | Cold exact |
|Factory |95 /95 |5 |0 | Cold exact |
|Update callback |6 /6 |0 |0 | Cold exact |
|Draw callback |6 /6 |0 |0 | Cold exact |

## Runtime scope

The seven-TU real-CRT runner contains actual initialization/factory, shared
cleanup, file-animation invalidation, both chain operations and ordinary logger.
All39 cases pass with /OPT:NOICF.
Only resource acquisition is an active observation boundary. Fail-fast link
boundaries for unrelated methods in the shared cleanup TU must never execute.
No diagnostic anchors or game files are used by the runner.

It checks the full24h owner and allocated chain records, both manager/prior-node
graphs, complete log bytes and both renderer/VM storages. Examples cover existing
and allocated receivers, both critical-section paths, cached-file success,
resource failure/full log/throwing resource, singleton/renderer/manager replacement,
all relevant allocation failures, captured receiver and partial publication,
real failure deletion and later real teardown. Error flag retention is checked.
These source examples are separate from original-game runtime and native product
closure; renderer backing uses bounded synthetic storage.

The default runtime linker folded the two equal callback bodies under ICF. A
distinct-address assertion caught that mismatch. The runner now uses
/OPT:NOICF, matching the selected native producer's independent owner identity,
and verifies each actual callback result through the framework type. It does not
infer the original whole-product link flags from this local observation.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit create-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit session-owner-43d4-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-owner-43d4-draw-callback
scripts/repo-python scripts/test-session-owner-43d4.py
```

Build the shared producer once and compare its four complete owners. Do not
replay historical lower-cleanup or resource cohorts solely because headers are
shared. The [outer-startup review](RUNTIME_SESSION_START_REVIEW.md) retains the
remaining44F4/4534 creation families and reference initialization obligations.
