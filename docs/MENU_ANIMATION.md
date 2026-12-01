# Joystick menu animation and sprite binding

The digit refresh, selection highlighting and sprite binding owners now have
complete TH12 source. TH11's MenuJoystickDisplay and AnimationSpriteBinding are
structural references; TH12's complete code/CFG, offsets, event paths, callback
ordering and external fields were independently reviewed. Original class names,
authorship and production TU organization remain indeterminate.

| TH12 entry | Owner | Native bytes | Status |
| --- | --- | ---: | --- |
| 00443920 | ApplyMenuJoystickBindings | 2439 | 2399-byte linked frontier |
| 00444380 | HighlightMenuJoystickSelection | 2297 | 2279-byte linked frontier |
| 00454B80 | BindAnimationSprite | 392 | Exact linked PE |

The complete native bodies decode to 752/795/99 instructions respectively. Every
instruction is reachable in the local CFG, with no private inline data or
external interior entries. Digit refresh has a final tail jump to sprite binding;
all other branches and returns remain inside their reviewed owners. Neighboring
CC padding is excluded. No Ghidra database mutation was needed.

## Digit refresh

A partial VM view exposes id+0, embedded draw node+10, signed script ID+3EA and
file+3F8. This agrees with existing lookup, event and drawing owners, without
asserting a complete VM allocation or original class. Each digit locates the
parent by the menu's current root ID, scans the embedded draw node and its next
links for the exact SHORT script, extracts that child's ID, and performs a
second global lookup by ID before binding a sprite. The second lookup is part
of the native behavior: it can select a different registered VM when IDs collide.
A missing child digit yields ID0 and is skipped by the second lookup.

The renderer is captured once for the full refresh. Each binding has two
copies of its tens and units digits, in this native order:

| Binding | First tens/units scripts | Second tens/units scripts |
| --- | --- | --- |
| Fire | 3B/3C | 45/46 |
| Bomb | 3D/3E | 47/48 |
| Slow | 3F/40 | 49/4A |
| Pause | 41/42 | 4B/4C |
| Skip | 43/44 | 4D/4E |

Tens is signed binding/10, units is signed binding%10, both with truncation
toward zero. Sprite IDs add **2Ch**, versus TH11's2Ah. There is no digit clamp,
button-number increment or special replacement for negative values. Each
resolved VM supplies its own file pointer to sprite binding, whose result is
ignored. Values and the root ID are reloaded at their observed call boundaries.

## Highlight events

Highlighting uses the same embedded-child chain, but consumes the child pointer
directly. Its root lookup walks both renderer lists. At each node an exact signed
script match succeeds; script-1 also accepts a VM other than the parent. A parent whose
own script is-1 can still match the first condition. Each lookup rereads the menu
root ID and renderer. Required highlight children and the root are native
preconditions; no new missing-root or missing-required-child guards are added.

For each child, an optional callback receives that VM and event first, then the
owner stores the event WORD at+3C4 and immediately calls ExecuteAnimationVm.
The callback can change the previous event; the subsequent store overrides it.
This affects only the selected child. The helper does not substitute the global
broadcasting SignalAndExecuteAnimationEvent operation.

The native three phases are preserved:

1. Starting at row0, rows before the live current selection receive event1Eh on
   text scripts row+2D and row+34. Rows0..4 also receive it on their four digit
   scripts. The selection is reread after each completed row.
2. Starting one row after the first loop's actual terminal row, remaining text
   rows below7 receive event1Fh. A callback-modified selection is not substituted
   for that terminal row.
3. The selection is read again; digit rows current+1 through4 receive event1Fh.

The selected row is left for the controller's separate selection event. All
lookup, callback and execution operations remain in native order. Changing the
root ID or renderer from a callback/execution affects later child lookups.

## Sprite binding

The source is now a meaningful AnimationDocumentView::BindSprite(VM,index)
member, with an inline global entry for existing callers. Its complete392-byte
canonical primary remains exact. The actual joystick-page graph also retains
complete392/all1/full0 binding support, while digit refresh remains2399/2439
with61/native61 decoded fields and strict size rejection. See
[receiver ownership and affected scope](SPRITE_BINDING_OWNER.md).

The file must have nonnull data at+108 and busy==0 at+124. Either failure returns
-1 without modifying the VM. Success stores the truncated sprite ID at+3E4 and
the indexed sprite pointer at+3F4, copies its four UV pairs and dimensions, and
resets the matrices at+2FC and+37C. Transform X/Y scales are width/256 and
height/256; texture scales are width/textureWidth*scaleX and
height/textureHeight*scaleY. The complete transform is copied to+33C, and success
returns0. Array indices and texture dimensions are not newly validated.

TH12 retains the VM's existing file pointer at+3F8. TH11's additional file
assignment is absent from this native owner and was not carried over. The
views retain all unknown storage around these observed fields. Floating-point
exception behavior outside ordinary finite game inputs remains unestablished.

## Verification and remaining context

All three owners have complete native linkage manifests and cold VC9 linked
PE/MAP/PDB comparisons in the actual maintained joystick-page graph. The real
lookup, events, assignment, navigation and polling sources are compiler support.
All ten earlier menu linked units are explicitly replayed after sound integration;
unrelated historical owners and raw keyboard snapshot are not rebuilt.
The accepted392-byte sprite binder replays its complete owner and native double
constant with zero differences. Equal length by itself grants no exact credit.

The digit/highlight compiler frontiers and current affected-menu sizes are
recorded with retained receipts under `.analysis/menu-joystick-display/`.
An initial shared-public-lookup variant produced a1519-byte highlight. The
retained source expands the two-list root lookup as observed in native highlight
code, while digit refresh retains its actual public lookup calls. Highlight
then produces2279/2297 bytes. Both versions pass the same source examples; only
the retained variant has current canonical producer receipts. Digit refresh
produces2399/2439 bytes and has20 fewer register/immediate MOV instructions;
MOV memory load/store counts agree. Its alignment bytes are not padded to close
that difference.
Original TU organization and full animation execution remain open. The scene
factory now has reviewed source; see [SCENE_ANIMATION_FACTORY.md](SCENE_ANIMATION_FACTORY.md). The shared sound request source is covered in [SOUND_ENQUEUE.md](SOUND_ENQUEUE.md). No invented register arguments, padding, target-byte source
or comparator relaxation is used.

```bash
scripts/repo-python scripts/test-menu-joystick-display.py
```

The actual VC9 i386 CRT driver uses maintained digit/highlight/binding, lookup,
events and controller/navigation/assignment bodies. It builds synthetic VM lists
and sprites and checks UV/matrix updates, failure canaries, retention of the file
pointer, all20 digits including signed values, missing digits and duplicate IDs.
All seven selections have per-VM event checks, with an explicit complete order
example, callback-before-store checks, a null callback, and callback/execution
changes to selection, root ID and renderer. A full controller run exercises
opening, navigation, assignment, refresh and saving with these real owners.

The sound fixture has now been replaced by the real shared enqueue owner; see
[SOUND_ENQUEUE.md](SOUND_ENQUEUE.md). Scene creation now also uses the maintained VM constructor/reset, allocator,
file binding and four publication owners. The animation interpreter and raw
button polling remain service fixtures. Original-game runtime equivalence, physical controller behavior
and complete product linkage remain open; this driver does not execute the
non-runnable address-anchor harness or embed original game data.
