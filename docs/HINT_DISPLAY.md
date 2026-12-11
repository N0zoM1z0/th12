# Hint publication and display

The complete reviewed owners4237E0/1768 and423ED0/681 are supplied in
HintDisplay.cpp, extending the previously restored Hint/Tips parsing and
list lifetime package. The physical owner view covers 1A8h: elapsed10h,
baseElapsed14h, the two eight-entry list banks18h/78h, previousBaseD8h,
ten VM IDs atDCh, positions104h, widths17Ch and ring cursor1A4h. This
projection does not assert the original nominal class or full ownership.

## Publication

Each list link captures its successor before any call. A zero or matching
base decrements count; a nonpositive count publishes even when the current
base differs. The current ring slot's old VM and related list are marked
for release, and its ID cleared. Increase the Hint y by scale*8. Select
script cursor+4 for scale<=1, cursor+14 otherwise, using the actual runtime
text file, allocation, BindScript, primary-back publication and lock9.
Position is translated by +32/+192 horizontally and +16 vertically.

The low branch searches both VM lists inline and uses height15. Medium
scale<=2 uses the real ID lookup and truncates scale*15 to the size byte.
The high branch uses the same large-script family and size30. Missing
lookup clears the stored ID but does not introduce a safe early return
that the native function lacks. Both size bytes49Ch/49Dh are assigned.
The real scale tween receives duration8, mode4, equal initial components
(scale or half scale), and target (initial*1.5,0).

Alignment0 records the VM offset and calls the centered formatter;
alignment1/2 adjusts recorded x by plus/minus half text width and uses
positioned/right-aligned text, respectively, updating the two alignment
bits. Invalid alignment skips these branches. All paths set the record's
color, clear live alpha, set VM integer0 to time and integer1 to original
alpha, advance the ten-entry cursor, unlink and delete the Hint record.
The native format string is passed unchanged to the real text providers.

## Frame update

A changed current base clears baseElapsed. The actual publication owner
consumes the current stage's primary bank. Capture reference coordinates
translated to the same display space, then examine all ten VM IDs. Missing
VMs clear their slots. A nonzero alpha tween duration skips the opacity
write (the decompiler hypothesis putting the quarter-alpha operation in
this branch is incorrect). Within both half extents use the low alpha
byte divided by four. In the horizontal or vertical 32-unit fringe,
interpolate using signed integer (alpha*3)/4 and 1/32; elsewhere restore
the low alpha byte. The VM height*scaleY product is rounded to float
before computing the vertical half extent. Both elapsed counters advance.

## Selected native comparison

| Owner | Native bytes | Cold bytes | Candidate/native external fields | Diagnostic differing positions |
| --- | ---: | ---: | ---: | ---: |
| PublishReadyHints | 1768 | 1709 | 63/65 | 1601 |
| UpdateHintDisplay | 681 | 620 | 11/14 | 599 |

All candidate fields are role-bound. The publication candidate shares two
constants across large-scale branches; the update candidate shares two
32.0 constants and one renderer load. The complete receipt-bound strict
comparison rejects both extents. These are source-presence checkpoints,
not exact acceptance or a runtime-equivalence claim. The actual VM
allocation, bind/publish, lookup, tween and all three text formatter bodies
participate in the diagnostic build; unresolved lower anchors must not
be executed. No assembly, artificial alignment, or padding was added.


## Recovered physical lifetime and registered callbacks

Four independently bounded entries in previously untracked gaps now have
source. Complete decoded extents, INT3 neighbors and whole-file raw absolute
and executable direct-branch interior scans were reviewed; no exterior
interior candidate was found. Origin remains indeterminate. The constructor
423380/241 is called by423765. It clears1A8h bytes, ORs flag2, resets both
eight-entry sentinel banks with payload=self and zero next/previous, and
publishes the singleton at4B44EC. Ordinary fixed-bound C++ loops produce the
actual unrolled native stores without source padding. Pause423560/30 has
separate null checks for the update and draw chains; original incoming call
remains open. The actual setup owner423480 publishes update424190 at4234BE
and draw4241A0 at42351B, with priorities26/53.

| Owner | Native/cold bytes | Result |
| --- | --- | --- |
| ConstructHintDisplayOwner | 241/241 | Exact, both external fields |
| PauseHintDisplay | 30/30 | Exact, zero fields |
| HintDisplayDrawCallback | 6/6 | Exact, zero fields |

The native frame owner returns one in EAX after incrementing both counters
(424166), correcting the original decompiler's void hypothesis. The real
fastcall update callback returns that value. Recompiled the affected primary
and entry probe and relinked with retained unchanged support objects. In
this corrected callback context the full publication owner is1780/native1768
(63/65 fields,1640 shifted positions differ), frame owner634/native681
(12/14 fields,594 shifted positions differ), and callback7/native10
(one role-bound call). All candidate fields bind; private owner argument
placement remains open. These are incremental diagnostics, not new cold
exact receipts. The actual setup, persistence writer, destruction and
factory still require source; no whole-product closure is claimed.


## Complete construction/registration and destruction path

Five more previously untracked gap owners are recovered in
HintDisplayLifecycle.cpp: 423480/223 initialization, 423580/362
destruction, 423750/69 factory and 4237A0/18,4237C0/18 storage release
wrappers. Their linear instructions, adjacent INT3 and whole-file direct
branch and absolute interior candidates were reviewed. The factory calls
constructor423380 and registration423480; its failure and both wrappers
call destructor423580. Original incoming references to the factory and
wrappers remain open. Nominal origin is indeterminate.

Registration allocates two real chain elements, resets their actual
three-word link and callback fields, sets flags, registers priorities26
and53, stores both elements, and clears elapsed10h. Runtime byte1EAh
nonzero selects actual auto (both banks) and user (primary-only) file loads;
both results are ignored. It returns0. The factory allocates1A8h and
constructs the owner before registration; a nonzero return takes the
null-tested destruction/storage release path.

Destruction captures each chain and manager before its null check and
removes it through the actual locked chain service. The renderer is
captured after both removals. Each of ten IDs is searched through both
actual VM lists, the VM and conditional related links are marked for
release, and the ID cleared. Runtime hint mode2 calls real SaveHintText
before ClearHintLists; the singleton is cleared last. No list-head reset
or extra safety fallback was inserted. The unguarded wrapper returns
the now-invalid original allocation address; the guarded wrapper accepts
null without freeing.

| Owner | Native/cold bytes | Strict result |
| --- | ---: | --- |
| InitializeHintDisplayOwner | 223/223 | Field-offset rejection |
| DestroyHintDisplayOwner | 362/362 | Exact (23 fields) |
| CreateHintDisplayOwner | 69/57 | Extent rejection |
| DestroyAndFreeHintDisplayOwner | 18/18 | Exact (2 fields) |
| DeleteHintDisplayOwner | 18/18 | Exact (2 fields) |

The targeted cold graph contains actual constructor, registration,
removal, loader/writer, display callback, animation, text and tween
providers. All three exact rows replay their complete PE/MAP/PDB
contributions with zero differences. The selected build completed and
wrote its receipt despite the outer tool deadline; comparison consumed
that actual persisted receipt. No product integration or original runtime
parity claim.


## Focused full-lifecycle source execution

`scripts/test-hint-display-lifecycle.py` links the maintained loader,
writer, lifetime and display code against the real VC9 CRT, Win32 file
operations, actual chain registration/removal, VM allocation, binding,
publication, lookup, three formatters and tween setup. The fixture works
inside its own ignored build/tests/hint-display-lifecycle directory. It
never writes a game or user hint file. The script-interpreter call supplies
a synthetic test sprite, the lower text adapter records the actual formatted
text and position arguments, logging is ignored, and the unused archive
path asserts if entered. These are test-only observation boundaries;
production implementations remain unchanged.

Passing checks: actual factory/singleton and sentinel layout, both priority
registrations and callback values, pause flags, unmatched positive count,
three scale/script/font and alignment branches, native text x calculations,
old VM/related-link release, actual tween endpoints and VM color/time/alpha,
five distance/opacity regions, missing ID clearing, active alpha-tween skip,
base/counter behavior, ten-slot wrap, destructor chain removal and VM marks,
mode2 auto/user loader banks and real conditional persistence. All twelve
critical-depth bytes balance. The initial fixture had assigned the related
node at the wrong physical field; corrected to the actual drawNode.next
(14h) and verified the related-child release mark. No original-game runtime
parity or full GDI glyph output claim.


## Factory and registration ABI refinement

The initialization flag values are captured before callback/context writes
and committed afterward, as in the native ordering. The factory's nonzero
initialization path directly tests the owner, invokes its real destructor
and releases storage rather than calling the separate deletion wrapper.
An ordinary-COFF diagnostic caller retains the actual three-stack-argument
LoadHintText interface across the registration graph; it does not replace
the loader or manufacture an alternate register declaration.

Selected incremental VC9 links recover all five complete native owner
extents: initialization223/223 (11 fields), factory69/69 (5), destructor
362/362 (23), and both release wrappers18/18 (2 each). All candidate
fields role-bind and the complete normalized positional comparisons are
zero. The full selected cold producer was interrupted at link time by
the command deadline, so no new exact rows or refreshed receipts are
claimed. Historical three exact rows remain; the two improved frontiers
require an official completed cold replay before acceptance. The existing
full Hint lifecycle source fixture passes after these changes.


## Selected cold acceptance of registration and factory

The previously zero-difference incremental candidates now pass a fresh
official selected cold build. HintDisplayCreation retains the real
constructor, both callbacks, registration/removal, text parser, record
lifetime, keyword tables, resource loader and persistence providers,
alongside the independent ordinary-COFF loader ABI caller. Only deeper
animation/GDI dependencies outside the accepted owners are omitted.
InitializeHintDisplayOwner423480 replays all223 bytes and11 fields;
CreateHintDisplayOwner423750 replays all69 bytes and5 fields, both with
zero differences. Only those two units use this reduced producer; the
other lifetime exact units keep their prior full recipes. Neither the
transitive diagnostic anchors nor the reduced graph are executable game
closure. The actual full lifecycle source fixture passed at the previous
source checkpoint; this change only affects the selected match graph.
