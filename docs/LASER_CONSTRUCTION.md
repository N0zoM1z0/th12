# Laser construction before session area services

This package reconstructs the real base and line constructors needed by the
actual slot+1C area providers. Concrete virtual dispatch and native-product
closure remain separate from constructor codegen and real-CRT base examples.

## Native class and vtable evidence

The original PE's Complete Object Locators, TypeDescriptors and class hierarchy
descriptors bind these four names and direct inheritance relations. They do not
establish source authorship, original member names or production TU partition.

| Vtable | Complete Object Locator | TypeDescriptor | Native class | Direct base |
| --- | --- | --- | --- | --- |
| 4A05FC | 4AA5A4 | 4B3168 | LaserDataInf | none |
| 4A0654 | 4AA558 | 4B314C | LaserLineInf | LaserDataInf |
| 4A06AC | 4AA50C | 4B3130 | LaserCurveInf | LaserDataInf |
| 4A0704 | 4AA4C0 | 4B3110 | LaserInfiniteInf | LaserDataInf |

All four tables contain 21 entries through slot+50. The adjacent pointer belongs
to the next RTTI/table family, not an additional virtual function. The area slots
remain +1C: 42A1F0/1537,42B750/1594,42DF00/1240 for line/infinite/curve. Whole-object
transition is +14, and the adjacent 278-byte geometric services are +24.

The genuine base table is now supplied by natural C++ virtual declarations and
`LaserDataDefaults.cpp`. Every compiler-emitted table entry was checked against
the native order, without filling unimplemented concrete slots with defaults.

| Slot | Native entry | Bytes | Actual base behavior |
| --- | --- | ---: | --- |
| 00 | 427D60 | 1 | empty void body |
| 04 | 427D70 | 5 | zero result, RET4 |
| 08 | 427D80 | 3 | zero result, RET |
| 0C | 427D90 | 3 | zero result, RET |
| 10 | 427DA0 | 25 | unlink this node; zero result |
| 14 | 427DF0 | 5 | zero result, RET8 |
| 18 | 427DD0 | 5 | zero result, RET16 |
| 1C | 427DC0 | 5 | zero result, RET16 |
| 20 | 427DE0 | 5 | zero result, RET16 |
| 24 | 427E00 | 5 | zero result, RET8 |
| 28 | 427E10 | 3 | zero result, RET |
| 2C | 427E20 | 3 | zero result, RET |
| 30 | 427E30 | 3 | zero result, RET |
| 34 | 427E40 | 3 | zero result, RET |
| 38 | 427E50 | 3 | zero result, RET |
| 3C | 427E60 | 3 | zero result, RET |
| 40 | 427E70 | 3 | zero result, RET |
| 44 | 427E80 | 3 | zero result, RET |
| 48 | 427E90 | 3 | zero result, RET |
| 4C | 427EA0 | 3 | zero result, RET |
| 50 | 427EB0 | 3 | zero result, RET |

All 21 complete normal-COFF owners match cold with zero relocations and no byte
differences after boundary/origin/vtable-reference and raw interior-reference
review. These genuine native empty/zero bodies are not replacements for any
concrete override. Slot names and unused argument types remain physical views;
opaque incoming words do not prove original logical parameter types.

Unlink writes `previous->next = next`, then reloads next and, if nonnull, writes
`next->previous = previous`. It returns zero without clearing its own links,
changing state, freeing the object, or maintaining an external count. There is
no invented null-previous guard. All these base entries have actual vtable uses;
some are inherited by the concrete families, so they cannot simply be omitted
from the source data owner.

## Base construction and storage

`LaserDataInf` has the full 454h base extent. It contains previous/next+4/+8,
transition state+C, three real 14h timers+14/+28/+3C, position+50, angle+68,
18 physical 34h records starting+70, and a final timer+438/protection+44C.
Each 34h record exposes the observed timer+14 and otherwise opaque storage;
the original nominal interpolation type is not established by a stride.

Native construction installs its real vtable before member initialization,
clears timer initialization bits at+24/+38/+4C, at+94+n*34h for n=0..17 and at
+448, then clears all 454h bytes. **That memset clears the vtable word too.**
The first timer then resets to frame-1, with current/fraction zero, flags1 and
the canonical time-scale pointer. Other base bytes stay zero. Natural C++
member construction and the real `SceneVmTimer::SetFrame` supply this ordering;
there is no explicit manufactured self return or private register declaration.

The 427EC0 native owner is123 bytes; its ordinary ECX-ABI COFF candidate was126.
The selected actual-constructor LTCG context recovers the genuine ESI receiver,
full123-byte primary PE/MAP/PDB extent, base-vtable DIR32, memset REL32 and
time-scale DIR32 with zero differences. Source presence, exact codegen and product closure remain
independent, and the original per-TU flags remain a reconstruction hypothesis.

## Line construction and remaining concrete ownership

Native 428520/62 receives the allocation in EAX, calls the real base, installs
the line vtable, clears the 1E8h extension+454 and invokes the real 107-byte VM
constructor 4027E0 at+63C and+AF0. The final complete allocation size is FA4.
The observed extension clear is represented by a member-storage constructor
before the two real VM members. Expanding that clear avoids inventing a native
address for a source-only helper. It does not establish original member types.

The initial source context emitted a 51-byte owner with the extension constructor
outlined; explicit expansion produced a full 62-byte owner with five uniquely
bound fields and six register differences. Its diagnostic private VM receiver
differed from the actual normal-COFF VM constructor ABI. Keeping that VM as real
normal-COFF support binds ECX and replays its entire 107-byte body/sole relocation
exactly. With `/EHsc`, the line constructor then retained a 121-byte unwind owner.
The selected line profile omits `/EHsc`, preserving the observed absence of that
frame. A genuine `new LaserLineInf` caller supplies the allocation in EAX,
matching the actual factory/area allocation form. It replaces the earlier
placement-only diagnostic input; no dummy argument/register declaration is used.

The final complete cold 62-byte primary PE/MAP/PDB owner, all five decoded fields
and every byte match exactly. The required base callee in this same selected
context independently replays its complete 123 bytes and all three fields with
the actual ESI receiver. Entry/RET, adjacency, native callers and full raw
interior-reference scans cover both constructors and all base entries; no
interior reference candidate was found. Origins remain indeterminate. Exact
constructor codegen does not prove original compiler flags, nominal member types,
concrete dispatch or whole-product closure.

The line table declares all 12 native concrete overrides, including the already
supplied physical transition owner. These nominal overrides are not supplied
by inherited base defaults. Integration with the real initializer4287C0, area
providers, cleanup and other concrete bodies remains open. A diagnostic address
anchor image with unresolved concrete entries is never executed as a game or
used as a fixture table for runtime assertions.

## Bounded source examples and next order

`test-laser-data-construction.py` links the actual base constructor and all real
base virtual definitions with the pinned VC9 real CRT. It checks a poisoned
454h allocation and guards, the cleared vtable word, every byte outside the
initialized timer, actual scale/flags/frame fields, and middle/tail unlink
semantics while preserving this node's own links/state. It introduces no owned
provider or vtable replacement. These are source examples, not native/rebuilt
runtime equivalence or concrete family construction.

The three complete slot+1C providers now have source and full nonexact frontiers
in [area contracts](LASER_AREA.md), followed by4286F0's separate list service.

## Infinite and curve construction

`LaserFamilyConstruction.cpp` supplies the actual428560/73 and4285B0/62 owners.
Both are direct LaserDataInf children. Empty outer constructor bodies retain
natural base/member initialization; no explicit self return, register declaration
or target-byte padding is used. A genuine new-expression caller retains the
observed allocated-EAX input, while real normal-COFF VM support preserves ECX.

Infinite installs its own4A0704 vtable, clears its208h extension+454 and writes
float8 to extension+2C **before** constructing the two real VMs at+660/+B14.
The specialized physical extension-storage constructor represents those observed
operations in that order. The word+65C stays untouched; allocation extent isFC8.
Curve installs4A06AC, clears1E0h at+454 and constructs real VMs+634/+AE8. Its
node pointer+F9C and final word+FA0 stay untouched; allocation extent isFA4.
Do not introduce a zero initializer for these native-uninitialized fields.

Both complete cold primary PE/MAP/PDB owners replay with zero differences:
73 bytes/all6 fields and62 bytes/all5 fields. Same-context base123/all3 fields
and actual normal ECX VM107/all1 field independently replay fully exact. Native
RET/adjacency, sole real factory callers4284C6/4284AE and RTTI/vtable relations
were reviewed; full unaligned raw pointer and exterior E8/E9 scans find no
interior reference candidate. Origins and original TU/flags remain unestablished.
These exact constructors still do not supply all concrete virtual overrides,
canonical descriptor data or native-family runtime closure.

`SessionLaserFactory.cpp` now supplies the complete actual428450/208 factory
using all three real constructors. It enforces signed count<256, increments/
clamps serial before family selection,
publishes the new node before virtual initialization and returns the captured
manager's live serial after the callback. An unknown family still consumes a
serial without creating a node; a full manager returns0 before incrementing.
Its input is the actual family stack word plus private EDI settings pointer.

The cold primary PE/MAP/PDB candidate is217/native208 bytes. All7 decoded fields
resolve uniquely to the canonical global/new/constructor destinations; the full
comparison retains87 differing/missing positions including9 extra bytes. Strict
acceptance rejects it. The candidate retains settings on the stack/RET8 instead
of native EDI/RET4 and reloads last after writing previous, while native caches
that pointer once. Revisit these frontiers in genuine callers after dispatcher
source; do not force registers with fake parameters. In this factory context,
all complete required constructor owners independently replay exactly: base123/
3 fields, line62/5, infinite73/6, curve62/5 and normal ECX VM107/1.

Full208-byte entry/RET/adjacency and native dispatcher/family uses were reviewed;
raw unaligned pointer and exterior E8/E9 scans find no interior candidate.
The diagnostic image retains unresolved concrete virtual/data anchors and is
never executed. Infinite Slot04 42AB80/543 and curve Slot04 42C3F0/815 now have
complete source and full nonexact482/543,736/815 comparisons in
[family initialization](LASER_FAMILY_INITIALIZATION.md). Other actual concrete
virtual/data owners remain before live factory/split construction. No inherited base default or fixture initializer
closes those gates.

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-laser-data --unit construct-laser-line --unit laser-base-unlink
scripts/repo-python scripts/compare-linked-function.py --unit construct-laser-data
scripts/repo-python scripts/compare-linked-function.py --unit construct-laser-line
scripts/repo-python scripts/compare-coff-function.py --unit laser-base-unlink
scripts/repo-python scripts/test-laser-data-construction.py
scripts/repo-python scripts/build-match-unit.py --unit construct-laser-infinite --unit construct-laser-curve
scripts/repo-python scripts/compare-linked-function.py --unit construct-laser-infinite
scripts/repo-python scripts/compare-linked-function.py --unit construct-laser-curve
scripts/repo-python scripts/build-match-unit.py --unit create-session-laser
scripts/repo-python scripts/compare-linked-function.py --unit create-session-laser
```

The remaining base virtual units use the explicit `laser-base-slotXX`,
`laser-base-transition` and `laser-base-applyarea` selectors in the manifest;
their single producer context is shared by the genuine defaults TU. Do not
replay unrelated historical header cohorts or restore deleted caches by hand.

## Line boundary transition and reflected copies

`LaserLineInf::Slot40` at `0x429150` is now restored as ordinary C++. It forms
the line endpoint from the base position plus the angle/length polar vector,
then checks the strict playfield interior (`-192..192`, `0..448`). The recovered
edge mask at `+0x184` selects top, bottom, left and right transitions. Top and
bottom crossings reflect the Y coordinate and negate the angle; left and right
crossings wrap the X coordinate across the 384-unit width and normalize the
reflected angle. The optional `0x10` mask suppresses copy emission without
suppressing the boundary-state cleanup. Each emitted copy reuses the stored
`LaserLineInitialDataView`, replacing endpoint, angle and the speed word at
`+0x168`; the existing factory then creates the new line. After a crossing the
method clears bit `0x100` at `+0x430` and queues the signed follow-up sound at
settings offset `0x1e4` when it is nonnegative.

The source uses the existing paired polar primitive and angle normalizer.
For each selected edge, the full three-word endpoint is copied into the live
settings before the edge-specific reflection. Separate settings views in the
four arms restore the four native base computations. The zero-margin test uses
ordered exterior comparisons; an unordered coordinate neither selects an edge
on its own axis nor masks a crossing on the other axis. The VC9/i386 real-CRT
boundary fixture passes unordered, exact-edge, corner, suppression and sound
cases. Its factory/sound observers are not the native effect providers.

The polar pair now occupies the XY prefix of the endpoint scratch, as in the
native prologue. It is filled by the polar call, then updated in place before
writing Z and making the three-word edge copies. This restores the native 10h
frame. A shared no-crossing exit now handles both interior points and the
no-edge branch after the side checks. The right edge enters cleanup directly.
The earlier cold isolated owner was 653/native677 bytes (previously 652); the
corresponding dispatcher relink contributed 661 for the boundary owner. Both recover
the native early EDI save and all 0x86 bytes up to the initial FP cleanup in a
bounded diagnostic, after checking the polar call and rebasing the three known
constant values. The full 19-field owner is still nonexact.
The boundary fixture also passes a corner where the first spawn changes the
live edge flags and suppresses the second spawn.

The native contract lists every linked field: eight calls and eleven constant
references. The latest cold recipe restores all 19 decoded roles, including
the distinct float constants for the two horizontal side comparisons. The
strict exterior test still uses double constants. The updated owner view
separates the native direct settings writes (Y reflection, angle and speed)
from the copied endpoint and the X reflection through the factory settings
pointer. The standalone sound call now uses the real ignored-context
provider, without the extra normal-object ABI probe; it passes only EDX as
native does. Selected cold size is 691/677 and the real dispatcher retained
relink is 701/677. Both include all 19 roles, but neither is exact: the
factory argument, register scheduling, FP cleanup and no-crossing exit
layout still differ. The focused real-CRT boundary fixture passes. Using the
actual edge and reflection literals instead of private constant objects
retains these extents and gives all eleven constant uses public symbol
bindings. This also recovers six previously anonymous operands in the
[dispatcher](ACTOR_DISPATCHER.md#rebind-shared-floating-constants-without-changing-dispatcher-code).
Direct free-function
factory trials in both logical argument orders, with all seven real callers,
still used stack settings and `RET 8`. The incremental dispatcher relink has
no new cold receipt.

The source models the settings record as the receiver of
`SessionLaserFactorySettingsView::CreateSessionLaser`, with family as its explicit
argument. This is a natural C++ representation of the semantic relationship,
but the pinned LTCG experiments do not recover the private EDI convention.
The isolated family-0 edge graph constant-propagates the selector and produces
a 150-byte candidate; its callsite pushes the settings pointer and the body
returns with `RET 4`, so this is not equivalent to the native call protocol.
The standalone factory still uses two stack arguments plus `RET 8`. Neither
candidate is exact; no assembly or padding is used to force the private
convention. Routing creation through a natural owner method also
constant-propagates the global owner pointer but still uses a stack
settings pointer and RET8 in its 207-byte body. The fixture entry adds
a forwarding wrapper; no improvement was retained.

## Session laser factory and owner-list publication

`CreateSessionLaser` at `0x428450` has a focused real-CRT source fixture in
`scripts/test-session-laser-factory.py`. It confirms the 256-object ceiling (the
256th append succeeds; the next is rejected before the serial changes), serial
increment before family dispatch, the `0x10000` serial floor, and the invalid-
family behavior: consume the serial but do not allocate or publish a node.
Families 0/1/2 select line, infinite and curve constructors. A successful
allocation stores the serial at object offset `0x80`, appends after the current
owner `last`, repairs both link directions, increments `count`, advances `last`,
and invokes the selected virtual `Slot04` with the original settings record.

The VC9/i386 real-CRT fixture links the actual base and concrete constructors;
test-only virtual initializer overrides witness the original settings pointer
and the published ID, count, tail and bidirectional links at callback entry.
One initializer reenters the real factory with a different settings record;
the nested child follows the already-published parent, and the outer factory
returns the reloaded serial rather than its original assigned ID. This exercises
source ordering, not an assertion that a native game initializer reenters.
Family, invalid-family, serial-floor and capacity cases also pass, as does the
separate line-boundary edge-wrap fixture.

The native body loads the predecessor once and uses that pointer for both
link writes. Capturing it explicitly in the source removes the candidate's
second tail load and restores its short invalid-family branch. The selected
cold standalone factory is now 207/native208 bytes, with seven decoded linked
fields. Strict comparison still rejects extent. The native factory takes
settings in EDI and family on the stack and returns with `RET 4`; the current
candidate still forwards a stack receiver with `RET 8`. Switching the source
API to either argument order of a free routine did not recover EDI. The
family-0 edge-only graph is a separate constant-specialized caller. None of
these factory diagnostics is exact.

### Correct the adjacent rectangle virtual interface

The curve table's +18 entry is `0042D9C0`, separate from circular +1C.
It reads the first stack word as a center pointer and the second as a pointer
whose X/Y lanes are multiplied by the native double 0.5; the third and fourth
words govern emission and protection. Its return is the selected-node count
(EAX, RET16). Correct the inherited +18 declaration and all family overrides
to two vector pointers, an unsigned flag word and an integer protection input.
The concrete rectangle implementations are separate work; the other family
argument details have not yet been independently reviewed. The unchanged native
base implementation cold-compiles to the exact five bytes with the corrected
mangled symbol, zero differences and no relocations. This is a real interface
correction, not new exact-function credit.
