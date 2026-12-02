# Reference reset and emitter animation cleanup

Complete ordinary source now supplies ResetScriptViewerReferences436100/324
and ClearSessionReferenceEmitterAnimations435900/78 in one new translation
unit. Both remain nonexact until a complete selected cold comparison establishes
otherwise. The original nominal owner, production TU and authorship are unknown.
Native codegen, source protocols and whole-game behavior are separate gates;
diagnostic address-anchor images are never executed.

## Reset contract

Reset captures the existing global reference owner4B4514 once and sets stateA28
to1. TimerC420 receives the ordinary StageTimer value assignment -1: current and
fraction become-1, previous becomes-2. ContactA30 and secondaryA44 instead use
the established SceneVmTimer::SetFrame(-1): current/fraction0 and previous-1.
Each timer initializes only if its flag1 was clear, preserving its existing
flags/scale when initialized. Uninitialized timers acquire g_AnimationTimeScale.

The body clears flagsC414 bits0..2 and fieldsA20/A24, releases animation ID8258,
then zeroes that ID even if the release boundary changed it. It reads the current
host global4B43E4 and settings4B0C40 lives58/fragments5C after release, updates
the actual host life display, cleans all emitter animation events, refreshes
emitters4385B0 on the originally captured owner and finally sets scale825C to1.
Refresh remains a separate unsourced1968-byte owner. An exception from refresh
prevents the final scale store; no recovery is added.

Local physical views project A20/A24, the two settings words, the emitter ID/scale
prefix and B8 animation ID; the second ID uses the existing emitter animationId
member atBC. This leaves the shared C59Ch owner and its
exact construction context. All offsets and record extents have compile-time
checks. TH10's PlayerResetRuntimeState corroborates the broad timer/reset role;
its VC7.1 profile, barrier/volatile spelling, globals and offsets are not TH12
codegen evidence and are not transplanted.

## Cleanup contract and boundary review

Cleanup clears flagsC414 bit3 before visiting all eight E4h emitter records.
Each iteration loads the first ID at owner8310 and signals event2, then freshly
loads the second at8314 and signals event2. It does not skip zero IDs. Boundary
calls may mutate either the current second ID or a later pair. After all sixteen
calls it zeroes C418. A callback that re-enables bit3 retains that change.

Native cleanup covers25 instructions/all78 bytes, including the reachable
six-byte LEA EBX,[EBX] loop alignment. It returns with RET4 at43594B; the next
owner at435950 is independent. Reset covers70 instructions/all324 bytes through
RET436243; preceding initialization and following accessor remain separate.
Both existing inventory boundary and indeterminate-origin reviews are retained.
Reset direct calls are40EF14,40F086,422874 and422987; cleanup is called at43622D.

Whole-file exterior relative-interior review finds no candidates. The one raw
absolute interior coincidence at fileA4990/VA4A5990 is43594B in the low word of
the double0.9354286198747926. Adjacent eight-byte numeric values form a smooth
decreasing series, rather than an established pointer table. This coincidence
does not establish another entry or justify dropping the terminal RET4.
No symbol/archive provenance establishes original authorship.

## Selected context and source protocols

Both units share one11-TU producer with actual event/lookup, animation binding,
position, host counter and existing independent provider probes. The new root
exposes both actual reset owners and independent event, binding and host inputs.
It adds no unused ABI input or forced private register. Build only these two
units after a change to their primary source or probe:

```bash
scripts/repo-python scripts/build-match-unit.py --unit reset-session-references \
  --unit clear-session-reference-emitter-animations
scripts/repo-python scripts/compare-linked-function.py --unit reset-session-references
scripts/repo-python scripts/compare-linked-function.py --unit clear-session-reference-emitter-animations
scripts/repo-python scripts/test-session-references-reset.py
```

The separate three-TU owned VC9 i386 real-CRT executable runs both actual reset
owners and actual host counters. Release, event signal and emitter refresh are
explicit fixtures, with no game files or address anchors. Seven cases cover
uninitialized, initialized and mixed timer states; negative life/fragment inputs;
zero animation IDs; mutable ID pairs; release changing references/host/settings;
UI callbacks changing the host global; refresh changing scale; and refresh
throwing. Full owner-byte shadows, the untouched replacement owner and redzones
check the write footprint. Actual UI callbacks observe old events before the
counter publishes its final event. These bounded examples pass; they do not
prove original-game runtime equivalence or malformed-input safety.

## Complete comparisons and directed controls

The first selected cold source gives reset322/native324, all10 decoded fields
role-bound and full264 differing/missing positions. Strict comparison rejects
its size. Native has entry PUSH ECX/exit POP ECX absent from the candidate;
there are also register-scheduling differences when acquiring host/settings
before the actual UI call. No inert stack slot or fake parameter is inserted.

The initial cleanup78/all2/full17 uses decrement-before-pointer-advance plus a
separate TEST at the latch. An ordinary pointer advance followed by a do/while
decrement restores the native ADD/SUB/JNE latch, leaving full10 differences:
offsets15..23 in pointer/count initialization and47/48 in the second ID load/push
register. All other bytes and both exact signal bindings agree. Same-image
actual signal102/all2, release66/all2 and host lives210/all0 each agree over their
complete PE/MAP/PDB contributions; these checks add no duplicate ledger credit.
The remaining differences are not evidence of a missing or patched provider.

A bounded warm control using an ordinary increasing index and advancing emitter
pointer restores pointer-before-count initialization too. Complete diagnostics
leave only offsets47/48: native MOV ECX,[ESI]/PUSH ECX versus MOV EAX,[ESI]/PUSH
EAX. Projecting only the opaque first ID while using the existing second-ID member
produces identical bytes and is retained for clearer physical ownership. These
controls recompile the primary and relink unchanged cached supports in a separate
diagnostic family, without a receipt or eligibility for exact acceptance. Final
acceptance still requires a fresh complete selected producer; no register is
forced to remove these two differences.

The final complete selected cold11-TU producer confirms cleanup78/all2/full2,
strict mismatch only at47/48. Reset remains322/native324/all10/full264 including
two missing bytes, a strict size rejection. Full same-image actual signal102/all2,
release66/all2 and host210/all0 still agree. Neither reset owner enters the exact
ledger. The real989-byte caller4227C0 now has complete source and a separate
[selected17-TU comparison](RUNTIME_SESSION_UPDATE.md); same-image reset, cleanup
and reference suspension remain unchanged. Follow missing host/emitter or actual
score/replay owners before another register/frame control. Ordinary index-versus-countdown spelling and the separate
first-ID projection are recorded above rather than repeatedly retried.
