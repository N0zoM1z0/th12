# Reference emitter refresh and character configuration

4385B0..438D5F is the complete 1968-byte RefreshSecondaryReferenceEmitters owner,
now sourced in ReferenceEmitterRefresh.cpp. It is a recurring emitter refresh
service, not the reference allocation initializer at435AE0. Existing boundary
and indeterminate-origin reviews cover 1912 code bytes, 48 switch-table bytes
and 8 alignment bytes. Its observed input is one stack owner with RET4; no
result is consumed by its nine actual call sites. Source, codegen and original
runtime equivalence remain separate gates.

## Captures and auxiliary animation phase

The function first captures the 40h table row at4B31D8 for
`secondarySelection + 2*primarySelection`. It computes a signed level using
settings power08 divided by step94. There is no divisor guard or level clamp.
The full allocation has eight E4h emitter members; a valid input domain still
needs product-level evidence. Do not add silent saturation for malformed values.

At power >= powerLimit90, the first `level` auxiliary IDs at emitterBC are
looked up in the current renderer's two VM lists, marked for destruction with
mask10000000h, then cleared. Related VMs are marked only when marker018 is null.
The owner contains these lookup/invalidation loops inline, rather than calling
the separate public ReleaseSecondaryAnimation service. Fresh character selection
chooses actor animation scripts21/22/13/14/17/18 for selectors0..5, at layer12;
returned IDs replace the cleared cells. The actual constructor provider is
CreateActorAnimationVmId41C6A0. Unknown selectors leave the ID cleared.

Below the power limit, all eight auxiliary IDs instead receive event1 through
actual SignalSecondaryAnimationEvent461970. IDs remain stored. Notification is
callback-capable, so selection, data, file and owner fields can change before
later phases. Captured row and signed level remain from function entry.

A cached level of0 at ownerC41C causes NormalizeAngle(0) to be stored atC48C.
This occurs before testing equality with the new level. Equal levels return
without changing the main emitters or final refresh flags, even though the
auxiliary phase and possible angle publication already ran. Full power therefore
recreates auxiliary animations even when the cached level is unchanged.

## Main emitter rebuild

When levels differ, each active emitter first receives current owner quantized
X/Y at its previous position64/68. Its main animation ID atB8 is invalidated
inline and cleared, then its ordinal is stored atD8. Fresh selection chooses one
of six explicit character branches. The initially captured row supplies
`row[level-1] + ordinal`; two pairs are read from freshly loaded configuration
bases28 and78. These are physical table roots, not proof of two disjoint arrays
or an arbitrary fixed position-count limit.

Each component is multiplied by double128 and truncated toward zero to a signed
integer. Both quantized pairs at6C/74 are stored. OwnerC598 selects the first
pair for zero, otherwise the second. Wrapping 32-bit addition with owner988/98C
supplies both emitter position5C/60 and previous64/68. General animation scripts
18/19/11/12/15/16 respectively run at layer12, null position and flags0 through
actual CreateSceneAnimationVmId4615A0. Its result becomes the main ID. Unknown
selection skips these position/creation stores but still marks active08=2.

Remaining emitters through slot7 receive active=0 before their main IDs receive
event1. The IDs are retained. Only after these calls return does cached level
become the captured signed level, followed by all eight refreshDC=1 stores.
Exceptions retain completed prefixes; no rollback, final cache publication or
unreached refresh writes are invented. Negative levels skip active rebuilding
and notify all eight main slots when the cached level changes.

## Complete comparison and compiler findings

The maintained native recipe has65 fields:36 external REL32 calls,15 external
absolute fields and14 fixed local fields for both table references and their
12 destinations. All are taken from native instructions and owned switch data.
No candidate-offset inference was used to invent native bindings.

| Producer/source checkpoint | Complete candidate | Native | Full normalized differences |
| --- | ---: | ---: | ---: |
| Initial13-TU ordinary external-release calls | 1556 | 1968 | strict size rejection; no normalized acceptance |
| Inline invalidation + actual normal-COFF caller,14 TUs | 1772 /59 fields | 1968 /65 | 1881 including196 missing |
| Maintained14-TU case calls and normal AngleMath | 1764 /60 fields | 1968 /65 | 1721 including204 missing |
| Six distinct returned-ID slots, selected14-TU build | 1976 /66 fields | 1968 /65 | strict size rejection; no normalized acceptance |

The selected primary PE/MAP/PDB contribution is completely owned. The newest
candidate restores all six general-creation call sites by keeping one
`AnimationVmId` result slot per selector and publishing the selected slot after
the switch. It now measures1976 bytes and66 candidate fields versus1968 bytes
and65 native fields. Two candidate fields lie beyond the native extent at1968
and1972. The strict comparator rejects the size before normalized byte replay;
a bounded raw-prefix diagnostic counts1803 differing bytes in the first1968
bytes. No exact credit is recorded. The full difference is not a masked code
score.

Actual ScriptViewerUpdateServices supplies a normal-COFF caller, preserving the
real stack/RET4 interface. Normal AngleMath preserves the native fresh cached-
level read around its real call without volatile owner fields. Independent
actual factory inputs preserve the shared creation interfaces, rather than
letting constant-only refresh calls erase their parameters. The graph contains
actual allocation, reset, binding, publication, event/lookup and creation owners;
script interpretation remains an unresolved diagnostic anchor. The image is
not runnable.

The six general-creation call sites are now distinct in the candidate, with
separate result storage for each selector. The remaining gap is not call-site
count: the ordinary C++ `__stdcall` declaration lowers its five explicit inputs
and hidden return storage on the stack, while the native factory takes layer in
EAX, position in ECX and stack file/hidden-ID/script/flags, ending RET16. The
selected owner is therefore still eight bytes larger and has one extra linked
field. The general factory itself remains a separate nonexact owner; the actor
factory also retains a private register/context frontier. Keep these as explicit
ABI/codegen gaps. Do not use inline assembly, forced-register declarations,
artificial returns or padding to claim progress. Existing historical provider
acceptance is not broadened by this selected caller comparison.

## Bounded maintained-source protocols

All33 six-TU VC9/real-CRT cases pass. The fixture uses the complete maintained
owner, actual angle normalization, event dispatch and two-list lookup; factories
are explicit observation boundaries with independent returned IDs and throwing
prefixes. Synthetic configuration tables differ from native data and include
fractional positive/negative coordinates. Complete owner snapshots cover all
six characters, both offset sets, both renderer lists, full/below-limit power,
unchanged levels, zero and signed-negative division, related VM invalidation,
notification-driven file/data/selection replacement and exceptions in either
factory phase. The mutation case proves that the initial row remains captured
while later selection/data/file reads are fresh. These tests do not run original
gameplay or prove native-product/runtime closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit refresh-secondary-reference-emitters
scripts/repo-python scripts/compare-linked-function.py --unit refresh-secondary-reference-emitters
scripts/repo-python scripts/test-reference-emitter-refresh.py
```

This closes the source obligation of the direct refresh dependency of outer
startup421CD0. The outer startup now has complete nonexact source and the actual
worker entry is exact; see [the outer checkpoint](RUNTIME_SESSION_START_REVIEW.md)
and [worker results](RUNTIME_SESSION_WORKER.md). Retain this refresh frontier
rather than replaying unchanged contexts.
