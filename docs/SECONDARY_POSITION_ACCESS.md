# Independent position access and subtraction

Three previously unlisted native entries have complete natural C++ source.
The reference position is the existing +97Ch vector, and the actor world
position is the existing state+34h vector at actor+1074h. Both getters
return the embedded vector address rather than a copy or a global owner.
The independent vector subtraction stores X, Y and Z sequentially, each
using the corresponding live input components.

| Native entry | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00406610 | Three-component subtraction | 25/25 | Exact |
| 00406830 | Reference position address | 6/6 | Exact |
| 00407B50 | Actor world position address | 6/6 | Exact |

All three extents are contiguous and end in RET between INT3 boundaries.
Mapped executable E8/E9 and whole-image raw absolute scans find no external
entry or interior reference candidates. Original standalone callers and
nominal declarations remain unknown; existing inline accesses are unchanged.
The independent dynamic input context gives the native EAX receiver for
both complete getters. The initial void-return subtraction had the same instruction sequence and
size but rotated its three private registers. The strict comparison rejected
all nine differing ModRM bytes; the output-pointer return below resolves
that frontier.

The real VC9 CRT fixture checks actual pointer identity, writes through the
returned vectors without altering the neighboring motion records, and
subtraction into an independent result, either input, and the same vector.
No target runtime equivalence is claimed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit get-secondary-reference-position
scripts/repo-python scripts/compare-linked-function.py --unit get-secondary-reference-position
scripts/repo-python scripts/compare-linked-function.py --unit get-secondary-actor-world-position
scripts/repo-python scripts/compare-linked-function.py --unit subtract-camera-vectors
scripts/repo-python scripts/test-secondary-position-access.py
```

### Recover the output-pointer return

The native subtraction owner keeps the result pointer in EAX throughout
all three component stores and returns without changing it. The original
standalone caller remains unverified, so the source interface is a physical
reconstruction rather than an assertion of the historical declaration.
Returning the written vector is the natural output-pointer interface used
by vector math routines; the context now uses this return directly. The
cold primary graph restores EAX result/return, EDX first and ECX second.
All 25 native bytes match with zero linked fields and zero differences.
Both six-byte getters also replay exactly in the same cold graph. The
real CRT fixture checks that independent and aliased outputs return their
actual destination address as well as checking all three components.
