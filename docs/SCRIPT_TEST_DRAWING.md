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
