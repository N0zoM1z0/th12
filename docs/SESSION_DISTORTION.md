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

## Boundaries and the next start prerequisite

Both full entries/RETs and adjacent boundaries were reviewed against the mapped
canonical target. Native End is89 instructions/321 bytes with19 external fields;
score is11/41 with none. Full raw executable E8/E9 and unaligned pointer scans
find no exterior interior candidate in either owner. Original authorship remains
indeterminate, separately from behavior and source presence.

The next direct dispatcher owner40E060/1400 creates/publishes the gate's start
animations and writes formatted right-aligned text through460800/225. That concrete
missing text chain must precede start source:

1. Existing TextSurface/resources feed the now supplied [pixel helpers](TEXT_SURFACE_PIXELS.md)
   44DC20/165 and44D8B0/872, with complete nonexact cold frontiers.
2. Now supplied [outlined/solid GDI-to-texture owners](TEXT_SURFACE_RENDERING.md)
   44E660/631 and44E8E0/392 consume those helpers and actual D3DX/COM/Win32
   providers; both retain complete native frontiers.
3. Now supplied [sprite adapter and right-aligned formatter](SPRITE_TEXT.md)
   4606B0/172 and460800/225 consume those owners, retaining full170/172 and
   227/225 native frontiers and real-provider source examples.
4. Complete start40E060/1400, then reference-angle consumer40B5E0/136 with its
   actual factory40A250 before the complete17740-byte dispatcher.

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
selected unit before its next comparison. Keep the pending text hypotheses until
that concrete prerequisite package has been reconstructed and documented.
