# Distortion timing word

The actual distortion timing owner40DD50 stores a decimal-encoded timing
word at gate+A8h and passes it into the replay record timing table. In
the playback arm it reloads the word and calls validator40D710 at40DEA7;
when invalid, calls setter40D770 at40DEBB with999 and99. Both independent
reviewed leaf bodies now have natural C++ source. Original names and
nominal declaration remain unknown.

The setter receives two signed inputs and the physical receiver. It
computes ((first+second+22)*1000+(first+66)%1000)*100+(second+33)%100
and stores the resulting signed word. The native return register is an
incidental quotient; the caller ignores it and the maintained interface
is void. Native EAX first, ECX second and stack receiver arise from the
actual independent caller context. Fresh selected cold56/native56 bytes,
zero fields and zero differences.

The validator reverses the low two decimal groups using +934 modulo1000
and +67 modulo100, then compares their sum against word/100000-22. It
returns1 if different,0 otherwise. Fresh selected cold98/native82 bytes
with no linked fields: the compiler uses multiply/shift for the initial
constant quotient/remainder instead of the native shared IDIV. Explicit
quotient-first and destructive-quotient source trials gave116 and118
bytes; /Os gave78 but differed at73 positions and also changed the final
quotient implementation. All rejected experiments were reverted. No exact
credit for validator and no original runtime parity claim.


## Complete timing update owner

The reviewed40DD50/381 owner now uses the actual GetFrameClockSeconds
provider. Active bit1 with timing bit40h clear captures the current
clock and sets bit40h; active with bit40h already set does nothing.
Inactive with bit40h clear also does nothing. Otherwise capture state90h
into94h, subtract the saved double clock98h, and round elapsed time to
the nearest0.0167 seconds using the native fmod and0.00835 threshold.
The floor result is truncated and capped at999, but hundredths are
computed using the original floor, not the capped value. Reset elapsed
A0h and clear bit40h before storing the native inline timing encoding.

Dialogue word74h selects recording versus playback. Recording writes
the current stage's actual ReplayStartupStageView sequence at4Ch through
the channelBuffers array. Playback uses the stage pointer at offset10h
of the selected ReplayPreparationCursorView (stride24h) and the same
sequence; the actual validator and setter supply the native invalid
word fallback. Increment gate sequence index8Ch once on either path.
Existing direct callers at4503BF,4505F0 and4507FB were reviewed; their
owners remain open. The physical projection preserves the full native
flags word and four-byte-aligned double fields without changing the
nominal gate declaration. Native unchecked sequence indexing is retained.

The first fresh selected cold build matches the entire381-byte primary
PE/MAP/PDB contribution with all17 fields and zero differences. The
actual frame clock and both timing-code owners participate; the validator
itself remains a nonexact frontier. No full runtime equivalence or
whole-product closure claim.

The focused distortion frame/timing fixture now executes both actual timing
code leaves and the complete update with a deterministic test-only clock.
Checks cover capture-once, rounding, recording and separate playback stage
sequence cells, invalid-code fallback, elapsed/flag reset and sequence index
advance. See SESSION_DISTORTION_FRAME.md. Directly nested and reordered
validator-expression trials remain98/native82 bytes and were reverted.
