//! The built-in Towns & Cities prefabs: every window and door of the addon
//! as brushes (assets/tc_prefabs, made by tools/tc_prefabs), written to the
//! user's data folder so the Prefabs tab lists them like any other prefab.

use std::path::Path;

#[path = "tcfabs_files.rs"]
mod files;

/// Raise when assets/tc_prefabs changes: installed copies are replaced.
const STAMP: &str = "1";

/// Write the set into `dir` unless this version is already there.
/// Returns true when files were written.
pub fn install(dir: &Path) -> std::io::Result<bool> {
    let stamp = dir.join("version.txt");
    if std::fs::read_to_string(&stamp).ok().as_deref() == Some(STAMP) {
        return Ok(false);
    }
    // an older set: clear it, so prefabs that are gone don't linger
    if dir.join("version.txt").exists() {
        for sub in ["Doors", "Windows", "_shared.textures"] {
            let _ = std::fs::remove_dir_all(dir.join(sub));
        }
    }
    for (rel, data) in files::FILES {
        let p = dir.join(rel);
        if let Some(parent) = p.parent() {
            std::fs::create_dir_all(parent)?;
        }
        std::fs::write(&p, data)?;
    }
    std::fs::write(&stamp, STAMP)?;
    Ok(true)
}

#[cfg(test)]
mod tests {
    #[test]
    fn every_prefab_parses_as_convex_brushes() {
        let mut n = 0;
        for (rel, data) in super::files::FILES {
            if !rel.ends_with(".bpfab") {
                continue;
            }
            let text = std::str::from_utf8(data).unwrap();
            let mut ed = crate::editor::Editor::new();
            let placed = ed.place_prefab(text, None, None).unwrap_or_else(|e| panic!("{rel}: {e}"));
            assert!(placed > 0, "{rel}: no brushes");
            assert_eq!(text.matches("\"brush\"").count(), placed, "{rel}");
            n += 1;
        }
        assert_eq!(n, 52);
    }
}
