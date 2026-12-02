# Complete reference owner construction

ConstructSessionReferences4359A0..435AA9 is complete exact source in
SessionReferencesConstruction.cpp. The existing lifetime type now owns the
fullC59Ch allocation. Its historical PrefixView spelling preserves established
lifetime mappings; original nominal class/member declarations remain unknown.

| Physical member | Offset / extent |
| --- | --- |
| Flags, chains, file | 0,8/C,10 |
| Primary/secondary actual VMs | 14/4C8, each4B4h |
| Position, quantized pair, state/data | 97C,988/98C,A28/A2C |
| Two timers | A30/A44 |
| 256 shots | A58, stride78h, ends8258 |
| Eight emitter groups | 8258, strideE4h, ends8978 |
| Tracked actor / lock | 8980/8984 |
| 129 constructed area-sized positions | 8988, stride74h, endsC3FC |
| Grace timer, flags, later timer | C400,C414,C420 |
| Remaining opaque tail | C434..C59B |

The known damage allocator visits128 slots. Constructor evidence includes one
additional area-sized position, but does not distinguish an array129 from
pool128 plus a separate same-shaped member. The physical owning model uses129
records and documents that limit. Existing partial shot/damage/reference views
retain their own field identities and legal domains.

## Real member construction

SessionReferencesMembers.hpp supplies owning shot/area forms with actual
SceneVmTimer members, preserving all established physical view offsets. The
eight emitters each own seven AnimationFloatPair values and seven distinct
quantized pairs, followed by the real timer. Their two observed default
constructors leave the pair values alone. Their original nominal types remain
unproved; no explicit fabricated return or byte array implements them.

Ordinary C++ member initialization constructs both VMs, two prefix timers,
256 shot timers, eight emitter groups,129 area timers and the two late timers.
The VC9-generated vector constructor iterator handles each seven-element pair
array. There are no manual initialized-bit stores in the owner constructor.
Its body only clears sizeof(*this), then publishes this at4B4514. There is no
flag2 store: the final whole allocation, including already constructed VM
sprite IDs and timer flags, is zero before publication.

The actor lookup projection atAAC addresses each shot's trackedActor54 inside
the realA58-based record. It is not an owning array base. Likewise89E4 is
area0's timer flag at+5C, not an area-record base. These identities explain the
native pre-clear strides without overlapping records or synthetic padding.

## Complete exact comparison and EH closure

The first normal-COFF build validates every layout and emits258 bytes with all
ten relocation roles; its ordinary public argument protocols are not the
native private graph. The maintained first cold linked primary is266/native266,
all10 exhaustive fields and every byte zero-difference. The constructor receives
its owner on the stack, returns it in EAX and uses RET4. VM construction uses
ECX; the generated iterator receives base ECX, count EAX, constructor EBX and
stack element size, with RET4. No fake ABI declaration imposes these choices.

Both pair constructors own separate complete3-byte PDB contributions with no
linked fields, matching402710/4395C0. The actual generated iterator owns33 bytes
with no linked fields and agrees with402790. Actual VM constructor107/all1 and
VM destructor34/all1 also agree in this same image. The real Stage8+3 VM arrays
preserve their standard address-taken ECX interfaces in the graph.

The constructor's complete27-byte EH handler, all3 fields,36-byte FuncInfo and
16-byte unwind map agree. Native FuncInfo4AB8FC has two states, whose map4AB8EC
transitions1 to0 through secondary VM cleanup4970EB and0 to-1 through primary
cleanup4970E0. The full14/11-byte thunks load saved owner EBP+4, add4C8/14 and
tail to the real VM destructor4026E0 with ECX. Complete bytes, metadata and
required callee identities were reviewed; an equal main-body size alone was
not used as acceptance. Only the primary266-byte owner adds canonical credit.

## Boundary and origin

Independent recursive CFG covers all71 instructions/266 bytes, including the
executed three-byte loop-alignment instruction. The factory436410 calls this
owner at436452. Raw near-transfer and absolute-reference scans find no exterior
interior entry. The preceding return/INT3 boundary and six following INT3 bytes
before the next small constructor are separate. Origin stays indeterminate;
matching bytes do not recover original author or nominal symbol provenance.

The actual151-byte factory and initializer435AE0 now have complete source and
scoped nonexact comparisons; see [startup contracts](SESSION_REFERENCES_INITIALIZATION.md).
The standalone placement-construction diagnostic retains the real member
operations and remains separate from original-game runtime.

## Scoped verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-session-references \
  --unit destroy-session-references --unit release-session-references \
  --unit destroy-runtime-session
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-references
scripts/repo-python scripts/test-session-references-construction.py
scripts/repo-python scripts/test-session-host-lifetimes.py
scripts/repo-python scripts/test-runtime-session-lifetime.py
```

The focused real-CRT fixture seeds the whole allocation twice and observes both
real VM clears, all transient timer flags, untouched pair values, whole-owner
clear before singleton publication, final all-zero storage and redzones. Its
explicit destructor-body boundary still runs both actual VM destructors once
in reverse order, observing frees, pointer clears and replacement publication.
The existing host/references driver now uses this real constructor; its prior
fixture memset no longer hides missing initialization. These are bounded
owned-source examples, separate from original-game frames or exception-path
runtime equivalence. Generated families are disposable under RE_ARTIFACTS.md.

The current construction, host/references and runtime-session CRT drivers all
pass. The related cold destructor remains417/native415/all32/full143 with2
extra and strict size rejection; release remains28/all3/full0. Actual session
teardown remains1140/native1135/all116/full1078 with5 extra and strict rejection.
Lightweight CI, ledger-generated progress and diff checks pass. No dispatcher,
outer shutdown or historical header cohort was rebuilt for this owner change.
