# Dispatcher session score and distortion end/start dependencies

This package continues the remaining4154D0 direct services after drop emission
and script-base cleanup. It reuses the existing C0h distortion-gate allocation,
settings prefix, Stage storage, replay workspace and actual ANM/host providers.
Original nominal class names and data ownership remain open.

## Raw score40E730/41

[SessionScoreView::AddRawScore](../src/SessionScore.cpp) receives the existing
settings prefix in ECX and one signed stack amount, RET4. Add signed amount/10
with truncation toward zero to word+4, preserving native i386 wrapping addition,
then cap only signed results>=1000000000 to999999999. There is no lower clamp.
The first word is untouched. Global score4B0C44 is the same canonical cell as
settings4B0C40+4; the projection supplies no second storage definition.

Four native sites call this entry: dispatcher415AF4 (opcode535), host420BB2/
420C60 and retained-pool426D9F. The dispatcher loads ECX with4B0C40 and pushes the
resolved raw amount. End40E5E0 expands the same arithmetic instead of calling it.

Cold pinned VC9 O2/Ob1 gives a complete43-byte normal-COFF contribution versus
native41, with zero relocations and43 differing/missing positions including two
extra bytes. It loads amount into EDX before IMUL; native folds the stack amount
into IMUL. Three natural assignment/evaluation forms preserve the same43-byte
frontier. A directed Os trial changes the constant division into IDIV (34 bytes),
so it is discarded. The normal O2 recipe remains an independent frontier.

The real End caller supplies the missing compiler context: cold O2/Ob1/GL now
produces the complete41-byte **primary** PE/MAP/PDB owner with zero external
fields and every byte exact. It retains ECX receiver, stack amount and RET4;
strict replay passes after boundary/origin/four-site/raw-interior review. Only
this selected caller-context recipe enters matches.csv. The normal-COFF43-byte
producer is not silently relabeled exact.

The real-CRT source driver passes positive/negative sub-ten inputs, signed
truncation, INT_MIN/MAX division, both i386 wrap directions, signed upper-only
clamping and first-word preservation. These native arithmetic examples do not
claim portability or whole-product runtime equivalence.

## End40E5E0/321

[EndSessionDistortion](../src/SessionDistortionEnd.cpp) has no incoming argument
or meaningful result. The apparent Ghidra fastcall parameter is unused native
context. If entry gate.flags+7C mask1 is clear, return without touching Stage,
ANM, score, host, replay records or sound.

Capture the entry gate pointer. For an active gate, OR Stage scriptFlags+35BC
with1, then signal event1 to its animation IDs+14/+18/+1C in that order. These
actual events run callbacks before writing each VM event, and each subsequent ID
is read live after the preceding callback. Keep gate mask1 set through all three
notifications. Then clear mask1, release primary ID+10 and zero it, clear mask20h,
release position ID+20 and zero it. The gate pointer remains the captured one if
a callback replaces the global singleton. Test the **live** success flag mask2
after these operations; do not decide the branch before callbacks.

On success, add rawScore+80 through the actual score semantics, then dispatch
actual host event(code0, live rawScore). Only afterward read replay mode+10:
mode1 skips both recording counters; every other mode updates them. The two
90h-stride record addresses are workspace+66C+(secondary+primary*2)*45F4+index*90
and workspace+1AA24+index*90. Increment clears+80 only when signed<99999; do not
change attempts+84 or record names. Queue actual menu sound30h even in mode1.
A null replay/workspace is not a supported native success fallback.

On failure, dispatch actual host event(code1,value0), with no score, recording
access or success sound. Neither path clears success mask2 by itself. The source
supplies no gate update/draw callback or original recording allocation; indexed
record capacities and the broader start/update lifecycle remain open.

The selected diagnostic graph includes actual score/event/release/lookup/host/
factory/sprite/timer/sound sources. Independent real service inputs preserve
renderer, event, host and sound parameters. A discarded sole-sound30h context
specialized QueueMenuSound's input away. A dynamic real sound input restores
that parameter, but it is ECX versus native EDX and remains a frontier. No fake
ABI forces it to match. No diagnostic anchor image is executed.

## Boundaries and the start prerequisites

Both full entries/RETs and adjacent boundaries were reviewed against the mapped
canonical target. Native End is89 instructions/321 bytes with19 external fields;
score is11/41 with none. Full raw executable E8/E9 and unaligned pointer scans
find no exterior interior candidate in either owner. Original authorship remains
indeterminate, separately from behavior and source presence.

The direct dispatcher owner40E060/1400 creates/publishes the gate's start
animations and writes formatted right-aligned text through460800/225. Its concrete
text dependency chain now has complete source:

1. Existing TextSurface/resources feed the now supplied [pixel helpers](TEXT_SURFACE_PIXELS.md)
   44DC20/165 and44D8B0/872, with complete nonexact cold frontiers.
2. Now supplied [outlined/solid GDI-to-texture owners](TEXT_SURFACE_RENDERING.md)
   44E660/631 and44E8E0/392 consume those helpers and actual D3DX/COM/Win32
   providers; both retain complete native frontiers.
3. Now supplied [sprite adapter and right-aligned formatter](SPRITE_TEXT.md)
   4606B0/172 and460800/225 consume those owners, retaining full170/172 and
   227/225 native frontiers and real-provider source examples.
4. Start40E060/1400 now has complete source through these actual providers,
   retaining the full frontier below. Next its reference-angle factory40A250/
   consumer40B5E0 package before the complete17740-byte dispatcher.

Do not pass a fake text provider, null sprite or a replacement owned callback to
close start's source gate. Native formatter uses VM character size+49C (zero
means17), a stack formatted buffer and the actual sprite/texture; its Ghidra
parameter list and apparent unsigned conversion operands need instruction review.


## Complete comparison and source execution

The selected cold End contribution is271/native321, with all18 candidate fields
uniquely assigned against19 native. Complete unmasked comparison counts272
differing/missing positions, including50 absent native bytes. Fixed internal
destinations are retained. Score remains a call rather than native inlined
arithmetic; save/field/load/counter scheduling and the sound input register also
differ. Strict comparison rejects the full owner size; no End exact credit is
claimed. Its earlier constant-sound context was266/321 (273 differences), and
its generic sound input is required even when a shorter image looks closer.

In this current receipt-bound context, full lookup79 (zero fields), GetOffset27
(one), Release66 (two) and event102 (two) independently replay every byte/field.
That verifies actual renderer, release and event contracts; it does not close
End or its host/factory/sound frontiers. The real caller also yields a41-byte,
zero-field, zero-difference score helper, which also passes a separate cold replay with score
as the primary owner. It is the selected exact recipe.

The expanded actual-provider real-CRT animation driver passes five End scenarios
in both runtime lock modes. It checks inactive early return; callback order while
the active bit is still set and before VM event assignment; three event IDs;
primary/position releases and clears; score and real host digit/transition/effect
publication; record saturation versus replay-mode1 skipping; success sound;
and failure with null recording inputs. A callback replaces the global gate and
clears success mask2 on the entry gate, proving captured-pointer and live-branch
behavior. Both selected and combined counters/attempts, limited score/duration,
the untouched replacement gate and balanced lock depth are checked. The real
interpreter, binding, events, host, score and sound queue run without replacement
owned providers. Passive input records and synthetic ANM/sprite data do not close
original/reconstructed equivalence, gate construction or the full actor cycle.

```bash
scripts/repo-python scripts/build-match-unit.py --unit add-session-raw-score
scripts/repo-python scripts/compare-coff-function.py --unit add-session-raw-score
scripts/repo-python scripts/build-match-unit.py --unit end-session-distortion
scripts/repo-python scripts/compare-linked-function.py --unit end-session-distortion
scripts/repo-python scripts/build-match-unit.py --unit add-session-raw-score-end-context
scripts/repo-python scripts/compare-linked-function.py --unit add-session-raw-score-end-context
scripts/repo-python scripts/test-session-score.py
scripts/repo-python scripts/test-animation-vm-execution.py
```

The normal-COFF score and complete End comparisons intentionally reject unequal
extents; the linked score caller-context comparison passes. Completed generated comparison/test/experiment families and private
review outputs are removed after retaining useful findings. Cold-build only the
selected unit before its next comparison. The text/start package now has maintained source, recipes and findings; its raw
hypotheses and completed families are disposable.


## Complete start40E060/1400 contract

[StartSessionDistortion](../src/SessionDistortionStart.cpp) is a global service:
private ECX is the signed record index, EAX the name pointer and the one stack
input is duration, RET4. The decompiler's object receiver is a false type for
that numeric index. The sole actual dispatcher call418942 loads precisely those
inputs. Natural stdcall source keeps all three real inputs; it does not invent
a this pointer or a fake private-register declaration.

Capture the C0h gate once. Reset its actual SceneVmTimer+24 to frame-1, preserving
an initialized scale pointer and binding the animation scale only on first use.
Store index+78, copy the supplied name unbounded to+38 and set flags to
(flags &~18h)|3. In replay mode1 skip recording entirely; otherwise capture the
workspace, copy the name to selected and combined90h records, and increment
attempts+84 only when signed<99999. The two record addresses are the same as
End, which updates clears+80 instead. No new record capacity or safe-copy policy
is inferred from the observed strides.

Clear flag20h, set it if actual43C4 owner selectionGate+3C is nonzero, then clear
flag40h and set state+90 to1. Create script1 from Ascii.transitionFile, script74
from MainRuntime+588 and script2 from the live Ascii.transitionFile. Every
factory call uses layer23, null position and flags0. Store their real IDs in
+14/+18/+1C. Find/clear the text ID, then call the actual right-aligned formatter
with foregroundFFFFFF, shadow0, font0, spacing0 and the supplied name AS FORMAT.
There is no literal %s wrapper or null-sprite/failed-script fallback. Queue menu
sound34 only after formatting and actual GDI/D3D upload return.

Create session-file script127 and store ID+20. Capture the current renderer,
copy the selected actor's world position+1074 by aggregate assignment to gate+AC,
then find that VM and add32+192 and16 to offset x/y, with z assigned as float.
Find/clear the ID again separately for each script125/126 search. The search
starts at the root's embedded drawNode+10, so it includes the root as well as
its next+14 child chain. Write duration to integer2+404 on both results, then
to gate+88. Missing roots/children are native failure conditions, not a reason
to supply an invented default VM or silently skip a required write.

Compute wrapping32 raw score=(signed difficulty+stage)*2000000, store+80 and+84,
then clamp only signed values greater than99999999 at+84. Negative and wrapped
results are retained. Create session-file script137 before reading the live
stage switch. The final pair is:

| Stage | Signed settings+78 | Master file slot | Primary script | Second script |
| --- | --- | --- | --- | --- |
| 1 | any | 2 (+48) | 14 | 21 |
| 2 | any | 2 | 17 | 25 |
| 3 | any | 2 | 11 | 18 |
| 4 | any | 2 | 20 | 27 |
| 5 | <24 | 3 (+4C) | 11 | 14 |
| 5 | >=24 | 2 | 11 | 18 |
| 6 | any | 2 | 13 | 20 |
| 7 | <24 | 3 | 14 | 18 |
| 7 | >=24 | 2 | 12 | 20 |

Store only the first pair ID at+10; discard the second result. Reload actual
master/file inputs across each factory callback. Outside stages1..7, return
after script137 without clearing the old primary ID. Indexed file access does
not establish an original array capacity.

The maintained native extent is1400 bytes: executable entry through RET4 is1370,
including11 internal alignment bytes, followed by two alignment bytes and seven
DWORD table entries at40E5BC..40E5D7. Ghidra's1359 reachable code bytes exclude
alignment and its body excludes the table. All seven reported exterior-to-body
references originate in that owned table; full-extent raw pointer and E8/E9 scans
find no exterior interior candidate. Both boundaries and indeterminate origin
are retained. Never shorten this owner to a reachable-byte count or code prefix.

The selected cold primary PE/MAP/PDB contribution is1264/native1400, with all60
candidate fields uniquely bound versus68 native, including the switch reference
and every one of seven table destinations. Complete unmasked comparison counts
1340 differing/missing positions, including136 absent native bytes. Local branch
and table destinations keep their candidate offsets; rebasing them does not
move them onto native labels. Strict comparison rejects the whole owner size.
Incoming index is EAX, name and duration remain stack inputs with RET8, and the
candidate frame is1Ch versus native ECX index/EAX name/RET4 and8-byte frame.
Counter copies, saves, argument setup and stage branch sharing also differ.
No Start exact entry is added.

The diagnostic entry retains independent factory position/flags/layer/file/script,
formatter colors/font/spacing, renderer/ID and sound inputs. A discarded fixed-
position/flags draft specialized the factory to190 bytes and the sound service
to133; it does not preserve their general native contracts. The current full
context instead yields factory365/native369 (all18 fields,289 differences),
lookup79/79 (zero fields/every byte exact), formatter227/225 (six fields,117
differences), adapter170/172 (six,152), outlined637/631 (24/25,611), solid403/392
(18/19,388) and sound134/135 (all9,114). Missing/extra bytes are counted in each.
Lookup's existing exactness is independently retained here; no new exact unit
is inferred from support source presence or the shorter specialized draft.

The bounded driver executes actual ANM binding/interpreter, pool/publication,
related factory/lookup, formatter, GDI/pixel/texture providers and sound queue.
All22 scenarios pass under both runtime lock modes: every stage pair and both
5/7 thresholds, negative selection, stages0/8, replay modes0/1/2, negative and
saturated attempt counts, untouched recording bytes, initialized/uninitialized
timer scales, negative/wrapped/capped scores and negative/zero/positive duration.
Script127 actually creates its125/126 children through opcode88; both receive
integer2 and the root receives the translated actor position. Layer23, file IDs,
publication counts, old-primary retention outside1..7 and balanced lock depth
are checked. No fixture publishes or substitutes a child VM.

The name A%%B is stored unchanged in records but draws A%B. Its complete scratch
pixels equal a separate literal-x adapter draw, and the actual D3DX upload must
succeed. A forwarding SDK observer verifies timer/IDs/records before upload and
sound afterward, then in one case replaces the global gate and changes stage/
actor position. The captured gate is updated, its replacement remains byte-for-
byte untouched, and later stage/actor reads use the live values. The initial
test incorrectly assumed sprite-binding opcode3 left visibility clear; the
synthetic ANM now follows it with the real hide/terminate opcode1 before testing
formatter visibility ordering. No product workaround was made for that fixture.

Passive actor/Ascii/replay/host storage and synthetic ANM/font/format data remain
input fixtures. They do not close native owner construction, canonical data,
original-game runtime equivalence or the whole recursive actor cycle. SDK
wrappers all forward to the real D3DX9_40 DLL; no owned provider is replaced.

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-session-distortion
scripts/repo-python scripts/compare-linked-function.py --unit start-session-distortion
scripts/repo-python scripts/test-session-distortion-start.py
```

The comparison intentionally fails. The first full runtime graph was compiled,
then only changed Start/test files were recompiled/relinked; the final replay/
negative-selection refinement recompiled just the test. Completed generated
families and raw reviews are removed after documenting results. Next reconstruct
the actual reference-angle factory40A250 and consumer40B5E0, then the complete
4154D0 dispatcher; private caller ABI frontiers remain for its genuine context.
