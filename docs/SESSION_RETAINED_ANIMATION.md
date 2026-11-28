# Retained animation construction and replacement

This package supplies the complete 41F900/732 constructor and 41FBE0/180 selector
before the remaining actor dispatcher. The existing 41CD90 cleanup body and the
actual record/master/animation providers are reused. The three actual slot+14
transition bodies are supplied as the next dependency package. Source presence
does not establish exact codegen, complete dispatcher or whole-product closure.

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
introduced. The expanded fixture also supplies a mixed list pointing directly
to all three actual transition bodies, with a state 1 exclusion between them.
It observes six additional real effect publications and all three final states.
These synthetic input vtables do not reconstruct native family constructors or
establish original/reconstructed runtime or complete actor-cycle equivalence.

## Supplied virtual transitions

Constructors 428520/428560/4285B0 install vtables 4A0654/4A0704/4A06AC. Actual
slot+14 bodies 42A800/604,42BD90/741 and 42E3E0/460 now have complete maintained
source in `SessionObjectTransition.cpp`. Their real game callees are the supplied item factory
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

All three have the actual receiver in ECX, two integer stack inputs and RET8.
The inputs request item emission and respect for the nonzero protection word
at+44C. If both protection conditions hold, the functions return zero without
changing state or emitting anything. Otherwise they finish by writing state 1.
The physical prefix exposes only observed fields. Native RTTI now establishes
the LaserDataInf/LaserLineInf/LaserInfiniteInf/LaserCurveInf hierarchy;
unreviewed member names, source ownership and production TUs remain unknown.

The two line owners compute a pair with angle+68 and magnitude 8 through the
actual 42E880 primitive. They start at position+50 plus that pair and sample every
16 units while length+6C is greater than distance+8, starting distance 8. Length
16 produces no samples, and length 33 produces two. Both return the number of
samples visited. **42A800 emits an effect even outside the screen; 42BD90 clips
effects against a radius-16 rectangle, but still counts clipped samples.**
Their signed script words are+47A and+4A6, respectively; the effect script is
twice that value plus 4. Effects precede items in these two owners.

The node owner captures the array pointer+F9C, reads its live signed count+470,
copies each position and advances by 14h. Only indices divisible by three emit.
It emits an eligible item before the effect, uses signed script+46E doubled plus
4, emits effects outside the screen too, and always returns zero. It neither
unlinks the object nor frees the captured node array.

An item is type 9, angle -1.5707963705062866f and speed 0.6000000238418579f,
through the actual 4273F0 owner. Its radius-32 screen test rejects ordered
`x+32 <= -192`, `x-32 >= 192`, `y+32 <= 0` or `y-32 >= 448`. The effect clipping
test uses radius 16 instead. Equality is outside; unordered coordinates are not
silently converted to an ordered rejection.

Each effect reloads the actual 44F4+488 file, increments its reference count,
allocates a real VM, sets flags2 bit 0 and layer 23, writes offset
`(x+32+192, y+16, z)`, binds the selected script and publishes primary-back.
The actual runtime flag 8000h guards critical section/depth 9 and is read again
after script execution/publication before unlocking. Source helpers explicitly
expand these observed lower calls into each owner; no private helper address is
invented as a native callee. Original production headers and flags remain unknown.

### Full transition comparisons and bounded execution

| Owner | Complete candidate/native | Candidate/native fields | Full differing/missing positions |
| --- | --- | --- | --- |
| LaserLineInf::Transition | 583/604 | 29/28 | 579, including 21 missing bytes |
| TransitionClippedLine | 689/741 | 32/31 | 721, including 52 missing bytes |
| TransitionNodes | 450/460 | 24/24 | 418, including 10 missing bytes |

The line body now belongs to the actual nominal `LaserLineInf::Transition`
virtual. Its former physical-view entry is a forwarding source adapter without
a native mapping. Cold replay of all three affected owners retains the clipped
line/node results above; the nominal line context changes code generation from
579 to 583 bytes without exact credit.

Cold pinned VC9 builds have complete primary PE/MAP/PDB ownership, exhaustive
decoded candidate fields and unique source-symbol bindings. The two line
candidates additionally load float 16 from the canonical constant pool at
4A3E68; native code instead retains/reuses double 16. This extra field is included
in the full comparison. No missing bytes, fixed local branches or relocations
are masked. Strict native-size acceptance rejects all three; no exact row is added.
The initial ordinary-inline source produced 404/518/282 bytes with outlined
helpers; a bounded /Ob2 context produced the same sizes. Explicit expansion
recovers the observed lower-call boundary but does not prove original flags.

Native entry/RET, adjacent boundaries and all vtable references were reviewed
read-only. No exterior interior instruction reference or raw E8/E9 candidate was
found. Three unaligned raw pointer candidates are false positives: file offsets
1084 and 7031B span an ADD immediate and a CALL encoding, respectively; A30C1
overlaps the float 96 constant at 4A40C0. They are not interior entries. Origins
remain indeterminate.

The actual-ANM/VC9 real-CRT examples pass both lock branches, protection early
returns, length-16 exclusion, two-sample returns, off-screen line versus clipped
effects, signed-short node scripts, every-third-node emission, ordered rectangle
equality, actual item pool/ring/velocity state, effect positions and the mixed
retained-constructor list. All called item, polar, allocation, binding, interpreter
and publication bodies are maintained providers. Native family construction,
full actor execution and original/reconstructed runtime comparison remain open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit transition-session-line --unit transition-session-clipped-line --unit transition-session-nodes
scripts/repo-python scripts/compare-linked-function.py --unit transition-session-line
scripts/repo-python scripts/compare-linked-function.py --unit transition-session-clipped-line
scripts/repo-python scripts/compare-linked-function.py --unit transition-session-nodes
scripts/repo-python scripts/test-animation-vm-execution.py
```

The three strict comparisons intentionally reject the retained frontiers.

## Actual slot+1C dependency order

The actual family vtables 4A0654/4A0704/4A06AC resolve slot+1C to
**42A1F0/1537,42B750/1594,42DF00/1240**, respectively. These three complete
nominal area bodies now have source and full cold comparison frontiers in
[area contracts](LASER_AREA.md); none is exact. Do not substitute the
adjacent 278-byte owners 42AA60/42C080/42E5B0; they are different slots.
4286F0 writes manager+470/+474/+478, invokes these actual slot+1C owners and
sums their EAX results. Its complete source is now cold exact95/all1 field;
see [area/list contracts](LASER_AREA.md). Empty/state1/raw-center source examples
pass; concrete-family runtime closure remains open.

These providers perform area-selected removal/splitting rather than the simple
whole-object slot+14 transition. Two line owners call real428520/62, which first
calls base427EC0/123, then constructs two real VMs. Both constructors now have
complete exact source, along with the actual21-entry base table's real methods;
see [laser construction](LASER_CONSTRUCTION.md). Native RTTI proves all three
families directly derive from LaserDataInf. The node owner calls the distinct
rectangle predicate42E820/93.
Follow those prerequisites before implementing the three area providers and
their list caller; do not link fixture constructors, empty vtables or defaults.
Decompiler return/signature/float-local suggestions remain hypotheses; review
complete native instructions, including sample endpoint and bit-flag behavior.

Observed constructor layout for the next package: base427EC0 uses private ESI
as this, initially installs vtable4A05FC, clears initialization bits at
+24/+38/+4C, at 18 fields+94+n*34h, and at+448, then clears its full454h extent.
That memset also clears the initial vtable word. It resets timer+14 to frame-1
with the canonical time scale and returns self. Do not infer a nominal tween
type merely from the 34h stride. Derived428520 receives self in EAX, invokes
that real base, clears its1E8h extension+454, installs vtable4A0654 and constructs
two actual4B4h VMs at+63C/+AF0, ending at allocation sizeFA4. Preserve that order
and full object extent. The selected actual-allocation context and real normal
VM boundary now replay both complete constructors exactly, without explicit
private-register declarations or fake padding. Actual4287C0 line initialization
and the remaining concrete vtable entries still need integration before the
full area split path can run; no inherited default closes that gate.

`SessionObjectGeometry.cpp` now supplies the complete 42E820 predicate as
`IsSessionObjectPositionOutside`. Cold normal-COFF complete 93-byte comparison
with all four canonical constant DIR32 fields is exact. It is byte-identical
to the separate native actor-record predicate 40D560, but has its own source,
recipe and ledger entry; duplicate bytes establish neither authorship nor a
shared original TU. Native receiver ECX, two float stack words and RET8 remain
bound. The x/y ordered rectangle rejects equality; NaNs do not satisfy an ordered
outside comparison, and z is ignored. Actual node-area calls 42E003/42E256 use
half extents 32. Full boundary/origin/caller and raw interior-reference review
find no interior entry candidate; origin stays indeterminate. Real-CRT examples
pass all four edges/adjacent interiors and x/y NaNs through both real predicates.

```bash
scripts/repo-python scripts/build-match-unit.py --unit session-object-position-outside
scripts/repo-python scripts/compare-coff-function.py --unit session-object-position-outside
```

## Virtual-caller and stack-lifetime cautions

Actual 428750/47 walks the same state-filtered list and passes EBX/EDI as the
two stack words to slot+14. Actual 428670/121 resets each object's timer+438,
clears+44C and calls slot+14 with (1,0). In contrast 4286F0/95 stores a manager
vector+470, invokes **slot+1C**, and sums EAX results; it is not the same virtual
service. Keep those dispatcher dependencies separate.

`SessionObjectListServices.cpp` now supplies both slot+14 list callers. Complete
cold 428670/121 normal-COFF matches with both DIR32 fields, and complete
428750/47 linked-PE matches with its sole DIR32, primary PE/MAP/PDB ownership,
exhaustive decoding and no byte differences. Both native boundaries/origins,
actual dispatcher callers and full raw interior-reference scans were reviewed;
no interior reference candidate was found. Origins remain indeterminate.

The reset service captures next, resets timer+438 to frame -1 with the actual
lazy scale/flags behavior, captures the virtual target, clears protection and
calls (1,0) **even for state 1**. It returns zero. Capturing the virtual target
before clearing protection removes the initial 12 scheduling-byte differences
without fake declarations or padding. The filtered service captures next, skips
state 1, passes its two inputs unchanged, ignores callback results and returns 1.
An ordinary normal-COFF caller uses 58 bytes; the natural LTCG caller recovers
the native private EBX/EDI inputs and RET without stack arguments in 47 bytes.
The independent diagnostic probe loads its actual arguments into EBX/EDI before
calling the complete owner; this PE is not executed as a game. Native dispatcher
calls at 4187BB and 41882E pass (1,0) and (0,0), respectively.

The actual-provider driver passes empty-list returns, all-state1 exclusion,
mixed protection, reset of already-transitioned objects, preservation of an
initialized custom timer scale, lazy canonical-scale binding, upper flag bits,
state/protection updates and real item/effect counts under both lock branches.
Full actor dispatch and original/reconstructed runtime equivalence remain open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit reset-transition-session-objects --unit transition-session-objects
scripts/repo-python scripts/compare-coff-function.py --unit reset-transition-session-objects
scripts/repo-python scripts/compare-linked-function.py --unit transition-session-objects
```

Ghidra's 42A800 signature labels the second parameter float, but the native
entry compares that word as an integer before it is reused as float scratch.
At 42A803, after SUB ESP,2Ch, `[esp+34h]` is entry stack+8. After PUSH EBP and
SUB ESP,8, the FST at 42A828 writes 8.0f to `[esp+40h]`, the **same entry stack+8
slot**, overwriting the no-longer-live input. Later loop FLD/FSTP accesses at
42AA1F/42AA29/42AA2D use that scratch. They do not prove a float caller argument.
The retained constructor's two raw zero words are actual inputs, not a fabricated
extra ABI parameter; complete virtual-provider reconstruction must track stack
lifetimes before assigning logical types.
