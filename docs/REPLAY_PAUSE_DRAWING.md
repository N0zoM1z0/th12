# Replay pause menu drawing

## Registered draw adapter (00432710)

The initializer publishes this exact entry at 00431E07 with draw
priority 61 and the replay-owner context. Complete seven-byte boundary:
push ECX, call 00432260, return the worker's EAX result, RET. Adjacent
INT3 bytes and the raw exterior absolute/relative reference review show
no interior entry. Original authorship remains indeterminate. The
separate conventional fastcall adapter is natural C++ and its cold
normal-COFF replay matches all seven bytes and the sole bound relocation.

## Complete menu worker (00432260) and keyboard (004320F0)

The three mode bands share a four-destination table and a 17-byte selector
map (modes 9 through 25). Modes 9/16/23 draw 25 replay slots, distinguishing
the empty rows from the metadata date, character, one-letter difficulty and
stage labels. Modes 10/17/24 interpolate the selected row from its list Y
coordinate to 224 during the first ten frames, draw the name keyboard, and
format the current replay's date and live stage. Modes 18/25 draw the ranking
heading and ten entries from the current character/difficulty bank; the
recording gate controls whether the name keyboard and highlighted row appear.
All other modes draw no text. The outer worker synchronizes the overlay tint
with script 79 in the background VM's draw-node chain, clears a missing
background ID, and resets the ASCII style on every exit. The keyboard uses
the caller's by-value name position, the clamped end cursor, all 88 ordinary
characters and three control glyphs in the 13-column grid, and restores white.

The selected pinned VC9 LTCG cold graph uses the actual callback, text queue,
formatter, animation lookup and named data definitions. The 1161/1169 worker
has all 64 external roles, six local table fields, and identical selector
bytes. The 342/362 keyboard has 17 of 19 roles; the 48.0f store into the
by-value position after drawing the cursor and a separate ASCII scene
reload at the end remain open. Both complete extents fail strict size
comparison; neither earns exact credit. The formatter and lookup contributions
have their native 80- and 79-byte sizes in this graph.

`scripts/repo-python scripts/test-replay-pause-drawing.py` passes against
the actual VC9 i386 CRT, queue/formatter and VM list lookup. It checks all
17 selector values, all 25 slots and 91 keyboard glyphs, row positions and
colors, the animated and terminal name coordinates, both ranking paths,
a nonzero score bank, and the valid/missing background and tint cases.
This is a bounded source fixture, not a runtime comparison with the original
game.
