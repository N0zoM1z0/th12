# Standalone Stage presentation controls

Three previously unlisted complete adjacent native owners follow the Stage
script marker seek function and precede the primary Stage activation. All
three have immediate INT3 neighbors. Full mapped executable E8/E9 scans and
whole-image raw absolute scans found no external entry or interior reference
candidates. Their original standalone callers, names, authorship and source
partition remain unknown. No existing inline use is replaced by a speculative
call.

| Address | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00405650 | Set accent and two vectors | 65/65 | Exact |
| 004056A0 | Start draw count | 11/11 | Exact |
| 004056B0 | Stop draw count and release two animation IDs | 39/35 | Nonexact |

The existing Stage allocation has draw count, tint and accent at 2770h,
2774h and 2778h. The first entry sets accent to one, copies three raw words
from its first vector to 277Ch, then copies the second vector to 2788h.
These are named only by their physical role; the independent standalone
caller's higher-level purpose is unverified. The second entry writes only
one to the draw count. The third captures the animation ID at 35F8h,
clears the draw count, invokes the actual ReleaseSecondaryAnimation
provider, then reloads the second ID at 35FCh and calls the same provider.
It does not clear the IDs or tint, nor does it add a null guard.

The selected dynamic Stage producer retains both actual release and lookup
providers. The first two complete primary PE/MAP/PDB owners replay exactly
with zero linked fields. The 39-byte stop owner has both native REL32 roles,
but receives its Stage in EAX rather than native ESI and needs four extra
bytes of save/move/restore. Strict complete-extent comparison rejects it.
No exact credit is assigned to stop.

The focused real VC9 CRT test uses the maintained control, release and
lookup sources. It checks all other Stage bytes, raw signed-zero/NaN and
infinity payloads, a second vector aliased to the newly published first
vector, count changes, both lists, related-VM flags and the protected-child
marker, and a missing first ID. Both ID words remain unchanged. This is
source protocol evidence, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-stage-presentation-accent-vectors
scripts/repo-python scripts/compare-linked-function.py --unit set-stage-presentation-accent-vectors
scripts/repo-python scripts/compare-linked-function.py --unit begin-stage-presentation-count
scripts/repo-python scripts/compare-linked-function.py --unit end-stage-presentation-count
scripts/repo-python scripts/test-stage-presentation-control.py
```
