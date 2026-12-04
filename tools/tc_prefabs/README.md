# Towns & Cities windows and doors as prefabs

Makes `assets/tc_prefabs` (the built-in "Towns & Cities" section of the
Prefabs tab) from the addon itself, so the shapes match the game.

Run from a scratch folder holding these three scripts:

1. Copy `lua/st_homeconstruct/walls/sh_walls.lua` from the addon beside them,
   and the addon's `materials/models/st_homeconstruct/doors/*.vtf` and
   `materials/models/st_homeconstruct/sthc_*.vtf` into `vtf/`.
2. `luajit dump.lua > openings.json` (every entry of `W.OpeningOrder`: its
   hole, casing, glazing bars, door leaves, knobs and glass lites).
3. `python3 vtf2png.py` (the addon's textures as PNG in `png/`).
4. `python3 gen.py <bonk>/assets/tc_prefabs`
5. `python3 mklist.py <bonk>` rewrites `src/tcfabs_files.rs`; raise `STAMP`
   in `src/tcfabs.rs` so installed copies are refreshed.

Thumbnails (`.png` beside each `.bpfab`) are drawn by Bonk the first time the
section is shown; copy them back into `assets/tc_prefabs` to ship them.

The door pictures that live in Steventechno's Workshop packs (the six-panel
and arched doors) are not copied: `gen.py` paints stand-ins for them.
