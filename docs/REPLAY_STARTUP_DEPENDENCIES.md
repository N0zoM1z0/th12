# Replay startup settings and value dependencies

The complete43AE80 startup review exposed three unsourced owners required by
its recording/playback paths. They now have ordinary source over independently
asserted physical views. Their existing boundary reviews cover every byte and
reference; original nominal types, authorship and production TUs remain unknown.

## Settings snapshot423250/137

ReplaySettingsSnapshotView is exactly3Ch, matching the block copied between
runtime24 and replay payload18. Initialize zeroes the complete block, ORs100h
into flags38, writes DWORD00=120001h, sets thresholds16/18 to600, copies all18
bytes of g_JoystickBindings into04, assigns the observed byte defaults and sets
28/2C to INT_MIN. Unknown fields remain zero. The runtime test also compares
four guard bytes beyond3Ch.

The native entry does not return this. The source therefore uses a void
Initialize member invoked by an ordinary inline constructor. An earlier
out-of-line constructor with two artificial halfwords at00/02 emitted150 bytes,
including a return-this MOV and separate word stores; that model is excluded.
A single observed DWORD field and void initializer retain natural C++ semantics
without a fake ABI declaration or manufactured return. A bounded equal-size
control with implicit binding assignment still differed in105 bytes. Retaining
the observed thresholdY dependency on thresholdX and expressing the complete
binding copy as memcpy gives a complete137-byte primary PE/MAP/PDB owner with
all6 fields and every byte replaying zero in a fresh cold build. This is exact
codegen, with origin and original nominal declaration still indeterminate.
Startup's outer payload constructor calls this member before zeroing the
whole70h payload.

The original initializer consumes its receiver in ESI and has plain RET, as
confirmed by both its full body and startup43AF0C/43AF0F. Ordinary C++ member
syntax must not be mistaken for a native ECX receiver. The source-level calling
convention is subject to the observed LTCG transformation.

## Value queue422E80/153

SessionValueQueueView has three signed values, count0C, phase10, reset14 and
lastMatch18, total1Ch. Push ignores nonpositive input entirely. A positive input
clears reset, then does nothing else when the third slot is occupied. Empty
first/second slots receive the value and count/phase1 or2. Filling the third
sets count/phase3. Three equal values set lastMatch and return that value;
three distinct values set lastMatch=-1 and return-1.

The remaining pair cases call actual RotateSessionValueAnimations, then reload
value1 into value0, clear value2, set count2/phase4 and store the incoming value
in value1. Return0 does not mean no state change. lastMatch is retained in that
rotation path, including a callback's replacement. No three-field direct restore
can replace startup's three Push calls to the same queue.

The original queue entry consumes ESI receiver and EDI value and has plain RET;
startup loads those registers before43B2D2/43B2DA/43B2E2. A previous calling-
convention ledger annotation incorrectly described the ordinary source thiscall
ECX/stack-value/RET4 boundary as native; it is corrected without changing source
or prior comparison evidence. No register input is manufactured in the source.

## Animation rotation421A60/219

The captured host's slots start54B8, stride4B4, with cursor6788. Four physical
slots are represented; ordinary cursor0..2 selects slots1..3. It selects
cursor+1, advances the local index before event9, wraps at4 to1, repeats for7,
then signals8 in the third slot. Each event reads a fresh optional callback,
invokes it first, writes the signed event word3C4, then calls actual interpreter
455630. Callback and execution exceptions preserve their completed prefixes.

The final cursor uses a fresh read from the **captured host** and signed
`(cursor+1)%3`. Replacing the global host does not substitute a different
receiver. The source uses ordinary post-increment indexing and a file-owned
Notify helper for callback then event storage, consistent with AnimationVmEvents.
Execute remains a distinct operation. No register or stack padding was introduced.

A bounded combined Notify+Execute helper emitted219 bytes but retained54
differences: it delayed the index increment until after execution. Changing only
the source index spelling to post-increment did not change that result. Explicit
event blocks, and then the smaller Notify helper with separate Execute, both
retain the native pre-callback increment but introduce a229-byte aligned frame.
The latter is the maintained source. Original caller/TU/type context remains
open; equal size in the excluded control is not exact evidence.

## Complete affected comparisons

| Native owner | Selected primary candidate | Complete normalized diagnostic | Acceptance |
| --- | --- | --- | --- |
|423250/137 snapshot initializer |137 bytes, all6 fields |0 differences | Exact |
|421A60/219 animation rotation |229 bytes, all4 fields |202 differing/extra bytes | Nonexact; strict size rejection |
|422E80/153 value queue |147 bytes, all1 field |134 differing/missing bytes | Nonexact; strict size rejection |

The queue's native body reserves one stack word with PUSH ECX and releases it
at five return paths; the candidate lacks those six frame bytes. Source has no
observable stack-local accesses requiring that word. Do not add an inert local
or fake ABI parameter to reproduce it. The full-extent diagnostics decode and
bind every candidate field to the fixed required native destination; they are
not masked or acceptance comparisons. The two nonexact rows receive no credit
in matches.csv. Existing boundary/origin rows remain independently reviewed and
indeterminate respectively.

## Verification scope

The two queue/rotation owners share one31-TU primary producer with the actual
animation interpreter and its established providers. The snapshot has a separate
two-TU producer. Every linked field is explicit: rotation4, queue1, snapshot6.
The diagnostic images contain unresolved data anchors below their implemented
providers and must never run as games. Only full cold zero-difference primary
comparisons may enter matches.csv; final results are retained below and in the
source ledger.

All31 three-TU real-CRT cases pass. Actual queue, rotation and snapshot source
executes; the interpreter is an explicit observation boundary in that runtime
executable. The native producer separately links the actual interpreter body.
Tests compare complete1Ch queue and both complete678Ch hosts, ordered callback/
execution operations, full3Ch snapshot plus guard bytes, all return branches,
ignored/nonpositive values, pair rotation, fresh queue reload, callback removal,
global-host replacement, signed final cursor, and callback/execution exceptions.
These examples do not prove original-game runtime or native product closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit rotate-session-value-animations --unit initialize-replay-settings-snapshot
scripts/repo-python scripts/compare-linked-function.py --unit rotate-session-value-animations
scripts/repo-python scripts/compare-linked-function.py --unit push-session-value
scripts/repo-python scripts/compare-linked-function.py --unit initialize-replay-settings-snapshot
scripts/repo-python scripts/test-replay-start-dependencies.py
```

The two queue scopes consume the same cold producer; do not build it twice just
to compare both owners. Keep [the complete startup review](REPLAY_STARTUP_REVIEW.md)
separate from source presence and exact credit for its dependencies.
