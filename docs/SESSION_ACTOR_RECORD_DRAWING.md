# Session actor record drawing

The independently reviewed native 0040A150 worker draws one of six
record lists at owner +14h. The record's world position at +4BCh is
converted to its embedded animation VM position (+42Ch) with X+32+192
and Y+16, preserving Z. When the VM's bit 29 is set, AddAngles applies
pi/2 to the record angle, sets VM dirty-rotation bit 2, and stores Z
rotation. Draw through the current global renderer, ignore its result,
and read the live successor at +538h after drawing. Empty lists return
one without a renderer call.

0040A130 draws all six layers in ascending order. The native 0040A220
callback, registered at draw priority 31 by InitializeSessionActorFiles,
skips the same six-layer traversal if the dialogue owner exists and
its +60h flag word has bit 2 set. Both return one. These are distinct
complete 25- and 44-byte owners; the raw interior-reference review and
adjacent INT3 establish both extents. The source does not claim a
registration for the separate 0040A130 entry.

The selected cold comparison graph includes the maintained
DrawSceneAnimationVm and normal-COFF AddAngles, plus an independent
record-layer input and callback-pointer context. The first worker
candidate had 166/151 bytes; direct embedded-VM field assignments
reduce it to 163/151, with all seven native linked roles. The native
EAX owner / ECX layer placement is reversed in the candidate, and the
renderer argument remains private ECX rather than stack. The two
wrappers have complete 25/25 and 44/44 contributions, all one/two
field offsets and two register-encoding differences each. Neither
argument-order control nor direct field access changes the wrapper
differences. The strict receipt-bound comparisons reject the worker
extent and report mismatch for both wrappers. No exact credit.

The focused real CRT fixture checks empty and populated layers, all
six layer ordering, translated positions, conditional rotation using
the real AddAngles, unchanged rotation when the flag is clear, dialogue
suppression, ignored renderer result and live successor/renderer changes
after a draw. The renderer is an observation boundary in this fixture,
not a replacement production implementation. This is bounded source
evidence, not an original-game runtime equivalence claim.

## Complete registered update callback (0040A1F0)

The native initialization at 00409530 installs 0040A1F0 at update
priority 21. The previous 0040A20E inventory row was only the internal
fallback tail. The two conditional branches enter that tail from within
the complete 40-byte function, with no raw exterior interior call/jump
or absolute reference. Replace the fragment's inventory address with
the complete registered boundary 0040A1F0--0040A217; this does not add
an extra function candidate.

The callback loads the dialogue owner's +60h flag word and tests bit
zero of (flags >> 2) | flags. If either bit 0 or bit 2 is present it
returns one without touching the record owner. Otherwise it calls the
maintained 0040A020 pool update and returns that result. The pool's
different bit 1/bit 10 conjunction is an inner tick-suppression
condition, not the registered callback's gate.

The selected cold graph links the registered callback pointer with the
complete record-tick context. The 40-byte callback is exact. An earlier graph
with only the pool and tick owners made LTCG pass the pool's owner in EDI, which
differed from the target's ESI in three bytes. The pool pass itself
(`update-session-actor-record-pool`) is now 265/265 bytes with 83 of 86
instructions aligned: the remaining difference is where the two pushes and the
record pointer load are scheduled between the list clears. The real-CRT callback
fixture links the actual pool update, observes the tick boundary, checks both
outer gate bits, the inner pause combination, the 2000-slot sentinel, list
order, live count, and timer advancement. All examples pass. It is not a claim
of original-game runtime equivalence.
