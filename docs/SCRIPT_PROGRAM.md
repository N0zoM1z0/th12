# SCPT program installation and lifecycle

The later [actual SCPT resource integration](SCRIPT_RESOURCES.md) now connects
this family to real archive/ANM acquisition, recursive ANIM/ECLI dispatch and
installed-data reference/stack examples. The focused fixtures and historical
native contexts below remain independent evidence.

Seven independently reviewed TH12 owners now have natural source adapted from
TH11. Program destruction, default extension dispatch, context initialization,
script selection and file loading pass complete native comparison. The complete
installer and base constructor remain specific compiler frontiers. Original
class names, authorship and production translation-unit partition are unknown.

| TH12 entry | Full extent | Source operation | Canonical status |
| --- | ---: | --- | --- |
| `00411F10` | 5 | DefaultSecondaryProgramExtension | Exact |
| `00411F30` | 38 | ConstructSecondaryProgram | 38-byte moved-field frontier |
| `00411F60` | 36 | DestroySecondaryProgram | Exact |
| `00412450` | 95 | LoadSecondaryProgramFile | Exact |
| `004692E0` | 513 | InstallSecondaryProgram | 513-byte moved-field frontier |
| `004695C0` | 28 | InitializeSecondaryContext | Exact |
| `004695E0` | 36 | SelectSecondaryScript | Exact |

## Physical program and lifecycle

The reviewed base program occupies 1098h bytes: virtual pointer +0, file count
+4, subroutine count +8, 32 file pointers +C, subroutine table +8C, unknown storage
+90..+108F and two words at +1090/+1094. The complete constructor's explicit
memset length and field accesses establish this extent. Existing lookup accesses
keep their original +8/+8C offsets. The maintained class supplies only reviewed
base behavior; it does not import interpreter or game-global virtual placeholders.

The constructor first installs the base virtual pointer and zeros the two tail
words, then clears **all 1098h bytes, including the virtual pointer**. Do not move
that store after memset or silently preserve the vptr. A real derived constructor
can subsequently install its own vptr. Bounded tests explicitly verify all base
bytes become zero and use a synthetic derived receiver for extension dispatch.

The base vtable at 0049FC28 contains Install at slot zero and default extension
at +4. The latter's real five-byte owner returns zero and RET4; it is not a guessed
implementation of the derived extension handler. Destruction reinstalls this
base table, conditionally frees the subroutine table and clears +8C. It does not
free input blobs, clear their file slots/count, or delete the program object.
The caller must preserve each input blob for all name/body pointers that refer
to it. Unknown storage acquires no invented ownership.

Constructor, destructor, initialization and selection were initial inventory
gaps. Each complete span was decoded and reviewed read-only, with closed local
flow, neighboring CC padding and no external interior references. No entry
references were identified for these four physical out-of-line owners. Their
roles follow the program vtable, complete storage operations, manager fields and
bound subroutine lookup, without claiming an observed runtime call to them.
The adjacent five-byte indexed getter at 00411F20 remains an uncredited lead;
its lack of caller evidence does not establish a program-class owner.

## Installing SCPT data

Install publishes the input in files[fileCount] before validating the header.
Magic must be SCPT (54504353h) and version at +4 must be one. Either failure clears
that current file cell and returns -1, retaining counts and the previous table.
It does not free the rejected input or add a null-data, bounds or file-limit check.

The header is 24h bytes. Its extension-byte count at +6 precedes an array of
DWORD body offsets; the WORD count at +10 specifies how many offsets follow.
NUL-terminated names follow that array. Subroutine entries are eight-byte
name/body pointer pairs, referring directly to the input name and body bytes.
The installer increments the total count and allocates the full replacement
array without an allocation-failure branch.

With no old table, it consumes all names/offsets in their existing order; it does
not sort a first file. With an old table, it copies the retained prefix, frees
the old allocation, and inserts each new name at the first position whose name
is not less than it under case-sensitive strcmp. Equal names are inserted before
existing equal entries, rather than deduplicated. The native shift starts at the
last slot of the full new allocation, including unpublished slots. That read/
write extent is retained rather than narrowed to the used prefix.

After constructing entries, it increments fileCount and then calls virtual
ProcessExtension at header+24h when extensionBytes is nonzero. The callback sees
the updated file count. Its result is ignored; the installer returns the prior
file index. A synthetic callback returning -7 verifies this distinction in the
owned-source examples. The game-specific extension handler at 00412DD0 now has
separate reviewed [extension source](SCRIPT_EXTENSION.md), retaining one complete-
owner difference; it is not replaced with this fixture or the default base handler.

## File loading and manager selection

The native derived table at 0049FC6C has Install +0, the game extension +4, and
LoadFile at +8 (0049FC74). The computed call at 00412CB9 independently binds that
third method to 00412450. Its declaration must remain virtual: a nonvirtual
candidate recovered a private filename-register contract and 96 bytes, whereas
the real virtual thiscall declaration reproduces the complete 95-byte owner.
The comparison probe qualifies the call to retain this actual implementation.

LoadFile clears the first byte of the shared filename buffer at 004D4F38, appends
the supplied filename through its terminator, calls LoadResourceFile with null
size output and archive mode zero, then qualifies the base Install call. Any
nonnegative installer index becomes zero; a negative result becomes -1. No
resource-null or filename-capacity policy is inserted. The buffer remains an
unsized external storage binding; its complete allocation/data ownership is open.

The producer retains an independent dynamic resource-load arm. Without the real
loader context, its native EAX filename and two stack arguments would be replaced
with a conventional three-stack-argument call. The original and reconstructed
full owner replay all three filename-buffer fields and both callee fields.
The subsequent [host/extension group](SCRIPT_EXTENSION.md) supplies reviewed
extension/constructor source and establishes the derived 1098h allocation.
[Lifetime review](MASTER_LIFETIME.md) now establishes the master allocation and
teardown source; remaining actor implementations stay open.

Initialize stores program at manager +102C, resolves the supplied subroutine,
reloads current at +4, stores its instruction and clears its time. It returns
zero even when lookup returns null. Select resolves from its supplied program
without replacing manager +102C, stores the current instruction/time and returns
one for missing, zero for found. Current is not initialized by either operation.
Their ordinary member declarations recover native ESI manager contracts through
the natural producer and the maintained FindSecondarySubroutine implementation.

## Acceptance, frontiers and bounded execution

Every exact owner has cold pinned VC9 `/GL` PE/MAP/PDB primary-source ownership,
current source/header/tool/producer receipts, exhaustive decoded fields and
zero differences over its entire native extent. Vtable, CRT, filename and callee
bindings are reviewed independently. No Oracle implementation changed. All
affected historical script owners passed explicit cold whole-owner replay after
refining the program's physical header.

The constructor remains 38/38 bytes but moves its vtable field from native +10
to candidate +11, across the final memset-argument push. Install remains 513/513,
but malloc/memcpy/free fields occur at 103/222/228 instead of 104/223/236. Its
allocation arithmetic, redundant old-pointer free guard, local slots and register
schedule also differ. Exhaustive fields reject both owners; no matching-size
credit, slices, padding or field-position waiver are used.

Constructor/destructor definitions now live in natural inline headers so real
startup and teardown can inline their initialization/cleanup. Constructor comparison uses
that actual host primary TU, as established by PE/MAP/PDB ownership; the base
constructor's moved-field rejection remains enforced. Base-destructor comparison
uses the actual destruction primary TU and retains its complete 36-byte acceptance.

```bash
scripts/repo-python scripts/test-script-program.py
```

The actual maintained program and lookup sources link with pinned VC9 i386 and
the real CRT, then execute with synthetic SCPT blobs in TH12's separate runtime
prefix. Examples cover whole-base zeroing, invalid magic/version, rejection with
an existing table, first-file installation, sorted merge with duplicate names,
caller-owned input storage, default/derived extension behavior, and distinct
Initialize/Select results and program retention. They do not run LoadFile or its
game-resource dependencies, original inputs, or address-anchor comparison images.
Original-game dual-runtime validation and portability remain open. Private
reviews, CFGs, vtable bindings, compiler diagnostics and canonical reports are
under `.analysis/script-program/`.
