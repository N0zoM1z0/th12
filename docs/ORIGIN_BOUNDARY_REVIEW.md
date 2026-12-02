# Origin and boundary inventory review

Focused43D4 initializer follow-up (2026-12-02): actual fields40F9B8/40FA0D
publish previously omitted40FBC0..40FBC5 and40FBD0..40FBD5 callbacks. Attested
read-only spans and independent straight-line CFGs cover two instructions/six
bytes each, between ten preceding/ten following INT3 bytes. Whole-PE pointer/
interior and fixed REL32 scans plus12 canonical neighbors/552 instructions
find no external interior entry. Separate reviewed boundaries and indeterminate
origins are added without attributing original authorship. Source and complete
cold acceptance are separate in [the creation package](SESSION_OWNER_43D4_CREATION.md).

Focused outer-session-start follow-up (2026-12-02): actual startup draw-chain
field422067 reaches the previously omitted422BE0..422C0A callback. Target-attested
read-only span and independent recursive CFG cover10 instructions/43 bytes,
with6 preceding/five following INT3 bytes. Whole-PE pointer/interior and fixed
REL32 scans and31 canonical neighboring functions/1700 instructions find no
external interior entry. A separate reviewed boundary and indeterminate-origin
row are added; original authorship remains unestablished. Source and complete
cold acceptance are separate in [the startup dependency package](SESSION_START_DEPENDENCIES.md).

Focused replay-startup follow-up (2026-12-02): actual startup pointer fields
43B132/43B3AF and43B18A/43B407 reach the previously omitted43C530..43C56A and
43C570..43C589 callbacks. Target-attested read-only spans and independent
recursive CFGs cover18 instructions/59 bytes and8 instructions/26 bytes, with
no alignment or external interior references. Adjacent INT3 separation,
full-PE pointer/fixed-control scans and bounded canonical neighbor controls
retain those boundaries; original authorship remains indeterminate. Separate
reviewed boundary and origin rows are added. Complete source/exact acceptance,
including the already-reviewed43BB20/188 drawing owner, is retained separately
in [the presentation package](REPLAY_PRESENTATION.md).

Focused ASCII draw follow-up (2026-12-01): actual initialization pointer fields
40115C/4011B1 reach the previously omitted4014D0..4014D8 and4014E0..4014E6
callbacks. Attested read-only spans and independent canonical straight-line CFGs
cover four instructions/nine bytes and three instructions/seven bytes. Neighboring
INT3 bytes, full-PE interior-pointer/fixed-control and canonical neighbor-control
review find no external interior entry. Separate reviewed boundaries and
indeterminate origins are added. The unaligned rdata4A977D entry-value pattern
is not established as a pointer. See [callback contracts](ASCII_DRAW_CALLBACKS.md)
for separate complete cold source/exact acceptance.

Focused gameplay-loader follow-up (2026-12-01): the actual worker pointer fields
42EBD3/42EBDC reach the previously omitted42E9B0..42EB03 entry. Target-attested
read-only explicit-span review and independent canonical recursive CFG cover
97 instructions/340 bytes and two RETs. Five preceding/twelve following INT3
bytes, full-PE pointer and fixed-control scans, and neighboring canonical control
review find no external interior entry. A reviewed boundary and indeterminate
origin are added separately, without source mapping or exact acceptance. See
[the complete loader contract](GAMEPLAY_DOCUMENT_LOADING.md).

Focused sound follow-up (2026-12-01): StartSoundManager's callback pointer at
452FF4/field452FF5 reaches the previously untracked4530E0..453118 worker.
Target-attested read-only span review and independent canonical recursive CFG
cover14 instructions/57 code bytes, both loop edges and plain RET. Three
preceding/seven following INT3 bytes separate it from StopSoundManager and
SetupSoundManager. Incoming reference/control/pointer review found no external
interior entry. A separate reviewed boundary and indeterminate origin are
added; source and exact comparison are recorded separately in
[the worker contract](SOUND_MANAGER_THREAD.md). Its ignored thread argument
and lack of a return status must not be replaced with invented ABI formals.

Focused follow-up (2026-11-28): the actor-ending producer revealed the previously
untracked eight-byte callback 44A890..44A897. Its complete straight-line CFG, adjacent
INT3 separation, actor+103C immediate-pointer binding and absence of fixed
external interior references now have separate reviewed boundary/indeterminate
origin records. See [the callback dependency review](ACTOR_DROPS.md). No source
mapping or exact row follows from this inventory addition. The original review
below remains a historical record of its cohort.

Focused shot follow-up (2026-11-28): create-callback table 4AEDF4 reaches the
previously untracked 43A470..43A47A. Its four instructions/eleven bytes clear shot
tracking pointer+54 and serial+64, then return0/RET4. Target-attested read-only
span review, canonical control/pointer scans and two preceding/five following
INT3 bytes support the complete boundary without an external interior entry.
A separate reviewed boundary and indeterminate origin are added, without source
or exact acceptance. See [the concrete callback group](ACTOR_CROSS_SYSTEM.md).

This review closes the pending review states in the current candidate inventory.
[Generated progress](PROGRESS.md) remains the authority for totals. Completion
means each tracked candidate received a boundary decision and an origin decision;
`indeterminate` is an explicit origin decision, not a finding of authorship.
Neither the candidate inventory nor the native product is closed.

No maintained source, source mapping, exact unit, compiler recipe or accepted
comparison was changed. All previously reviewed records were preserved verbatim.
The target was the original Japanese 1.00b image declared in `config/target.toml`.
`verify-target.py` and `verify-toolchain.py --check` passed before target analysis.
Ghidra 12.1.3/JDK identity checks and the complete mapped `.text` hash passed
before each read-only analyzer export. The existing project was neither
reanalyzed nor edited. No REA, remote analyzer or delegated agent was used.

## Method and limits

The repository-local `ghidra.py` frontend exported the existing function ranges,
instructions, flow hypotheses, executable data, references, call sites and string
contexts. A private read-only post-script obtained all instruction and incoming
reference records without the bounded query operation's disassembly truncation.
Independent Capstone 5.0.6 decoding used bytes directly from the verified PE.
Only the pending rows were eligible for a ledger update.

For closed code spans, recursive traversal checked every reachable instruction,
local branch destination, terminal return or fixed external tail. Byte accounting
separated code from skipped alignment. Incoming references were checked across
the entire candidate, and adjacent instruction boundaries/bytes were inspected.
Forward jumps embedded in unreachable NOP/LEA fill were classified as alignment,
not as additional logical functions. Unexplained bytes, computed branches,
nonreturn hypotheses, external interior references and decoder disagreements
were removed from this simple cohort and reviewed separately.

For switches, the native guard and index construction determined the table size.
Every raw pointer destination was checked against the decoded CFG, including
repeated destinations. For two-stage switches, every byte in the bounded map was
checked against the pointer-table range. Complete tables and maps now belong to
the recorded extent, together with intervening alignment. No table bytes were
linear-disassembled as code. The updated switch spans have no external interior
references; fixed external tails retain their actual target addresses.

For VC9 provenance, the existing `scan-library-code.py` scanner compared complete
code-section fingerprints from the pinned `libcmt.lib` and `libcpmt.lib`, masking
COFF relocation fields and checking the available placed REL32 callees. The
review also inspected normal-COFF local labels and independently decoded native
instruction boundaries, exception blocks and shared continuations. A primary
section omitted by a short analyzer body was included when a single archive
owner and native bytes established the whole section. Local funclet rows remain
nested excluded candidates. The library row notes retain the archive, member,
section placement/size and candidate symbol rather than inventing source names.

These fingerprints establish library-family attribution at **medium confidence**,
not exact codegen, a unique archive member, or a complete relocation proof.
Identical COMDATs and aliases can name several members or symbols. In particular,
the two copy bodies fingerprint both `memcpy` and `memmove`; identical exception
constructors and string-error helpers also have ambiguous symbol/member names.
Some archive callees use other native COMDAT variants: the fingerprint scanner's
placed-symbol list is not an exhaustive binding authority. No such diagnostic
was added to `matches.csv`, and no library binary/source was committed.

For a reviewed exclusion, the candidate can be an internal assembler label,
funclet, alternate entry or shared exit rather than an independent callable
function. The ledger records that physical classification. Nested spans can
overlap; summing their byte sizes would double-count code. An exact unit would
still require a fresh full owner/binding review and its own complete cold
comparison. Review completion grants no exact or source-presence credit.

Candidates without sufficiently specific provenance retain `origin=unknown`,
`disposition=indeterminate`, and an individual native-structure reason. Neither a
failed library fingerprint, address order, game-like behavior, source similarity
nor a reviewed boundary is used as proof of an original author. The existing
confirmed-authored decisions remain unchanged.

PE import descriptors, OriginalFirstThunk entries, IAT slots and names/ordinals
independently identify the import thunks below. DLL-ordinal names were retained
as ordinals rather than guessed from another installation's export table.

## Specific corrections and exceptions

- `493290` previously extended through `493EB8`, absorbing unrelated owners.
  The reviewed `_floor`/`_floor_pentium4` section ends at `4933B0`; conditional
  fallback `493DE4` is a separate, noncontiguous dependency. The latter remains
  an inventory-closure lead, not a reason to own the intervening code.
- `493A48` is the local `start` label in `_cos_.obj`, ending at `493AD8`.
  The old `49570A` min/max end came from a distant shared exit. Transfers to
  `4956FE` and `49570B` remain external dependencies. Adjacent default-entry
  prefixes `4936FF`, `49390F`, `493A3F` call returning `__fload_withFB` at
  `4956A5`, then continue into their following assembler blocks. They are
  explicitly excluded fragments, not nine-byte complete math functions.
- `472EE0` is an interior exit of the `472DC9` CRT owner, entered by fallthrough
  from `472EDF` as well as other local paths. `493F83` is a seven-byte prefix
  continuing into `493F8A`. Neither is promoted to independent ownership.
- `48C994 -> 48C9A8` and `495600 -> 495620` share tails inside neighboring
  `48C99D` and `495617` candidates. Both incoming transfers are retained in the
  boundary notes instead of asserting no interior entry.
- `41CC80` has a spurious analyzer DATA reference `41A572 -> 41CD41`.
  The actual MOVZX at `41A572` reads the bounded byte map `41A644..41A675`.
  `41CD41` lies inside `MOV EAX,1`, not at a callable entry. The raw addressing
  operand disproves this particular data-reference hypothesis; the database
  reference was not deleted.
- The analyzer's missing call fallthrough is not generally a nonreturn proof.
  In particular, invalid-parameter dispatch can tail to an installed handler,
  and the assembler floating-point load helper returns into its caller's next
  block. Native continuations were decoded independently. Actual throw entries
  `44F027`/`44F0A0` terminate with CRT `__CxxThrowException@8` at `46FF8F`;
  their following CC fill was not replaced with an invented return.
- Capstone separates `WAIT` and `FNSTCW`/`FNSTSW`; Ghidra combines the same
  bytes as `FSTCW`/`FSTSW`. Each disagreement in the affected floating-point
  candidates was reconciled by total instruction length and the second opcode.
  It is not a target-byte or ownership mismatch.
- `491A0C`, `491A13`, `491A1A` are complete seven-byte stack-transfer stubs:
  pop EAX, pop ECX, exchange EAX with the stack top, jump EAX. The destination
  is supplied at runtime. Their physical boundaries are reviewed, while their
  precise origin remains indeterminate.

The two 869-byte copy bodies each account for 247 instructions/711 code bytes,
120 bytes in six interleaved address tables and 38 alignment bytes. All sixteen
computed branches were checked. Misalignment indexes range over 1..3, the
short-count path uses -4..-1, and the backward dword path uses -7..0. Those
negative indexes select earlier table entries, not code outside the owner.
The large-copy tail stays fixed at `48C4E8`. This is structural/library review,
not an exact acceptance claim.

## Reviewed switch ownership

Ends are inclusive. Code counts exclude alignment, pointer tables and byte maps.
The table column gives `base × entries`; byte maps give `base + length`.

| Entry | Reviewed end | Code bytes | Alignment bytes | Pointer tables | Byte maps |
| --- | --- | ---: | ---: | --- | --- |
| `004018F0` | `00402027` | 1787 | 1 | `00401FEC × 5`; `00402000 × 4`; `00402010 × 6` | — |
| `00406BF0` | `00406CDF` | 216 | 0 | `00406CC8 × 6` | — |
| `00406DE0` | `00406E53` | 90 | 2 | `00406E3C × 6` | — |
| `0040A250` | `0040AA5F` | 1999 | 9 | `0040AA28 × 9`; `0040AA4C × 5` | — |
| `0040AA60` | `0040B5D3` | 2798 | 2 | `0040B550 × 5`; `0040B5A4 × 6`; `0040B5BC × 6` | `0040B564 + 64` |
| `0040E060` | `0040E5D7` | 1359 | 13 | `0040E5BC × 7` | — |
| `0040F350` | `0040F64F` | 749 | 3 | `0040F640 × 4` | — |
| `00411420` | `00411A9F` | 1592 | 0 | `00411A58 × 18` | — |
| `00412990` | `00412BD5` | 504 | 0 | `00412B88 × 5` | `00412B9C + 58` |
| `004154D0` | `00419A1B` | 16758 | 14 | `00419654 × 143`; `004199F4 × 5`; `00419A08 × 5` | `00419890 + 356` |
| `00419A20` | `00419EEF` | 946 | 2 | `00419DD4 × 71` | — |
| `00419EF0` | `00419FFD` | 173 | 3 | `00419FA0 × 12` | `00419FD0 + 46` |
| `0041A000` | `0041A553` | 1079 | 1 | `0041A438 × 71` | — |
| `0041A560` | `0041A675` | 176 | 0 | `0041A610 × 13` | `0041A644 + 50` |
| `0041B1C0` | `0041B48F` | 680 | 0 | `0041B468 × 5`; `0041B47C × 5` | — |
| `0041E020` | `0041EFA7` | 3899 | 49 | `0041EF8C × 7` | — |
| `0041FCC0` | `00420E33` | 4297 | 11 | `00420D94 × 28`; `00420E04 × 7`; `00420E20 × 5` | — |
| `00425C20` | `00426FEF` | 4955 | 1 | `00426F7C × 18`; `00426FC4 × 6`; `00426FDC × 5` | — |
| `004271C0` | `00427227` | 83 | 1 | `00427214 × 5` | — |
| `00428B00` | `00429143` | 1568 | 0 | `00429120 × 5` | `00429134 + 16` |
| `0042ADA0` | `0042B0F3` | 836 | 0 | `0042B0E4 × 4` | — |
| `0042D030` | `0042D6DF` | 1659 | 1 | `0042D6AC × 5` | `0042D6C0 + 32` |
| `004311E0` | `004314C2` | 636 | 0 | `0043145C × 18`; `004314A4 × 4` | `004314B4 + 15` |
| `00432040` | `004320EA` | 128 | 0 | `004320C0 × 4` | `004320D0 + 27` |
| `00432260` | `004326F0` | 1136 | 0 | `004326D0 × 4` | `004326E0 + 17` |
| `004329A0` | `00433703` | 3365 | 7 | `004336CC × 10`; `004336F4 × 4` | — |
| `00433BB0` | `00434883` | 3219 | 17 | `00434854 × 8`; `00434874 × 4` | — |
| `00434900` | `004355A7` | 3205 | 7 | `0043558C × 7` | — |
| `00436BA0` | `004375FB` | 2632 | 0 | `004375E8 × 5` | — |
| `004385B0` | `00438D5F` | 1912 | 8 | `00438D30 × 6`; `00438D48 × 6` | — |
| `0043F760` | `0043FBFF` | 1118 | 2 | `0043FBC0 × 16` | — |
| `0043FDE0` | `004411C3` | 4959 | 49 | `00441170 × 5`; `00441184 × 8`; `004411A4 × 8` | — |
| `004411D0` | `0044152B` | 839 | 1 | `00441518 × 5` | — |
| `00444C80` | `004452C3` | 1555 | 29 | `004452B0 × 5` | — |
| `004452D0` | `00445A33` | 1863 | 9 | `00445A20 × 5` | — |
| `00445A40` | `00445FB3` | 1360 | 16 | `00445FA0 × 5` | — |
| `00445FC0` | `004463B7` | 995 | 1 | `004463A4 × 5` | — |
| `004466A0` | `00446C1F` | 1383 | 1 | `00446C08 × 6` | — |
| `004470C0` | `00447B1F` | 2621 | 19 | `00447B10 × 4` | — |
| `004480C0` | `0044868B` | 1468 | 0 | `0044867C × 4` | — |
| `004489E0` | `00448FAB` | 1460 | 4 | `00448F98 × 5` | — |
| `00449360` | `00449D7B` | 2570 | 2 | `00449D6C × 4` | — |
| `0044ACA0` | `0044AEF7` | 510 | 2 | `0044AEA0 × 4`; `0044AEBC × 5`; `0044AED0 × 5`; `0044AEE4 × 5` | `0044AEB0 + 12` |
| `0044AF00` | `0044B5A3` | 1678 | 2 | `0044B590 × 5` | — |
| `00452A60` | `00452EF3` | 1133 | 3 | `00452ED0 × 9` | — |
| `004551B0` | `004553E7` | 462 | 2 | `00455380 × 26` | — |
| `004553F0` | `004554C2` | 138 | 2 | `0045547C × 12` | `004554AC + 23` |
| `004554D0` | `00455571` | 95 | 1 | `00455530 × 11` | `0045555C + 22` |
| `00455580` | `004555E7` | 62 | 2 | `004555C0 × 10` | — |
| `00455630` | `004588EF` | 12538 | 6 | `00458730 × 112` | — |
| `004624C0` | `0046261F` | 304 | 12 | `004625FC × 9` | — |
| `00462620` | `0046273B` | 259 | 1 | `00462724 × 6` | — |
| `0047021F` | `00470DB6` | 2935 | 1 | `00470D97 × 8` | — |
| `00471154` | `00472413` | 4767 | 1 | `004723F4 × 8` | — |
| `00476077` | `0047676E` | 1735 | 1 | `0047673F × 12` | — |
| `0047C9CB` | `0047D59A` | 2990 | 2 | `0047D57B × 8` | — |
| `0047D64B` | `0047DB36` | 1223 | 1 | `0047DB13 × 9` | — |
| `0047EE08` | `0047EEDB` | 180 | 0 | `0047EEBC × 8` | — |
| `004822F0` | `004826A6` | 916 | 0 | `00482684 × 6` | `0048269C + 11` |
| `00487768` | `00488DE7` | 5632 | 0 | `00488D68 × 32` | — |
| `00493B07` | `00493DB6` | 636 | 0 | `00493D83 × 13` | — |

`471154` is a useful analyzer counterexample: Ghidra supplied no destinations for
its computed branch at `471400`. The raw eight-entry table at `4723F4` supplies
them; independent traversal reaches the complete native code extent. Its archive
section agrees with the table-inclusive end. The state/index value feeding that
branch was reviewed in the native format-parser path: state 1 can enter the
dispatch directly; `471407..471419` rejects state 8 and skips values above 7
before jumping back to `4713FA`. The empty computed-flow list is not the
authority for this bound.

## Other changed physical extents

The switch repairs are listed above. These section-based changes retain emitted
exception/epilogue/trap bytes where the short analyzer span omitted them. They
remain library exclusions, including overlapping internal funclet candidates.
The two shrinks remove unrelated code between a local owner and a remote tail.

| Entry | Previous end | Reviewed end | Basis |
| --- | --- | --- | --- |
| `0046C9EA` | `0046CA4D` | `0046CA4E` | Complete primary VC9 code section |
| `0046CE49` | `0046CE95` | `0046CEAD` | Complete primary VC9 code section |
| `0046CF1E` | `0046CF68` | `0046CF80` | Complete primary VC9 code section |
| `0046CF81` | `0046CFC6` | `0046CFCF` | Complete primary VC9 code section |
| `0046D9F6` | `0046DA2B` | `0046DA31` | Complete primary VC9 code section |
| `0046DA49` | `0046DA90` | `0046DA91` | Complete primary VC9 code section |
| `0046DA92` | `0046DAC6` | `0046DAD2` | Complete primary VC9 code section |
| `0046E44A` | `0046E485` | `0046E486` | Complete primary VC9 code section |
| `0046E487` | `0046E4BB` | `0046E4C7` | Complete primary VC9 code section |
| `0046EBD7` | `0046EC90` | `0046EC99` | Complete primary VC9 code section |
| `00472752` | `004727B8` | `004727C1` | Complete primary VC9 code section |
| `004727C2` | `004728AA` | `004728B6` | Complete primary VC9 code section |
| `0047295A` | `00472A5C` | `00472A68` | Complete primary VC9 code section |
| `00472B48` | `00472B7A` | `00472B80` | Complete primary VC9 code section |
| `00472C61` | `00472C77` | `00472C78` | Complete primary VC9 code section |
| `004739A5` | `00473A3C` | `00473A48` | Complete primary VC9 code section |
| `00474181` | `004741EA` | `004741F6` | Complete primary VC9 code section |
| `004742B4` | `0047435D` | `00474375` | Complete primary VC9 code section |
| `00475307` | `004753D5` | `004753ED` | Complete primary VC9 code section |
| `00475481` | `00475597` | `004755AF` | Complete primary VC9 code section |
| `00476F80` | `00476FC5` | `00476FCE` | Complete primary VC9 code section |
| `00477007` | `0047703E` | `00477047` | Complete primary VC9 code section |
| `004778FF` | `00477990` | `004779A1` | Complete primary VC9 code section |
| `0047B650` | `0047B75E` | `0047B768` | Complete primary VC9 code section |
| `0047BE9C` | `0047BF6D` | `0047BF77` | Complete primary VC9 code section |
| `004821BC` | `0048224C` | `00482255` | Complete primary VC9 code section |
| `0048CB3D` | `0048CBCE` | `0048CBDC` | Complete primary VC9 code section |
| `0048D1DA` | `0048D2AA` | `0048D2B3` | Complete primary VC9 code section |
| `0048D3E9` | `0048D46D` | `0048D478` | Complete primary VC9 code section |
| `0048E9F9` | `0048EAEB` | `0048EAF5` | Complete primary VC9 code section |
| `0048EC6E` | `0048ED44` | `0048ED4E` | Complete primary VC9 code section |
| `00491062` | `00491124` | `0049112E` | Complete primary VC9 code section |
| `00491454` | `00491491` | `00491492` | Complete primary VC9 code section |
| `00491687` | `004916BD` | `004916BE` | Complete primary VC9 code section |
| `004916E6` | `0049171C` | `0049171D` | Complete primary VC9 code section |
| `004919DA` | `00491A06` | `00491A0B` | Complete primary VC9 code section |
| `0049205B` | `0049211A` | `0049213B` | Complete primary VC9 code section |
| `00492181` | `004921C3` | `004921D5` | Complete primary VC9 code section |
| `004926AC` | `004927C6` | `00492847` | Complete primary VC9 code section |
| `004929C7` | `00492A4B` | `00492A58` | Complete primary VC9 code section |
| `00493290` | `00493EB8` | `004933B0` | Local owner; remote fallback excluded |
| `00493A48` | `0049570A` | `00493AD8` | Internal cos continuation; remote exits excluded |

## Import-thunk decisions

| Entry | IAT slot | Imported symbol |
| --- | --- | --- |
| `0046AC64` | `00498000` | `DINPUT8.dll!DirectInput8Create` |
| `0046C6B0` | `00498008` | `DSOUND.dll!#11` |
| `0046C6B6` | `004982A4` | `d3d9.dll!Direct3DCreate9` |
| `0046C6BC` | `004982AC` | `d3dx9_40.dll!D3DXVec3Normalize` |
| `0046C6C2` | `004982C4` | `d3dx9_40.dll!D3DXMatrixTranslation` |
| `0046C6C8` | `004982E8` | `d3dx9_40.dll!D3DXVec3ProjectArray` |
| `0046C6CE` | `004982E4` | `d3dx9_40.dll!D3DXVec2Normalize` |
| `0046C6D4` | `004982E0` | `d3dx9_40.dll!D3DXVec3Project` |
| `0046C6DA` | `004982DC` | `d3dx9_40.dll!D3DXMatrixLookAtLH` |
| `0046C6E0` | `004982D8` | `d3dx9_40.dll!D3DXMatrixPerspectiveFovLH` |
| `0046C6E6` | `004982D4` | `d3dx9_40.dll!D3DXCreateTexture` |
| `0046C6EC` | `004982D0` | `d3dx9_40.dll!D3DXLoadSurfaceFromMemory` |
| `0046C6F2` | `004982CC` | `d3dx9_40.dll!D3DXMatrixRotationX` |
| `0046C6F8` | `004982C8` | `d3dx9_40.dll!D3DXMatrixMultiply` |
| `0046C6FE` | `004982EC` | `d3dx9_40.dll!D3DXMatrixRotationY` |
| `0046C704` | `004982C0` | `d3dx9_40.dll!D3DXMatrixRotationZ` |
| `0046C70A` | `004982BC` | `d3dx9_40.dll!D3DXVec3Transform` |
| `0046C710` | `004982B8` | `d3dx9_40.dll!D3DXCreateTextureFromFileInMemoryEx` |
| `0046C716` | `004982B4` | `d3dx9_40.dll!D3DXLoadSurfaceFromFileInMemory` |
| `0046C71C` | `004982B0` | `d3dx9_40.dll!D3DXLoadSurfaceFromSurface` |
| `0046C830` | `00498284` | `USER32.dll!WINNLSEnableIME` |
| `0049193E` | `00498070` | `KERNEL32.dll!RtlUnwind` |

## Repeat and continue

Use existing read-only workflows for focused follow-up; do not refresh the
bootstrap inventory over maintained ledgers:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/ghidra.py query .analysis/review-sample.txt review 0x0041CC80 0x0048C994 0x0048C99D
scripts/repo-python scripts/ghidra.py query .analysis/math-sample.txt disassemble 200 0x00493A48
scripts/repo-python scripts/ghidra.py query .analysis/math-references.txt xrefs_to 100 0x00493DE4 0x004956FE 0x0049570B
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
git diff --check
```

Analyzer queries still reflect the preserved database and can therefore show
old min/max bodies, missing switch edges or the spurious reference described
above. The ledger decisions are independent hypotheses supported by native-byte
and archive/PE evidence, not edits to those analyzer hypotheses. A bounded query
is not a substitute for whole-span accounting on a large owner.

Next work can address untracked executable gaps, original-provenance evidence
for indeterminate owners, actual source/TU reconstruction and native product
closure. In particular, the noncontiguous x87 floor fallback and fragment/owner
relationships must be resolved before using such ranges for an exact unit.
Previously accepted source contexts retain their existing recipes and acceptance
history; absent comparison caches still require selected cold builds. This review
created no native output family and ran no compiler/runtime comparison.

The temporary whole-program exports, fingerprints, private review scripts and
raw audit reports were discarded after ledger/doc checks under the established
artifact-retention policy. Operational Java state, the analyzer project, private
inputs and both Wine prefixes were preserved. The tables and individual ledger
notes retain the findings; no receipt or exact-acceptance assertion depends on a
prose hash or on a deleted report.
