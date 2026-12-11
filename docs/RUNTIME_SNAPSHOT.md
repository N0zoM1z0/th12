# Runtime screenshot capture and BMP writer

The complete reviewed owner42FCA0/524 and newly bounded worker42FBB0/229
are supplied in RuntimeSnapshot.cpp. The worker is actually published
via the _beginthread call at42FE86; its complete decoded extent, adjacent
INT3 and whole-file raw interior direct and absolute reference scans were
reviewed. Original nominal declarations remain open. Physical offsets
inside the existing runtime are thread6D0h, packed14-byte bitmap file
header6D4h, info/pixels pointers6E4h/6E8h and filename6ECh.

Capture waits while the previous thread cell is nonzero, calls the real
release-build trace owner, obtains the back buffer, initializes the BMP
header and copies the filename. Format22 (X8R8G8B8) allocates44 bytes of
BITMAPINFO and E1000h bytes of pixel storage, writes the 640x480 24-bit
header, locks the surface and copies bottom-up BGR rows using the real
pitch. The row offset advances by780h; each pixel copies a word and byte.
Unlock and launch the actual CRT worker. Format23 logs the native 16-bit
message; allocation failure logs the original message. Other formats
log and return1 before the normal surface release. Original unchecked
COM results, unbounded path copy, allocation failure lifetime and worker
publication ordering are retained; no additional failure fix is implied.

The worker opens the actual locked shared file, writes the packed header,
then the actual independent shared-file service writes40 bytes of info
and the full pixel block. On short header write, close the current handle
and unlock directly rather than introducing a redundant validity test.
Close the shared file, free/reset both buffers, and clear the thread cell.
The first worker candidate233 bytes becomes229 with that direct close
contract, and fresh selected cold comparison accepts all26 fields and
all229 bytes exactly. Capture's independent row offset reduces531 to527
bytes (native524); all38 candidate fields bind against39 native, one
compiler-shared log call. Diagnostic452 differing positions; strict
extent rejects. No capture exact credit, live screenshot execution or
original runtime parity claim. Actual shared-file/log/trace bodies linked;
no assembly or artificial padding.
