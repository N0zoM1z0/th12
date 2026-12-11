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
