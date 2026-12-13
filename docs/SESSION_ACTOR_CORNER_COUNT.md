# Weighted session actor record corner query (0040D290)

The complete 407-byte function at 0040D290--0040D426 scans exactly
2000 existing 9F8h record slots of the supplied owner. The entry
receives the owner in ECX, center in EDI and radius on the stack.
The full decode includes the terminal width-weighting backedges
after the main return. Full-text relative and image absolute interior
scans found no exterior references; the next byte is INT3. No incoming
caller, original name or archive attribution has been established.

Skip states zero and three. The width and height at +4DCh/+4E0h
give half extents in extended precision. Round the left/top and
right/bottom coordinates to float. The second corner on the left
uses the rounded top plus height; the second corner on the right
uses the rounded bottom minus height. Those coordinates are not
necessarily identical to the independently rounded opposite edge.
Each pair reuses its unrounded horizontal distance square. Round
the final squared distance and the squared radius to float; an
ordered-greater distance rejects that corner, so equality and
unordered results can select the record. This is a corner query,
not general rectangle/disk intersection. Z is not read.

If any of the four tests selects the record, read the live embedded
VM sprite. A null sprite contributes nothing. The ordered width
thresholds at 8, 16, 32 and 64 give increments 1, 1, 4 and 10;
greater or unordered widths contribute zero. Count each record
at most once. Do not mutate the records or touch slot 2000.

The first incomplete rounding/weighting expression yielded 381
bytes and substituted double constant roles. The corrected scalar
pair capture yields 418 bytes and all five native constant roles.
A float-only distance variant grows to 476 bytes. The selected
shared half-extent and vector-lane source cold-replays **411/407**
with all five roles; native ECX owner and EDI center are retained,
but the candidate uses an aligned EBP frame and different x87
scheduling. Strict extent comparison rejects; no exact credit.

The real VC9 CRT fixture checks all four corner paths, exact reach
equality, negative/NaN radius, NaN position, ordered sprite width
thresholds including NaN, states and null sprites, last-slot and
sentinel exclusion, plus a rounding-sensitive example with Y=0.3f
and height=0.1f. It verifies both derived edge values differ from
the corresponding independently rounded edge, with the sides
selected separately. All examples pass. This is bounded source
evidence, not original-game runtime equivalence.
