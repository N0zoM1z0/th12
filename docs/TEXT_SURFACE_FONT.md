# Scoped GDI font and text drawing

The reviewed native font chain consists of the 111-byte 0044D420
constructor, 222-byte 0044DD70 temporary-font wrapper, and 525-byte
0044DE50 drawing worker. These are distinct from the persistent fonts
and TextOutA/texture-upload paths at 0044E4D0 and following.

The scoped font is 2Ch bytes: HFONT at zero, width at four, height at
eight, VC9 std::string at Ch, weight at 28h. It initializes the handle
and width to zero, height to 16, weight to 600 and assigns the existing
13-byte Gothic face data. The temporary wrapper changes height and
width, releases any previous font, creates a GDI font with the native
default charset, default precision/quality and FF_MODERN, then forwards
to the actual drawing worker. The scoped destructor releases the font
and the string. Canonical font face data remains the existing external
resource obligation.

The drawing worker captures workspace dimensions and DC, selects the
font, sets transparent background, and draws using DrawTextA with length
-1 and flags zero. Shadow -1 skips the shadow path. Otherwise the first
shadow rectangle is (x,y,x+w-2,y+h-2), followed by:
(x+2,y,x+w+2,y+h), (x+1,y+2,x+w+1,y+h+2),
(x+2,y,x+w+2,y+h), (x,y+2,x+w,y+h+2), and
(x+2,y+2,x+w+2,y+h+2). The repeated rectangle is present in the
native call sequence. Foreground uses the +1,+1 rectangle and restores
the selected font, not the previous text color or background mode.
Null text returns false before any drawing call; the temporary wrapper
still constructs and destroys its font.

## First selected comparisons

All three independent primary VC9 cold graphs include the actual
wrapper/drawing relationship and existing explicit STL instantiation.
The 506/525 drawing owner binds all six native GDI field roles, but
retains a realigned frame rather than the original 88h frame.
The 221/222 wrapper binds all eight native roles (including both font
deletions and the actual constructor/worker), with a normal-COFF
constructor support boundary. The 248/111 constructor instead expands
the std::string assignment, retains an actual generated EH handler,
and has nine decoded fields rather than the native four. Its private
receiver and EH metadata are still open. All three strict comparisons
reject complete extent; no exact ledger changes.

The focused real VC9 CRT/GDI fixture creates two real DIB sections
and uses an independently specified rectangle sequence to compare
complete output pixels for both shadow modes and both direct and
temporary-font entry points. It verifies default scoped font state,
selected font restoration, persistent transparent/color state and
null-text behavior. Fixture face data is synthetic, not a canonical
resource definition. This is a source protocol check, not original
game runtime equivalence.
