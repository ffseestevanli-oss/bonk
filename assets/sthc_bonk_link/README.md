# STHC Bonk Link

A separate companion addon for Steventechno's Towns & Cities, used only for making pieces
with Bonk! Model Prop-Inator! T&C Edition. The real STHC addon is not changed.

- Bonk installs it into `garrysmod/addons/sthc_bonk_link` when you link (File > Link to Garry's Mod).
  Restart Garry's Mod once after the first link so it mounts.
- Works in single player, or for the host of a listen server with `sthc_bonk_link 1`. Never on a
  dedicated server. Players on the host's listen server see the live piece too (late joiners included).
- Reads `garrysmod/data/bonk_link/` (data only, never run as code). F8 (Settings > Keybinds > Bonk)
  brings Bonk forward. Console: `sthc_bonk`.
- If a piece won't place, type `sthc_bonk_status` in the console: it lists the live pieces and whether a click can
  place them. The corner note shows the link's version (now 2).
- Don't ship it inside a piece's addon: exported pieces don't need it.
