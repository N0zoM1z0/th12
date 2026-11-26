# Reconstructed source

These are natural C/C++ reconstructions from reviewed TH12 1.00b evidence,
using TH10 and TH11 as references where their actual behavior agrees. The
[documentation index](../docs/README.md) groups the recovered subsystems;
[handoff](../docs/RE_HANDOFF.md) describes the current checkpoint and next leads.

Use `config/functions.csv` for source ownership and nonexact frontiers,
`config/matches.csv` for accepted complete exact owners, and
`config/match-units.toml` for the actual compiler flags, translation units,
calling context and target bindings. A filename, address comment or similarly
named function in another game does not establish current exactness.

Some translation units also retain borrowed producer-graph bodies that constrain
LTCG. A body without a reviewed TH12 source mapping receives no reconstruction
credit and may still contain reference-game behavior. Read the per-group
notes and current ledger before using those bodies to close the native
product. Prepared-music source ownership is documented in
[sound dispatch](../docs/SOUND_DISPATCH.md) and
[playback](../docs/MUSIC_PLAYBACK.md).

Declarations without maintained bodies are open interfaces, not reconstructed
owners. Source presence and exactness remain separate ledger states.

Physical views are intentionally partial. Equal offsets or similar byte shapes
do not establish original class identity. Keep ABI, numerical behavior and
observable field/callback ordering when organizing code. Formatting, combining
TUs, changing inlining or replacing duplicate-looking helpers can change VC9
LTCG output and requires affected complete native comparisons.
