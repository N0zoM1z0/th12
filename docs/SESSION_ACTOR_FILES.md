# Session actor-file ownership

The complete cleanup at `4096D0` owns two chains, an animation-file reference and
an array of 2001 records. Factory `4097F0` proves a `4DEBE0` allocation. Records
start at `64`, have stride `9F8`, and end at file pointer `4DEBDC`. Original
nominal declarations, authorship, production TU partition and link order remain
unknown. Boundaries and origin are reviewed separately from exact codegen.

| Complete owner | Native bytes | Candidate bytes | Native fields | Result |
| --- | ---: | ---: | ---: | --- |
| Parent constructor `409470` | 54 | 54 | 5 | Exact |
| Record constructor `4094B0` | 59 | 59 | 1 | Exact in subsequent host context |
| Record destructor `4094F0` | 34 | 34 | 1 | Exact |
| Startup `409530` | 248 | 248 | 11 | Exact in host context |
| Reset `409630` | 62 | 62 | 4 | Exact |
| Parent destructor `4096D0` | 287 | 287 | 26 | Exact |
| Factory `4097F0` | 199 | 153 | 11 | Complete-size rejection |
| Global release `4098E0` | 28 | 28 | 3 | Exact |

The original producer has five target-bound cold primary PE/MAP/PDB owners
matching completely, with465 bytes and all39 linked fields. The subsequent
[retained-pool VM-context work](SESSION_RETAINED_POOL.md) recovers the complete
59-byte record constructor and its call field using actual host construction's
VM address use. The old61-byte context retains the private ESI/ECX difference
and receives no exact credit. Startup is now complete cold exact248/all11 in
that host context. The real acquisition renderer member restores the native
slot protocol. Correct plain AppendLog211/464220 replaces the wrongly attributed207-byte error logger;
the actual native failure path does not set hasError. Source and fixed binding
are corrected together. The accepted59-byte record constructor remains exact
in the same new cold family. See
[receiver and callee evidence](ANIMATION_ACQUISITION_OWNER.md).

The factory calls its separately emitted54-byte constructor where native
inlines that construction; its current153-byte candidate has seven fields, including generated EH lowering.
The factory receives no exact credit. The original lifetime context also now
passes startup248/all11/full0; the host graph remains its selected canonical
recipe. All affected previously accepted primary owners pass their complete
cold comparisons: parent constructor54, record destructor34, reset62, destructor
287, release28 and the host-context record constructor59.

Each record contains an actual VM at `8`, two timers at `4E4/4F8`, thirteen
timer partitions at `700` with stride `34`, and a timer at `9D8`.
Constructor `4094B0` constructs the VM and clears the sixteen timer initialization
bits. Destructor `4094F0` is the inlined automatic VM cleanup of generated storage
at record `480` (`8 + 478`), including its unconditional pointer clear. Genuine
C++ members supply these lifetimes; there is no separately invented allocation.
The thirteen partitions place the timer first and leave the remaining32 bytes
opaque. An existing tween type would place its timer later and write `728`
instead of native `710`; complete native comparison exposed that incorrect
initial interpretation before acceptance.

The parent constructor automatically constructs the record array, then clears
the complete allocation and publishes `4B43C8`. Thus VM default sprite IDs and
timer fields are overwritten as in the native factory. The standalone54-byte
constructor was absent from the initial Ghidra inventory. An explicit read-only
span review at409470..4094A5 establishes all15 reachable instructions, returned
extent, CC neighbors and zero external interior entries. Its full cold match
adds a reviewed candidate without mutating the analyzer project or refreshing
the historical inventory.

Startup `409530` acquires slot6 `bullet.anm`. This establishes projectile asset
use without recovering the original class name or usable record capacity.
Failure appends the observed message through the plain logger without an
error-flag write and returns -1; success points `10` at the first record, sets
the last record's word `532` to5 and registers update21/draw31. Reset `409630` captures the current owner,
marks its file's VMs, then raw-clears all records without running their destructors,
restores the first-record pointer and sets the last word to5 again.

Cleanup captures the chain manager independently for each removal. Lock flags
are read independently before entry and after removal. File marking reads the
renderer and owner's file after both removals. The global is cleared before
automatic array destruction runs from record2000 down to record0. A later global
published during a member free therefore survives. Global release `4098E0`
captures and deletes its original owner without a final singleton clear.
Slot6 document release is a separate owner at `4096A0`; this cleanup marks file
users and leaves that document allocation to the separate path.

The dedicated VC9 i386 real-CRT driver checks dirty-storage record construction,
native timer offsets, overwritten parent defaults, startup failure/success,
priorities and raw reset. Its2001 generated-buffer frees run in reverse order;
a replacement in the next record is consumed, a replacement during its own
free is overwritten by the unconditional clear, and a late singleton survives
global release. The chain hook changes manager, draw field, renderer, file and
lock flags, checking the native independent reads. Acquisition, logging,
unimplemented callbacks, Win32 and allocator hooks remain explicit fixtures.
The actual-session driver now creates this owner during nested replay deletion
and verifies its later cleanup through the real parent and VM destructors.
Both source drivers pass; neither establishes original-game equivalence.

Actual session, dispatcher and outer producers are cold-rebuilt with this new
destructor. Their full primary owners remain1139/1135,138/141 and439/431,
respectively, with all116/16/35 candidate fields source-bound. They remain
nonexact. Earlier independent exact-owner contexts keep their controlled
dependency boundaries; source additions do not silently enlarge those contexts.
Independent continue26 and sound-stop77 retain full zero-difference comparisons
after their affected cold rebuild; overlay remains83/88. Lightweight CI,
generated-progress and diff checks pass. The final receipt audit finds every
configured family current, with none missing or stale. Passing CRT logs,
complete frozen comparisons and current comparison families are retained;
reproducible CRT executables are pruned. No obsolete support objects remained
after the final family audit.

Current target-attested local Ghidra review, complete native decoding, cold
comparisons and candidate field inventories are retained under
`.analysis/session-actor-files/`. The address-anchor PE is never executed.
Source/CRT fixtures, full exact-codegen acceptance, original nominal attribution
and whole native product/runtime closure remain separate claims.

A bounded read-only follow-up of retained-pool cleanup425A00/270 identifies
2664 records at14 with stride9D8. Their product666FC0 equals the session's
retention clear exactly. Record destructor425900/63 frees/clears92C then478,
consistent with consecutive actual VM members at4B4 and0. The pool clears4B44F0
before automatic reverse array destruction. This is a concrete next owner,
without additional source or exact credit in this checkpoint.
