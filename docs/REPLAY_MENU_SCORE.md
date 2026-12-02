# Replay menu score and name initialization

InitializeReplayMenuScore at00433A30 has complete ordinary C++ source. Its
380-byte native extent contains377 code bytes and3 internal alignment bytes;
the independent boundary review covers both ends and references. Original
nominal classes, authorship and production translation units remain unknown.
The native private receiver is ESI, with RET0; the source uses an ordinary
stdcall receiver which VC9 LTCG promotes without an ABI workaround.

## Score insertion and stage selection

When stage==7 and the captured menu's recording-completed word1F4 is nonzero,
the function selects asset-table row8 and publishes stage8 followed by next
stage8. It passes the selected character's score block at workspace+
`(primary*2+secondary)*45F4+8` to the actual InsertPauseContinueScore431B90.
The six character blocks have stride45F4; each score block starts at8.

After insertion it tests the fresh stage and the same menu's completed word
again. The condition is still **stage==7**, not8. Only that condition selects
asset row7 and publishes stage7/next7. An ordinary successful or failed call
following the initial stage-eight publication therefore retains8. Do not
replace this with unconditional restoration or a test of cached state.

A negative result writes1 to menu word1F8 and returns without changing either
selection or the name. There is no rollback around insertion: an exception
retains any initial stage/asset publications and leaves initialization undone.

## Name-entry initialization

A nonnegative result sets first count25/wrap1, then selects the returned place
with the count-sensitive clamp. It selects second0 using that selection's
**old count**, and only then sets second count91/wrap1. Existing previous,
depth, saved selections and exclusions are retained. A negative old second
count can therefore produce a negative current value before count becomes91.

The function reloads the global workspace after insertion and copies its
lastName1E9C0 into menu name2CC. It publishes length0, compares against the
eight-space default, and moves the actual second selection by-1 for a
nondefault name. The backward scan of the first eight bytes removes trailing
spaces from the reported length; it does not modify the copied string. Last,
it publishes length0..8 and clears1F8. The initial menu receiver remains
captured even if an observed dependency changes global state.

## Selected comparison and runtime examples

The selected primary-source recipe uses actual normal-COFF score insertion,
actual selection helpers and an independent dynamic-input probe. Complete
PE/MAP/PDB ownership and all17 native external fields are reviewed. The
comparison image contains unresolved-symbol data anchors and is never run.
The final cold result is380/native380 with all17 fields decoded and bound.
Strict comparison retains exactly2 byte differences at offsets74/77: the
score-block address uses LEA/push ECX where native uses EAX. The other378
bytes, including alignment and both full boundaries, match after exhaustive
binding. This remains nonexact and does not enter matches.csv. A typed six-
record workspace projection retains the same result as the raw stride view;
do not repeat this unchanged type substitution or force a register.

`test-replay-menu-score.py` builds two actual CRT-linked i386 executables:

- Twelve four-TU cases run the actual insertion, actual selection and actual
  CRT clock. They compare the complete2E0 menu and complete1E9D0 workspace,
  checking rank0/middle/tie/9/rejection, signed negative scores, both completed
  stage7 results, incomplete stage7, old count0/negative and empty/partial/full names.
  The newly written timestamp is checked against the real before/after clock;
  all other record bytes, shifts, selected block, completion75 and untouched
  padding are compared explicitly.
- Six three-TU observation-boundary cases replace only score insertion. They
  check return30 clamping, negative failure, fresh completed/stage reads,
  replaced workspace, old negative-count movement and exception publications.
  This fixture is separate from the actual-insertion executable and supplies
  no native acceptance evidence.

These synthetic examples do not prove original-game runtime equivalence or
close the native executable's global-data ownership.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-replay-menu-score
scripts/repo-python scripts/compare-linked-function.py --unit initialize-replay-menu-score
scripts/repo-python scripts/test-replay-menu-score.py
```

The reviewed later state handler433BB0/3284 calls this initializer from mode13
after score publication and before its first-timer reset. Word1F8 then chooses
mode18/name entry on success or mode14/menu creation on failure. Its other
required [exit helper4339C0/101](REPLAY_MENU_EXIT.md) is now complete cold exact.
It sets mode19, resets the first timer inline, signals background event1 then
fresh menu event1, and restores the saved time scale after both callbacks.
The [state handler now has complete nonexact source](REPLAY_PAUSE_MIDDLE.md);
its caller context does not refresh this initializer's independent exact status.
