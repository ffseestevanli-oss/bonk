//! Bonk Link: the live link with Garry's Mod (Towns & Cities).
//!
//! Bonk writes the piece it's making into garrysmod/data/bonk_link/ and the
//! companion addon STHC Bonk Link (assets/sthc_bonk_link, kept apart from
//! STHC itself) adds it in the game as it changes. This file carries that
//! addon (installed into garrysmod/addons/sthc_bonk_link on link) and turns
//! an export into the plain table literal the addon reads as data.

use std::path::Path;

/// The companion addon's files: (path inside the addon folder, text).
pub const ADDON: &[(&str, &str)] = &[
    ("addon.json", include_str!("../assets/sthc_bonk_link/addon.json")),
    ("README.md", include_str!("../assets/sthc_bonk_link/README.md")),
    ("lua/autorun/sthc_bonk_link.lua", include_str!("../assets/sthc_bonk_link/lua/autorun/sthc_bonk_link.lua")),
    ("lua/sthc_bonk_link/sh_bonklink.lua", include_str!("../assets/sthc_bonk_link/lua/sthc_bonk_link/sh_bonklink.lua")),
    ("lua/sthc_bonk_link/sv_bonklink.lua", include_str!("../assets/sthc_bonk_link/lua/sthc_bonk_link/sv_bonklink.lua")),
    ("lua/sthc_bonk_link/cl_bonklink.lua", include_str!("../assets/sthc_bonk_link/lua/sthc_bonk_link/cl_bonklink.lua")),
];

/// Write the addon into `dir` (garrysmod/addons/sthc_bonk_link), only the
/// files that differ. Returns true when it wasn't there before (Garry's Mod
/// mounts addons when it starts, so a fresh install needs one restart).
pub fn install(dir: &Path) -> std::io::Result<bool> {
    let fresh = !dir.join("lua/autorun/sthc_bonk_link.lua").exists();
    for (rel, text) in ADDON {
        let p = dir.join(rel);
        if std::fs::read_to_string(&p).ok().as_deref() == Some(*text) {
            continue;
        }
        if let Some(parent) = p.parent() {
            std::fs::create_dir_all(parent)?;
        }
        std::fs::write(&p, text)?;
    }
    Ok(fresh)
}

/// The `{ ... }` table an export hands to LV.AddCustomPiece, with the live
/// icon's path added. None if the text has no such call.
pub fn literal(lua: &str, icon: &str) -> Option<String> {
    let start = lua.find("LV.AddCustomPiece{")? + "LV.AddCustomPiece".len();
    let b = lua.as_bytes();
    let (mut depth, mut i, mut end) = (0i32, start, None);
    while i < b.len() {
        match b[i] {
            b'"' | b'\'' => {
                let q = b[i];
                i += 1;
                while i < b.len() && b[i] != q {
                    if b[i] == b'\\' {
                        i += 1;
                    }
                    i += 1;
                }
            }
            b'-' if b.get(i + 1) == Some(&b'-') => {
                while i < b.len() && b[i] != b'\n' {
                    i += 1;
                }
            }
            b'{' => depth += 1,
            b'}' => {
                depth -= 1;
                if depth == 0 {
                    end = Some(i);
                    break;
                }
            }
            _ => {}
        }
        i += 1;
    }
    let end = end?;
    let mut o = String::with_capacity(end - start + 64);
    o.push('{');
    if !icon.is_empty() {
        o.push_str("\n\ticon = ");
        o.push_str(&crate::sthc::lua_str(icon));
        o.push(',');
    }
    o.push_str(&lua[start + 1..=end]);
    o.push('\n');
    Some(o)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn literal_is_the_table_with_its_icon() {
        let lua = "local LV = STHC.Living\nif not LV then return end\nLV.AddCustomPiece{\n\tid = \"bk_a_b\",\n\tname = \"a } { \\\" b\",\n\tparts = { { mat = \"paint\" } },\n}\n-- after }\n";
        let l = literal(lua, "bonk_link/a/icons/bk_a_b_1.png").unwrap();
        assert!(l.starts_with("{\n\ticon = \"bonk_link/a/icons/bk_a_b_1.png\",\n\tid = \"bk_a_b\""), "{l}");
        assert!(l.trim_end().ends_with("} },\n}") || l.trim_end().ends_with('}'), "{l}");
        assert!(!l.contains("after"));
        assert_eq!(l.matches('{').count(), l.matches('}').count());
        assert!(literal("print(1)", "").is_none());
    }

    #[test]
    fn installs_the_companion_addon_once() {
        let d = std::env::temp_dir().join(format!("bonk_link_test_{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&d);
        assert!(install(&d).unwrap(), "fresh");
        assert!(!install(&d).unwrap(), "already there");
        assert!(d.join("lua/sthc_bonk_link/sv_bonklink.lua").exists());
        let _ = std::fs::remove_dir_all(&d);
    }
}
