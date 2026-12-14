# Startup infinite-laser steering

The previously unlisted complete owner at 0042C260 spans 391 bytes through
0042C3E6 (RET4), between INT3 boundaries. Mapped executable direct-call/jump
and absolute reference scans found no external entry or interior references.
The original nominal input declaration and standalone caller are unverified.
Do not introduce a speculative dispatch attachment. The infinite-family tag
1 and phase 3 agree with LaserInfiniteInf::Slot04 and Slot08. The existing
list owner and cursor at +48C, initial angle at +46C, startup duration at
+484, first-VM alternate color and flag, and +65C field all have checked
physical offsets. The +24C input angle delta is a physical projection only.

The maintained owner traverses the live list cursor, skips other families
and phases, computes the contact origin at one tenth of the current length,
and subtracts the input angle delta from the saved initial angle before
normalization. Inner contact or the inclusive startup-minus-60 frame gate
sets VM flag 10000h and alternate color FFFF4040h without changing the live
angle. Otherwise it clears that flag, resets +65C and applies the full
shortest angular difference below pi/64, or a float-rounded 0.1 coefficient
above or at that threshold (also the unordered branch). The sum is rounded
before the second normalization call. Cursor advancement reloads the owner
after processing the eligible object, as in the native control flow.
The native third scratch vector lane lacks an established initial value;
the geometry-only provider consumes X/Y, so the reconstructed source supplies
the existing position Z rather than reading uninitialized stack storage.

The selected fresh cold VC9 primary PE/MAP/PDB contribution is **390/391**
bytes with all **11** native linked roles (five calls, four constants and two
owner-global reads), no extras or unbound fields. The first cold source gave
398 bytes; a conditional-expression diagnostic gave 396 and the explicit
small/large correction branch retained-provider diagnostic gave 387. The
cold selected branch retains the native angle store/reload but differs in
aligned frame and register scheduling. Strict complete-extent comparison
rejects; no exact credit is assigned. Existing real polar, angle-difference,
normalization and geometry providers are linked rather than substituting
address-only calls. The pre-existing polar provider contains the real paired
x87 operation; this new owner adds only natural C++ and no assembly or code
padding. The geometry provider itself is not independently exact.

The actual VC9 CRT test links those providers and uses the geometry-only
contact test with a real reference projection. It exercises an empty list,
three-node traversal with a skipped family, a skipped phase, pre-cutoff and
inclusive cutoff, inner contact, grazing and no contact, the displaced test
origin, full small-angle correction, reduced negative and threshold-equal
corrections, wraparound, alternate-color and flag preservation, and cursor
completion. The unused stateful contact boundary asserts if called. These
are source-semantic tests, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit steer-startup-infinite-lasers
scripts/repo-python scripts/compare-linked-function.py --unit steer-startup-infinite-lasers
scripts/repo-python scripts/test-session-laser-steering.py
```
