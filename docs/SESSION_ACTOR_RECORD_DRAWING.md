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
