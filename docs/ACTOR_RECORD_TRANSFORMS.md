# Actor record transformation and motion hooks

## Mesh-dependent record conversion (0041B1C0)

The complete reviewed 720-byte state hook first executes the primary runtime
VM (global runtime+1BCh). It captures the record pool at files+64h and scans
exactly 2000 records with stride 9F8h, not the final sentinel. Only active
records in state one participate. The complete squared XY distance is rounded to float, while meshProgress
minus 32.0 and its square retain wide x87 precision (the constant is an
eight-byte double).
Outside includes the squared-distance equality case; the inside/outside
marker is the record word at 540h.

An outside marked record resets the VM, reattaches the sprite selector and
record pointer, sets descriptor 3 and maps variants 1/3/other to 6/13/2.
An inside unmarked record first queues positioned sound 40, then sets the
marker and descriptor 27 and maps 6/13/other to 1/3/0. The outside extent
is taken directly from descriptor 3; the inside extent is descriptor 27's
live extent multiplied by the double representation of float-rounded 1.2.
Both paths call the real preserving script binder. Native flag 10h is
cleared before the outside binding and after the inside binding. The
two five-entry cleanup switches share four destinations; mode two has
distinct native continuations. The cleanup script is the variant pair,
table entry, -1 with the flag set, 16 or 6; an unrecognized mode preserves
the previous script. Each changed record notifies callback event 2 before
storing the event word. Other records are untouched.

The selected cold graph uses the real VM reset, preserving binder, sprite
selector and positioned sound provider. It yields 696/720 bytes; all 21
external roles and 12 local table fields decode, including the distinct
native constant and descriptor offsets. Strict extent comparison rejects.
The private VM reset/binder inputs, cursor and switch/epilogue arrangement
remain open.

## Reference and record motion (0041AE20)

The complete 452-byte state hook reads the move-reference gate at 23Ch,
radius at 24Ch and motion scalar at 258h. Gate one captures the existing
reference position, forms the actor-minus-reference vector, sets its Z to
zero, normalizes in place, scales by the motion scalar and quantizes the
result through the real reference service. It then scans the same 2000
records. Active state-one records whose descriptor's live script is 38
get the negated motion speed at 4D4h and a velocity pair of their existing
angle at 4D8h; Z and angle remain unchanged. The ordinary cleanup service is called
only within the strict squared half-radius threshold.

The selected graph uses actual quantizer, polar pair and record cleanup
sources. Its initial complete cold candidate is 418/452 with all eight
external field roles bound, and strict extent comparison rejects.
The stack snapshots, private helper inputs and x87 scheduling remain open.

## Focused source fixture

`scripts/repo-python scripts/test-secondary-actor-record-transforms.py`
passes with the pinned VC9 i386 real CRT, real reset, preserving binder,
sprite selector, sound queue, quantizer and established polar helper.
Vec3 normalization forwards to the runtime D3DX9_40 export. Controlled
interpreter and cleanup service boundaries record the calls; the fixture
does not execute the entire original interpreter or cleanup factory.
It covers all five cleanup modes plus the default, both conversion
directions and variant maps, equality, sound pans, event ordering,
repeated updates, inactive/state-two records, the last live record and
untouched sentinel. Motion checks the reference gate, quantized
coordinates, velocity, descriptor filter and strict half-radius boundary.
This is not an original-game runtime equivalence claim.

### Preserve speed, angle and vector snapshots

The negative scalar is stored at record+4D4h (speed), not +4D8h (angle).
The two pushed arguments to the existing polar pair confirm the captured
negative speed and live original angle. The revised fixture exercises
three distinct angles and checks both generated components, negative
speed, unchanged Z and the untouched filtered records.

An ordinary by-value vector subtraction helper recovers the native
225-byte reference-motion interval, including the intermediate Z
subtraction followed by the explicit zero. The initial helper and
float-rounded radius-square control gave 458/452. Retain one scalar
local for movement, negative speed and radius, and compare the two
squared expressions without rounding radius squared separately. The
selected cold candidate is **446/452**, all eight roles bind, and the
real-CRT fixture passes again. Native stack slot placement and final
x87/loop scheduling remain open; strict extent rejects.

### Recover the VM-tail cursor and unrounded XY comparison

The native loop advances the record base and a separate cursor at
record+49Ch (the VM event callback). The typed cursor now names its
actual selector/context, position, extent, state, conversion marker and
descriptor/variant offsets. Both reset calls use the VM at cursor-494h;
the post-binding event reads the callback from the same live cursor.
This is a projection of the existing record, not an additional object.

A float-local difference control gives 728/720 but rounds XY separately
and expands the frame to 10h. Double-local controls restore unrounded
differences but retain an aligned prologue (712/720). The direct squared
expression, captured radius/extent and shared case destinations restore
the actual unaligned 8-byte frame and EBP record / EDI VM-tail / ESI VM
register roles. Selected cold **708/720**, all 21 external roles and
12 local fields. The native unordered-aware x87 comparison branch also
agrees. Case placement and scalar/counter stack homes remain different;
strict extent rejects. The real-CRT fixture passes the complete
conversion and motion protocol again.


### Correct the distance rounding and recover the positioned-sound ABI

The native FPU sequence at 0041B20A–0041B248 loads Y and X deltas
without individual float publication, computes their squared sum, and
stores that sum to a float before comparing against the wide squared
radius. The previous source instead rounded the radius before squaring.
Use the native rounding point and retain the scalar for the later extent
publication. The source fixture now distinguishes a squared sum just
below 100 which rounds to 100, and a wide negative radius just beyond
-32 which must not round to -32 before squaring.

Keep the actual UpdateSessionActorRecordControls caller of
QueuePositionedSound in the selected graph so that sound 40 is not
constant-specialized away. Its native EAX sound-ID and stacked horizontal
offset return in the complete mesh owner. Capture the post-binding
descriptor cleanup mode and cleared live flags for the inside case two;
advance both record cursors before decrementing the loop counter. These
are ordinary C++ changes.

The previous rounding variant reached 720/720 after adding the actual
sound caller and capturing live flags, but it still had the wrong
rounding point. The selected corrected cold candidate is **716/720**;
all 21 external roles and 12 local table fields decode with none missing
or extra. The native 8-byte frame, scalar float publication and wide
radius comparison are recovered, along with the memory decrement at
the loop tail. Remaining differences include the scalar/counter stack
homes and the placement of the shared cleanup table case. Strict extent
comparison rejects; no exact credit. The full real-CRT transformation
and motion fixture, including both new rounding edge cases, passes.
