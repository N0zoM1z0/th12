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
