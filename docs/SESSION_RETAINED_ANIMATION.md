# Retained animation construction and replacement

This package supplies the complete 41F900/732 constructor and 41FBE0/180 selector
before the remaining actor dispatcher. The existing 41CD90 cleanup body and the
actual record/master/animation providers are reused. No complete dispatcher,
whole-product or mixed-session-object runtime gate follows from source presence.

## Physical owner and constructor

The selector allocates ACh bytes. `SessionRetainedAnimationStorageView` supplies
that complete physical view: index+0, three 14h SceneVmTimer members at+4/+18/+2C,
eight IDs+40, value+60, entry pointer+64, three vectors+68/+74/+80, opaque
words+8C/+90/+94/+98/+9C and color words+A0/+A4/+A8. Static layout checks bind
this owner to the existing cleanup prefix without changing its nominal class.
The original class and member names remain unproved.

Native member construction first clears the three timer initialization bits,
then clears the entire allocation. Each timer resets to frame-1, binding the
canonical time scale and retaining the observed flag initialization. The entry
pointer is stored before any animation script executes.

Four actual general-factory calls create scripts 0..3, all at layer 23, null
position and flags 0, from the runtime's actual+588 file. They fill ID slots 3..6.
The renderer is captured after the first two creations, then separately after
the final two. Each pair's two IDs are looked up twice using that captured
renderer; the returned VM's bytes+49C/+49D are independently set to 16.
A failed lookup clears its ID but **still dereferences the returned pointer**.
No missing-ID fallback, skipped tail write or global-renderer reload replaces
that native behavior. The logical precondition is successful creation/lookup.

Each vector initializes to (8,0,0), the observed status words clear, and colors
become F8F08Fh/8088FFh/D8D8D8h. The constructor then invokes the actual 2000-record
sweep with filter 0. It walks the session object list at 44F4+18, saves next+8,
and calls virtual+14 with two zero words unless object+0C equals 1. It finally
requests the actual master cleanup. The constructor's result is the implicit
C++ self return; no explicit manufactured return was added.

## Replacement and publication order

The selector captures host 43E4. If its old+6D30 object exists, it invokes the
real eight-ID cleanup and operator delete, then clears the host slot. It allocates
and constructs the new object using the host data+6D34 table: each entry has an
unused word and a relative offset; the selected pointer is data+entry[index].offset.
The entry lookup remains inside the constructor-argument expression, after
allocation, rather than caching table contents across operator new. There is no
invented range or allocation-failure guard.

Construction runs while the host slot is null. Only after it completes does the
selector publish the pointer, then write the selected index. It calls the actual
settings owner with wrapping index+1. That owner always assigns settings+78,
conditionally clears+80 and preserves+7C. The native selector inlines this
assignment; the initial source context retains the genuine helper call.

The full native selector includes its C++ EH handler and security-cookie load.
Those fields remain independently bound; the diagnostic address-anchor image is
never executed. Compiler-generated cleanup is not replaced by a manual EH path.

## Complete comparisons

| Owner | Full source owner / native | Complete result |
| --- | --- | --- |
| ConstructSessionRetainedAnimation | 663/732 | 24 exhaustive unique fields; 715 differing/missing positions including 69 absent bytes |
| SelectSessionRetainedAnimation | 162/180 | 8 exhaustive unique fields including EH/cookie; 46 differing/missing positions including 18 absent bytes |

The initial constructor preserves all native external field multiplicities:
four file references, four factory calls, two renderer references, eight lookups,
memset, time scale, float 8.0, actual sweep, object list and actual master cleanup.
Every actual byte is decoded, and strict actual-size PE/MAP/PDB ownership checks
pass. Full native-size acceptance rejects both units. Diagnostic comparison
includes every missing native byte and retains local control destinations.
Neither source presence, a matching prefix nor an inline helper grants exactness.

Boundary/RET/adjacency and origin review covers both complete native owners.
Read-only Ghidra, full raw-text E8/E9 scanning and unaligned whole-file pointer
scanning find no exterior interior reference candidate. Native origins remain
indeterminate.

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-session-retained-animation --unit select-session-retained-animation
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-retained-animation
scripts/repo-python scripts/compare-linked-function.py --unit select-session-retained-animation
scripts/repo-python scripts/test-animation-vm-execution.py
```

A bounded settings-TU /Ob2 context inlined the actual setting helper but yielded
182/native180. The previously tested boolean-change spelling in that genuine
caller instead yielded 192/native180. Neither experiment is accepted or retained
as source; the maintained helper and original 663/162-byte context are unchanged.
Both strict comparisons intentionally reject the retained complete frontiers.
The actual-ANM/real-CRT fixture covers both lock branches, scripts 0..3, four
primary-back publications, lookup tail writes, all initial fields/timers,
relative entry offsets, old-ID release, publication after construction,
unchanged/changed settings values and actual record/master cleanup effects.
All corrected bounded cases pass. The fixture links the actual document cleanup/
marking providers needed by the existing retention TU; no owned link stub is
introduced. Its physical object list is empty or contains an already-transitioned state 1 exclusion; it
does not supply a substitute for any owned virtual provider. That branch coverage
does not establish mixed-list or complete actor-cycle equivalence.

## Remaining virtual transitions

Constructors 428520/428560/4285B0 install vtables 4A0654/4A0704/4A06AC. Actual
slot+14 bodies 42A800/604,42BD90/741 and 42E3E0/460 still need source and complete
caller/type review. Their real game callees are the already supplied item factory
4273F0, actual ANM providers, and the polar leaf 42E880 used by the first two.
42A800 owns 604 bytes, including three alignment bytes which Ghidra excludes
from its 601-byte instruction set; do not compare a truncated 601-byte prefix.

`SessionObjectPolar.cpp` now supplies that 30-byte leaf as a natural physical
pair method. It uses the genuine FSINCOS primitive, one argument reduction and
both extended products before float stores. The complete normal-COFF COMDAT has
zero relocations and zero byte differences after full boundary/origin/caller
review. Its actual transition callers pass angle, magnitude and the pair receiver;
its original nominal math class remains unknown. This prepares the real virtual
providers without substituting base defaults or artificial transitions.

The object+0C word is **transition state**, not the constructor/factory class
selector: all three actual slot+14 bodies store 1 there after their transition.
Native 42BD90 does so at 42BE61, alongside the observed 42A800/42E3E0 tail stores.
The constructor skips state 1. This does not justify omitting a vtable family
from the mixed-list source/runtime obligation.

## Virtual-caller and stack-lifetime cautions

Actual 428750/47 walks the same state-filtered list and passes EBX/EDI as the
two stack words to slot+14. Actual 428670/121 resets each object's timer+438,
clears+44C and calls slot+14 with (1,0). In contrast 4286F0/95 stores a manager
vector+470, invokes **slot+1C**, and sums EAX results; it is not the same virtual
service. Keep those dispatcher dependencies separate.

Ghidra's 42A800 signature labels the second parameter float, but the native
entry compares that word as an integer before it is reused as float scratch.
At 42A803, after SUB ESP,2Ch, `[esp+34h]` is entry stack+8. After PUSH EBP and
SUB ESP,8, the FST at 42A828 writes 8.0f to `[esp+40h]`, the **same entry stack+8
slot**, overwriting the no-longer-live input. Later loop FLD/FSTP accesses at
42AA1F/42AA29/42AA2D use that scratch. They do not prove a float caller argument.
The retained constructor's two raw zero words are actual inputs, not a fabricated
extra ABI parameter; complete virtual-provider reconstruction must track stack
lifetimes before assigning logical types.
