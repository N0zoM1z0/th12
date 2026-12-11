# Runtime image checksum

Complete reviewed owner4516A0/246 is recovered in RuntimeImageChecksum.cpp.
Its actual main-loop caller44F6A5 ignores the result. Read the current
module filename with the native 261-character limit; failure returns -1.
The actual disk resource loader supplies its allocated bytes and size.
Failure also returns -1. Sum the first signed(size)/4 - 1 complete words
using unsigned 32-bit modular accumulation; the last full word and any
partial tail are excluded. The native signed division and negative count
behavior are preserved. Free the allocation, publish the original size
at runtime+99Ch then the checksum at998h, and return the checksum.

The first selected cold candidate224/native246 differed in its stack
frame, indexed loop and saved register allocation. The pointer walk
retains the original allocation independently of the advancing cursor.
The scoped volatile pointer preserves the native observed memory cell
across the loop; original qualification is unknown. Early zero
initialization and a direct word-typed cursor recover the native114h
stack frame, compiler-unrolled double accumulator, all branch targets,
all9 linked fields and the complete246-byte extent. Explicit pair loops,
outer variable placement and alternative DWORD type trials do not improve.
A fresh selected cold build gives exactly13 differing bytes: every
one is an EBX/EBP interchange, including save/restore and accumulator/
index register encodings. Strict comparison remains mismatch, so no
exact credit. Real resource provider participates; no original game
execution, executable parity, assembly or artificial padding.
