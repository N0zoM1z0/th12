# Script extensions and host startup

The later [actual SCPT resource integration](SCRIPT_RESOURCES.md) exercises the
real extension with archive acquisition, ANM caching, recursive virtual loading
and post-I/O master publication. It preserves the focused observations below;
full host callbacks and actor services remain separate packages.

The TH11 ANIM/ECLI extension parser and host/chain setup now have independently
reviewed TH12 source. The full derived constructor, host initialization and pause
helper pass complete comparison. The extension parser retains one private-callee
register difference. Original names, authorship and production TU partition are
indeterminate.

| TH12 entry | Complete extent | Operation | Canonical status |
| --- | ---: | --- | --- |
| `00412C60` | 318 | InitializeSecondaryHost | Exact |
| `00412DA0` | 38 | ConstructSecondaryDerivedProgram | Exact |
| `00412DD0` | 238 | ProcessSecondaryProgramExtension | 238 bytes, one difference |
| `00412EE0` | 35 | PauseSecondaryMasterChains | Exact |

## One complete extension owner

Initial auto-analysis split the virtual method into a 25-byte entry at 00412DD0
and a 213-byte apparent function at 00412DE9. The latter is the first entry's
internal conditional branch; its stack saves and restores depend on that entry's
prologue. Read-only explicit-span review, all local flows, neighboring padding
and the derived vtable binding at 0049FC70 establish one complete 238-byte owner.
There are no external interior references. Eight owned unreachable bytes at
00412E88..00412E8F (short bridge plus identity LEA) remain in the full comparison.
The false second ledger entry was removed. The separately reviewed derived
constructor fills one inventory gap, leaving the candidate denominator unchanged.
No analyzer database or mapped target was modified.

A non-ANIM first magic returns zero without processing further headers. ANIM
(4D494E41h) supplies a DWORD count and consecutive NUL-terminated animation names.
Each name is acquired at slot index+8. After acquisition the current global
master is reloaded and the returned document pointer is published at master
+44 + index*4, including null on failure. A null result appends the native data-
corruption message to the runtime log buffer and returns -1. It uses AppendLog,
not AppendErrorLog, and retains the latter error flag unchanged.

After all animation names, the signed byte distance from the original extension
pointer is rounded forward to a multiple of four. A following ECLI (494C4345h)
header supplies another DWORD count and NUL-terminated script names. Each name
is passed through the program's actual virtual LoadFile slot +8. Return values
are ignored, and processing continues to subsequent names. No alternate first
header, extra count limit, cleanup rollback or new error policy is introduced.
The source preserves header-count reloads, global reloads and actual byte/name
cursor advances.

The full candidate replays all five reviewed fields: AcquireAnimationDocument,
master root, error text, runtime log and AppendLog. Every native byte except
ModRM at offset 49 agrees. Native supplies the acquisition slot in ECX; the
current real acquisition producer chooses EAX. Source declarations remain
ordinary two-argument stdcall. The existing acquisition owner remains a separate
128/124-byte frontier; no register-forcing declaration or extra argument is added
to make this caller pass. Full comparison rejects the extension owner.

The later native-shaped ordinary do/while follow-up cold-preserves this actual
renderer-input extension primary at238/all5/full1. Acquisition now has complete
124-byte/eight-field shape with69 full entry/register differences; BeginLoad
stays450/454/all20/full281. A filename-first trial is discarded. See
[the real gameplay caller and ownership evidence](GAMEPLAY_DOCUMENT_LOADING.md)
before repeating free-function interface permutations.

## Derived construction and host fields

The derived program's observed allocation is 1098h bytes. Its base constructor
zeros the entire base prefix, including its initial base vptr; the empty derived
constructor then installs the actual three-slot table at 0049FC6C. Keeping the
natural inline constructor definitions exposes these operations at the real new
expression. Both public constructor bodies are emitted by the host's production
TU; their recipes bind to that actual primary PDB owner rather than crediting a
support-object contribution. The base constructor still retains its moved-field
frontier; the complete derived constructor is exact.

This host review established the master prefix: update/draw chain pointers +8/+C,
flags +3C and actor animation file +40. Native setup reads that file from the
separate global at 004B43C8, field +4DEBDC. The master root at 004B43DC is the same
storage already bound by SetSecondaryHostFlag03C; it is not a new singleton cell.
Document publication at +44 does not establish a fixed document-array capacity.
Later [lifetime review](MASTER_LIFETIME.md) establishes the master's 7Ch allocation,
timer/program members at +50/+64 and list/tail fields; their original names and
remaining indexed/overlap interpretation stay unknown.

Initialize copies the actor file, constructs and publishes the derived program
at +64, then calls virtual LoadFile with the supplied filename. Its result is
ignored. Two actual 24h-byte chain objects are constructed, with self-linked
nodes and preserved unrelated flag bits. Registration clears bit one and sets
bit zero, binds the master as context, and uses update priority 18 and draw
priority **21** (TH11 used 20). Callback fields bind independently to 00413210
and 00413220. The latter's native body simply returns one; no original callback
implementation is imported by this source group.

The timer at +50 uses an anchor reset rather than SetStageTimer's current-frame
assignment. If flag bit zero is clear, it initializes scale at 004B2ED0 and the
native initial fields, then sets that bit. Final current/fraction are zero and
previous is -1, preserving other flag bits and an already-initialized scale
pointer. Initialize returns zero regardless of LoadFile/registration results
and retains the native unchecked allocation paths.

Pause reads the global master without a null-master guard. Each nonnull chain
gets flags OR 2; null chains are skipped. Setup's registration calls and complete
field accesses independently establish the two chain roles. Its three native
call sites include the 0040EE80 and 004227C0 owner families.

## Evidence and bounded execution

All four full boundaries, native CFGs, callbacks, returns, fields and neighbors
have independent review; origins stay unknown/indeterminate. Host/derived owners
pass cold VC9 `/GL` PE/MAP/PDB primary-TU ownership, current input/tool receipts,
exhaustive linked fields and every byte. Pause passes its complete normal-COFF
extent and sole master-root relocation. All affected historical script/program
owners pass explicit cold replay after moving the real constructor definitions
into their inline headers. No Oracle implementation changed.

```bash
scripts/repo-python scripts/test-script-extension.py
```

The actual parser, host setup, derived/base program, file wrapper, logger, chain
registration and pause sources link with the real VC9 i386 CRT. Explicit service
fixtures supply acquisition results, SCPT resource bytes and callback bodies;
these are not original game implementations or address anchors. Examples cover
misaligned name-tail rounding, sequential script loads despite errors, missing
ANIM, missing ECLI, publication after a global-root change, null-document failure
and log/error-flag behavior. Host examples cover successful/rejected file loading,
real chain links/priorities, both timer initialization paths and nullable pause
nodes. The earlier base-program examples also pass with the inline constructor.
No original game data or diagnostic comparison image is executed. Original-game
dual-runtime validation and portability remain open.

Private spans, split repair, native CFGs, vtable/callback proofs, compiler results
and complete reports are under `.analysis/script-extension/`. Current owner
artifacts are under `build/match-linked/SecondaryProgramExtension`,
`build/match-linked/SecondaryHostInitialization` and `build/match/SecondaryMasterPause.obj`.
