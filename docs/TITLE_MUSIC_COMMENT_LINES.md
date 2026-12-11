# Title music-comment line helpers

The complete music-comment menu owner 00449360 loads `musiccmt.txt`
(the string at 004A2098). Its initial parser dispatches `@` records to
the line-copy helper at 00449DC0 and sends other lines, including `#`,
to the skip helper at 00449D80. The call sites 0044945C/68/7C pass the
current cursor (the first skips the marker), address of the remaining
byte count, and an output row. The skip call at 0044949F passes the
current cursor and the same remaining-count address. The complete menu
owner is not yet sourced.

Both functions preserve the native CR/LF handling and in-place cursor
updates. The skip path consumes the non-newline prefix, then skips
consecutive CR/LF bytes without changing the file buffer. The read path
scans to CR or LF, replaces the first separator with NUL, copies the
NUL-terminated prefix to the supplied destination, and consumes the
separator and any following CR/LF bytes. It does not publish a partial
line if the remaining count is exhausted before the separator. Both
functions assume accessible cursor storage even at the exhausted count;
there is no added bounds check or destination capacity in the native ABI.

The selected cold VC9 comparison of the skip owner is exact over all 59
bytes with zero linked fields. The copy owner is a complete natural C++
frontier: initial candidate 84/native89 bytes, with the native byte-copy
loop but different private register inputs and post-copy separator scan.
The existing reviewed boundary and indeterminate origin are unchanged.

## December 11: preserve the independent input and scan cursor

The original input remains the source of the copy; a separate advancing
local scans for the separator. Keeping the captured pre-copy byte count
and the post-copy count in separate natural C++ locals recovers the
private ECX source / EDI remaining / stack destination call convention,
EAX cursor return, EBX pre-copy count and native byte-copy loop. The
selected cold owner is now 90/native89 bytes with 37 differing/missing
positions (previously84/89 with 46 differing/missing positions). The
final separator-loop count and character registers remain exchanged,
and the first loop schedules its stores differently. No exact credit.
The local-count and repeated-row probe variants did not recover this
register convention; their code was not retained. The unchanged 59-byte
skip owner remains exact after rebuilding both affected units.

The real-CRT source fixture `scripts/test-title-music-comment-lines.py`
passes mixed CR/LF, consecutive separators, empty lines, unterminated
lines, count exhaustion, preserved destination and input mutation tests.
The tests use accessible trailing NUL storage and do not establish
malformed-input safety or native game execution equivalence.

## December 11: restore the final separator scan

The post-copy scan reads the next character before publishing the remaining
count, then repeats these operations in the loop body. The native private
registers, complete 89-byte owner and byte-copy/post-copy loop are recovered.
The strict selected cold comparison has seven differing bytes (+18..+24
decimal), all in the initial scan's increment/decrement/count-store and
newline-compare scheduling. Earlier 90-byte candidate had 37 differing or
missing positions. Several first-scan source variants were rejected because
they did not improve the seven-byte frontier. The 59-byte skip owner remains
exact after rebuilding both units; the real-CRT line examples pass again.
