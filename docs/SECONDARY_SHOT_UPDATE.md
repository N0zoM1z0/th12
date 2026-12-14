# Secondary shot update

The reviewed native owner at 439B10 spans 903 bytes (290 decoded
instructions), receives the reference owner on the stack, and returns
zero. The two actual callers at 437560 and 4375D5 lie in the larger
UpdateSessionReferences owner, which is still open. No artificial
runtime dispatch attachment is introduced.

UpdateSecondaryShots in SecondaryShotUpdate.cpp operates on the
existing 256 records at owner+A58h, stride 78h. Active shots clear
the hit flag before invoking the descriptor's update callback with
the actual owner and shot inputs. The native Cartesian/polar motion
step and existing composition provider run before resolving the
primary animation in the two renderer lists. Missing primary
animations clear the active state, mark the auxiliary animation and
its eligible related nodes for release, then clear both IDs.

Type 2 bypasses quad culling. Other types build the native animation
quad before the ten-frame grace-period test. The four individual
corners use strict playfield edges (32,416) by (16,464), and type 3
has the additional world-position retention test. The original
rejection path retires only the primary ID and clears the active
state; the auxiliary ID is deliberately not cleared there. Retained
shots publish the translated primary and auxiliary VM offsets, clear
missing auxiliary IDs, apply angle/dirty flags when requested by the
VM, and advance the existing timer. No target code bytes, new inline
assembly or explicit padding are used.

The selected incremental PE/MAP/PDB graph links the real motion,
quad, lookup, release and timer sources, including the existing
polar and angle primitive providers. Fresh primary and relevant
supports were compiled; unchanged compatible objects were reused.
The complete primary contribution is 923/native903 bytes, all 25
native external reference occurrences mapped and no extra fields.
Nonexact; no cold receipt or original-game runtime equivalence claim.

The focused VC9 i386 real-CRT test executes the actual motion
composition, angle/polar primitives, geometry builders, registry
lookup, release and timer sources. It exercises inactive and last
slots, hit reset before callback, primary/auxiliary positions and
rotation, strict quad edges, retention with a single corner inside,
grace time, types 2/3, distinct primary-missing and offscreen
cleanup, related-node release gating, radial motion and fractional
time scale. The descriptor callback and VM allocations are fixture
inputs. The test passes; this does not establish whole-game
equivalence or malformed-input safety.

## Restore the fixed record countdown tail

The native loop advances its two record cursors and decrements the fixed
256-entry count at the common tail, including inactive, missing-primary
and offscreen records. Express the traversal as a do/while whose condition
advances the record and decrements the count. Every existing continue
path therefore goes through the same iteration boundary; no active-state
snapshot or new guard is introduced.

A fresh selected cold VC9 primary PE/MAP/PDB contribution is **917/903**
bytes (previous cold baseline 923/903), all 25 external roles mapped,
with no extra or unbound fields. A nonzero for-loop countdown alone
gave 921 bytes; late motion-pointer capture and explicit zero/flag
locals did not improve the selected result. The native unaligned 40h
frame still differs from the aligned 3Ch frame, and the full extent
comparison rejects. No exact credit is assigned. The first cold retry
timed out during dependency compilation; the separate selected cold
build completed and its receipt verifies.

The real VC9 CRT fixture passes the additional live-record mutation
case: slot zero activates slot one and deactivates slot two, missing
primary and culling paths advance, the final slot is visited, and
inactive state remains untouched. An initially full 256-entry bank
visits each still-active record once in order, with the deliberate
callback-deactivated slot skipped. Existing motion, geometry, release
and timer cases also pass. Original-game runtime equivalence remains
open.
