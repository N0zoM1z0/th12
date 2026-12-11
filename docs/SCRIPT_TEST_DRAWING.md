# Script test drawing owner

The reviewed 538-byte entry at 0043EC80 is a separate script-test drawing
owner, not the existing 768-byte ScriptViewer draw entry. Its heading is
`Spt Test` at 004A176C. The bounded drawing view uses the observed state
at 30h, script-name list/count at34h/38h, selection blocks at3Ch/114h/1ECh,
position floats at2C4h/2C8h and program pointer at2D8h. The program lookup
uses the established SecondaryProgramView subroutine table at8Ch. Layout
assertions establish those fields, not the original allocation or class.

The heading is always queued at the origin. State3 shows truncated X/Y at
(32,16) with gray color, and state2 shows the selected file while loading
at the same position with the native loading color. State1 queues the file
or missing-file string, entry name or `Ecl not load`, Quit and the selection
cursor at x32 and y16+10*selection. The state arms restore white exactly
where the native owner does; unknown states leave the previous color alone.
The real small-text queue and formatter are retained. Shared strings are
external data obligations of the diagnostic link, not fake implementations.

The selected VC9 link has the native EDI receiver and twelve-byte position
frame, 534/native538 bytes, all41 fields role-bound by the read-only shifted
field diagnostic, and 392 positional differences/missing bytes. The missing
four-byte LEA before the state3 formatter causes most of the subsequent
positional shifts. The initial cold attempt was interrupted after compiling
its selected object graph; linking those objects with the repository's
ordinary diagnostic anchors completed the PE/MAP/PDB contribution. This is
not a canonical cold receipt or an exact match. No original runtime parity
is claimed.

## Exact follow-up

The state3 status text now uses its own ordinary local CameraVector. VC9
reuses the existing twelve-byte stack home but rematerializes its address
after the integer conversions, restoring the missing four-byte LEA. Both
the aggregate constructor and separate component assignments gave the
same zero-difference selected result. The aggregate source is retained.
Fresh canonical selected cold PE/MAP/PDB comparison is exact over all538
bytes with41 linked fields replayed. The distinct 0040F350 viewer owner
is unchanged. No original nominal declaration or runtime parity is
inferred from the codegen result.

## Focused source execution

The existing `scripts/test-script-viewer-drawing.py` fixture now also
executes DrawScriptTest with the real ASCII queue, CRT formatter and
shared format strings. It covers the unknown-state heading-only path,
missing file/program, selected filename and subroutine, loading and
truncated position messages, cursor position, color restoration and
unchanged rendering-service counts. Both script-viewer and script-test
examples pass. The existing observation membrane for the separate
sprite-viewer renderer is test-only; it is not used by DrawScriptTest
or by the exact-comparison recipe. No original-game execution is claimed.
