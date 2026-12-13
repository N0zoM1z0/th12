# Reference emitter motion workers

The separate orbiting worker 00438D70 and trailing worker 00438E80
operate on an individual emitter at the +8 physical projection already
established by SessionReferenceActive. Their shared global owner is
4B4514. The nominal class and callback installation remain open; the
preceding small wrappers call the complete workers.

## Orbiting emitter (00438D70)

The owner tail's offsetSet selects a radius of 64 or 24. Calculate a
polar pair using the current emitter angle, truncate each component
multiplied by -128, and subtract it from the live reference's quantized
position. Advance the angle by the native float-derived double constant
0.10471975803375244, rounding before normalization. X below -6600h or
above 6600h is wrapped by CC00h once, sets refresh, and sets wrap flag
bit zero. A return inside the interval after wrapping refreshes the
position and clears only that bit; equality is inside. Other flag bits
remain unchanged.

The newly reviewed complete 255-byte extent has four return paths,
the direct 00438D60 wrapper and adjacent INT3. The raw exterior
absolute/direct-relative review found no interior inbound candidates.
Origin remains indeterminate. Selected cold comparison has a 258-byte
candidate and all ten native linked fields; radius branch ordering,
the live reference reload and register save/restore schedule differ.
Strict extent rejects.

## Trailing emitter (00438E80)

Only emitter index zero, non-focused owner state and an ordered
absolute current X or Y velocity greater than 0.001f update the shared
angle. The target comes from atan2 of the previous velocity, not the
current velocity. Normalize the native angle difference; below pi/16
snap to the target. Otherwise recompute the difference and use a third
of the step below pi/4 or a fifth otherwise. Normalize the step, add
the shared angle, and normalize again. All emitters then add the live
indexed polar angle to the shared angle, normalize, store it at A8h,
and compute their quantized X/Y using the matching radius. The
trailing worker does not update the orbit wrap/refresh flags.

The 495-byte native worker has 20 fields, including two distinct
branch-local normalization sites. The selected cold candidate is
459/495 with 19 native roles, no extra roles, and real private EDI
receiver. The two branch-local calls merge and the native aligned
frame is absent. The 487-byte diagnostic used an inline x87 integer
conversion instead of one native CRT call; the selected source
retains both rounded integer captures. The initial 448-byte control
had the same merged normalization. Neither worker is exact.

The focused real-CRT test links the maintained angle difference,
normalization, and unchanged polar provider. It covers both radii,
positive/negative wraps, equality and refresh-bit transitions, the
movement threshold, snap and two turn bands, nonzero emitter index
and focus-indexed polar settings. It is a source protocol test, not
an original-game runtime equivalence claim.

## Direct movement adapters (00438D60 / 00438E70)

Both adjacent eight-byte owners contain a direct call to their own
movement worker, zero the integer result and return without a separate
stack argument. Complete boundary review retains their distinct native
addresses and found no exterior interior raw references. The original
callback installation is still unverified; these are source-named
adapters, not a claim of recovered registration data. The actual motion
workers and math providers participate in the selected linked graph;
both cold comparisons bind the sole REL32 and every byte with zero
differences. The real-CRT fixture also calls each adapter, checks its
zero result and observes the respective movement update.

## Worker replay with the actual adapters

The primary worker recipes now select the actual two adapter source
owners and their independent probe, rather than the direct worker
probe. The fresh primary cold graph gives 255/255 and 465/495, with
all ten orbiting roles and 19/20 trailing roles. The trailing prologue
recovers the native EBP/ESP realignment and 14h local frame. The
orbiting graph has the native radius selection and save schedule but
retains a 0Ch frame instead of 10h, and moves the live reference reload
ahead of the first CRT conversion (three shifted field offsets).
Strict comparison rejects the orbiting field layout and trailing
extent. Using a three-component local or rescheduling the quantized
assignments did not improve the orbiting layout; volatile step captures
reduced the trailing extent to 454 with no additional role. Preserve
the prior natural source and the better actual caller context.
