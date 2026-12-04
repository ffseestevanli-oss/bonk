// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Steventechno and the Bonk! contributors
//! Towns & Cities export: a model as a Lua Furnish piece for Steventechno's
//! Towns & Cities (st_homeconstruct, "STHC").
//!
//! No studiomdl, no MDL: STHC draws its own furniture from Lua meshes. A
//! piece is one `LV.AddCustomPiece{ ... }` call (living/sh_living.lua in the
//! base addon) in `lua/st_homeconstruct/zz_bonk_<project>/sh_<id>.lua`:
//!
//! - parts: one per brush and material, holding that brush's faces as
//!   polygons (counter-clockwise from outside, flat normal, u / v in texture
//!   widths, relative to the model origin, z = 0 the floor). Bonk's south
//!   (-Y, down in the top view) is the piece's front: it's turned so it lands
//!   on STHC's +X, the way the Furnish arrow points (`to_game`).
//! - hulls: one convex point list per collision piece (collision layers, or
//!   generated from the visual brushes)
//! - materials: each material key → its VMT (`<vmt_dir>/<flat name>`)
//! - styles: the default look plus one per skin; a skin's swaps become the
//!   style's material per role (each base material is its own role), a
//!   skin's hidden brushes get a role of their own pointing at an invisible
//!   material
//!
//! The C++ side writes the VMTs and VTFs this names, the icon and the
//! server's download list.

use crate::doc::{Brush, LayerKind};
use crate::editor::Editor;
use crate::geom;
use crate::math::*;
use crate::texstore;
use std::fmt::Write;

/// File → Mode: true while Bonk runs in Towns & Cities mode. Propper mode
/// (the default) shows none of what's only for Towns & Cities: the front
/// arrow at the origin, the Towns & Cities grid.
static TC_MODE: std::sync::atomic::AtomicBool = std::sync::atomic::AtomicBool::new(false);
pub fn tc_mode() -> bool {
    TC_MODE.load(std::sync::atomic::Ordering::Relaxed)
}
pub fn set_tc_mode(on: bool) {
    TC_MODE.store(on, std::sync::atomic::Ordering::Relaxed);
}


/// Where a piece goes, as the Furnish hand places it.
#[derive(Clone, Copy, Debug, PartialEq, Eq, Default)]
pub enum Placement {
    /// Stands on the floor
    #[default]
    Floor,
    /// Small piece: goes on tables, counters and shelves too
    Surface,
    /// Stands on the floor with its back flush on a wall
    Wall,
    /// Hangs on a wall (pointing at the wall places it)
    Hang,
}

impl Placement {
    pub fn key(self) -> &'static str {
        match self {
            Placement::Floor => "floor",
            Placement::Surface => "surface",
            Placement::Wall => "wall",
            Placement::Hang => "hang",
        }
    }
    pub fn from_key(k: &str) -> Placement {
        match k.trim() {
            "surface" => Placement::Surface,
            "wall" => Placement::Wall,
            "hang" => Placement::Hang,
            _ => Placement::Floor,
        }
    }
}

/// Furnish rooms (F.Categories in furnish/sh_furnish.lua): id, name.
pub const CATEGORIES: &[(&str, &str)] = &[
    ("living", "Living Room"),
    ("dining", "Dining Room"),
    ("kitchen", "Kitchen"),
    ("bathroom", "Bathroom"),
    ("bedroom", "Bedroom"),
    ("closet", "Closet"),
    ("office", "Office"),
    ("electronics", "Computers & Electronics"),
    ("lighting", "Lighting"),
    ("decor", "Decor"),
    ("outdoor", "Outdoor"),
    ("garage", "Garage"),
    ("laundry", "Laundry Room"),
    ("yard", "Yard & Garden"),
    ("plants", "Plants & Trees"),
    ("misc", "Other"),
];

/// Categories of Build → Cities (STHC.Cities.AddCategory): pieces with
/// tab = "cities" are listed there instead of in Furnish.
pub const CITY_CATEGORIES: &[(&str, &str)] = &[
    ("skyscrapers", "Skyscrapers"),
    ("clubs", "Clubs"),
    ("parking", "Parking Lots"),
    ("rest_dining", "Restaurant: Dining"),
    ("rest_bar", "Restaurant: Bar and Drinks"),
    ("rest_kitchen", "Restaurant: Kitchen"),
    ("pawn_cases", "Pawn Shop: Counters and Cases"),
    ("pawn_shelves", "Pawn Shop: Shelves and Signs"),
    ("pawn_goods", "Pawn Shop: Merchandise"),
    ("repair_lifts", "Repair Shop: Lifts and Machines"),
    ("repair_storage", "Repair Shop: Tires, Storage and Benches"),
    ("repair_tools", "Repair Shop: Tools and Signs"),
    ("laundromat", "Laundromat"),
    ("cstore_counters", "Convenience Store: Counters and Coolers"),
    ("cstore_shelves", "Convenience Store: Shelves, Goods and Signs"),
    ("gas_station", "Gas Station"),
    ("tech_fixtures", "Computer Store: Shelves and Counters"),
    ("tech_cases", "Computer Store: PC Cases"),
    ("tech_screens", "Computer Store: Monitors"),
    ("tech_gear", "Computer Store: Keyboards, Mice and Speakers"),
    ("tech_boxes", "Computer Store: Boxed Products"),
    ("tech_leds", "Computer Store: LEDs and Signs"),
];

/// Physics materials STHC knows for living pieces (it.prop: sh_physics.lua).
pub const PROPS: &[&str] = &["wood", "metal", "plastic", "ceramic", "glass", "carpet", "concrete", "rubber"];

/// The model's Towns & Cities piece settings (saved in the .bpmdl).
#[derive(Clone, Debug, PartialEq)]
pub struct Piece {
    /// Shown in the Furnish catalogue; empty = from the file name
    pub name: String,
    /// The piece's id part after "bk_<project>_"; empty = from the file name
    pub id: String,
    /// Furnish room (CATEGORIES), a Cities category (CITY_CATEGORIES) when
    /// `cities`, or a room of its own (`room` is its name)
    pub cat: String,
    /// Listed in Build → Cities instead of Furnish
    pub cities: bool,
    /// A room Towns & Cities doesn't have: its name (cat is its id)
    pub room: String,
    /// Catalogue tooltip
    pub tip: String,
    pub place: Placement,
    /// Small pieces can go on top of it (tables, shelves)
    pub top: bool,
    /// Takes whole 32-unit grid squares (fp), else snaps on a 4-unit grid
    pub squares: bool,
    /// Its origin goes on the game's 64-unit lot grid: what sits on a 64 line
    /// here sits on one there (buildings). Unset in older files: on for
    /// Build → Cities pieces.
    pub grid: bool,
    /// Physics material (PROPS)
    pub prop: String,
    /// Catalogue sort order (0 = automatic)
    pub order: i32,
}

impl Default for Piece {
    fn default() -> Self {
        Piece {
            name: String::new(),
            id: String::new(),
            cat: "misc".into(),
            cities: false,
            room: String::new(),
            tip: String::new(),
            place: Placement::Floor,
            top: false,
            squares: true,
            grid: false,
            prop: "wood".into(),
            order: 0,
        }
    }
}

impl Piece {
    /// One line: k=v;k=v (values percent-encoded: ; = % and newlines).
    pub fn serialize(&self) -> String {
        let kv = [
            ("name", self.name.clone()),
            ("id", self.id.clone()),
            ("cat", self.cat.clone()),
            ("cities", (self.cities as u8).to_string()),
            ("room", self.room.clone()),
            ("tip", self.tip.clone()),
            ("place", self.place.key().to_string()),
            ("top", (self.top as u8).to_string()),
            ("squares", (self.squares as u8).to_string()),
            ("grid", (self.grid as u8).to_string()),
            ("prop", self.prop.clone()),
            ("order", self.order.to_string()),
        ];
        kv.iter().map(|(k, v)| format!("{k}={}", enc(v))).collect::<Vec<_>>().join(";")
    }

    pub fn parse(s: &str) -> Piece {
        let mut p = Piece::default();
        let mut grid = None;
        for item in s.split(';') {
            let Some((k, v)) = item.split_once('=') else { continue };
            let v = dec(v);
            match k.trim() {
                "name" => p.name = v,
                "id" => p.id = slug(&v),
                "cat" => p.cat = v.trim().to_string(),
                "cities" => p.cities = v.trim() == "1",
                "room" => p.room = v.trim().chars().take(64).collect(),
                "tip" => p.tip = v,
                "place" => p.place = Placement::from_key(&v),
                "top" => p.top = v.trim() == "1",
                "squares" => p.squares = v.trim() == "1",
                "grid" => grid = Some(v.trim() == "1"),
                "prop" if !v.trim().is_empty() => p.prop = v.trim().to_string(),
                "order" => p.order = v.trim().parse().unwrap_or(0),
                _ => {}
            }
        }
        p.fix_room();
        p.grid = grid.unwrap_or(p.cities);
        p
    }

    /// A custom room gets its id from its name; a known one needs no name.
    /// Anything else falls back to the first room of the list it's in.
    pub fn fix_room(&mut self) {
        let list = if self.cities { CITY_CATEGORIES } else { CATEGORIES };
        if !self.room.is_empty() {
            let known = list.iter().find(|c| c.1.eq_ignore_ascii_case(&self.room) || c.0 == slug(&self.room));
            if let Some(c) = known {
                self.cat = c.0.to_string();
                self.room.clear();
            } else {
                let id: String = slug(&self.room).chars().take(48).collect();
                if id.is_empty() {
                    self.room.clear();
                } else {
                    self.cat = id;
                    return;
                }
            }
        }
        if !list.iter().any(|c| c.0 == self.cat) {
            self.cat = if self.cities { "skyscrapers".into() } else { "misc".into() };
        }
    }

    /// The room's name as the catalogue shows it
    #[allow(dead_code)] // the tests read it
    pub fn room_name(&self) -> String {
        if !self.room.is_empty() {
            return self.room.clone();
        }
        let list = if self.cities { CITY_CATEGORIES } else { CATEGORIES };
        list.iter().find(|c| c.0 == self.cat).map(|c| c.1.to_string()).unwrap_or_else(|| self.cat.clone())
    }
}

fn enc(s: &str) -> String {
    let mut o = String::new();
    for c in s.chars() {
        match c {
            '%' | ';' | '=' | '\n' | '\r' | '"' | '|' => {
                let mut b = [0u8; 4];
                for x in c.encode_utf8(&mut b).bytes() {
                    let _ = write!(o, "%{x:02X}");
                }
            }
            c => o.push(c),
        }
    }
    o
}

fn dec(s: &str) -> String {
    let b = s.as_bytes();
    let mut out = Vec::with_capacity(b.len());
    let mut i = 0;
    while i < b.len() {
        if b[i] == b'%' && i + 2 < b.len() + 0 && i + 2 <= b.len() - 1 {
            if let Ok(x) = u8::from_str_radix(&s[i + 1..i + 3], 16) {
                out.push(x);
                i += 3;
                continue;
            }
        }
        out.push(b[i]);
        i += 1;
    }
    String::from_utf8_lossy(&out).into_owned()
}

/// Lower-case letters, digits and "_" only (Lua ids, file and folder names).
pub fn slug(s: &str) -> String {
    let mut o = String::new();
    for c in s.trim().chars() {
        let c = c.to_ascii_lowercase();
        if c.is_ascii_alphanumeric() {
            o.push(c);
        } else if !o.ends_with('_') {
            o.push('_');
        }
    }
    o.trim_matches('_').to_string()
}

/// The piece id: bk_<project>_<model>.
pub fn piece_id(project: &str, model: &str) -> String {
    let p = slug(project);
    let m = slug(model);
    let m = if m.is_empty() { "piece".to_string() } else { m };
    if p.is_empty() { format!("bk_{m}") } else { format!("bk_{p}_{m}") }
}

/// A material key's file name in the piece's VMT folder.
pub fn flat(key: &str) -> String {
    let s = key.split('/').map(slug).filter(|x| !x.is_empty()).collect::<Vec<_>>().join("__");
    if s.is_empty() { "none".into() } else { s }
}

/// The invisible material (a skin hides a brush).
pub const HIDDEN: &str = "bonk_hidden";

/// What the C++ side needs to know about a piece's materials.
pub struct ExportInput<'a> {
    /// bk_<project>_<model>
    pub id: &'a str,
    /// The display name (the file name when the piece has none)
    pub name: &'a str,
    /// VMT folder under materials/, e.g. "myproject/pieces/bk_myproject_lamp"
    pub vmt_dir: &'a str,
    /// See-through materials ($translucent: drawn after the house batches)
    pub clear: &'a [String],
    /// 0 collision layers, 1 the visual brushes, 2 simplified from them, -1 none
    pub phys_mode: i32,
    pub detail: f32,
    /// Colour swatches renamed away from colors/<hex>: (key, colour)
    pub colors: &'a [(String, [u8; 3])],
    /// The STHC finish each colour uses (FINISHES; paint when missing)
    pub finishes: &'a [(String, String)],
}

#[derive(Debug, Default)]
pub struct ExportOutput {
    pub lua: String,
    pub tris: usize,
    pub faces: usize,
    pub hulls: usize,
    /// Collision pieces thinner than half a unit, left out
    pub thin: usize,
    /// Material keys that need a VMT (textures, skin swaps too; "bonk_hidden"
    /// when a skin hides brushes). Colours aren't here: they use STHC's own.
    pub materials: Vec<String>,
    /// Faces with no texture (drawn with STHC's paint)
    pub untextured: usize,
    /// The footprint in 32-unit squares (w along the front, d deep)
    pub fp: (u32, u32),
    /// Bounds relative to the origin
    pub mins: V3,
    pub maxs: V3,
}

fn n3(x: f32) -> String {
    let r = (x * 1000.0).round() / 1000.0;
    let r = if r == 0.0 { 0.0 } else { r }; // no "-0"
    let s = format!("{r:.3}");
    let s = s.trim_end_matches('0').trim_end_matches('.').to_string();
    if s.is_empty() || s == "-" { "0".into() } else { s }
}

fn n5(x: f32) -> String {
    let r = (x * 100000.0).round() / 100000.0;
    let r = if r == 0.0 { 0.0 } else { r };
    let s = format!("{r:.5}");
    let s = s.trim_end_matches('0').trim_end_matches('.').to_string();
    if s.is_empty() || s == "-" { "0".into() } else { s }
}

/// A Lua string literal.
pub fn lua_str(s: &str) -> String {
    let mut o = String::from("\"");
    for c in s.chars() {
        match c {
            '\\' => o.push_str("\\\\"),
            '"' => o.push_str("\\\""),
            '\n' => o.push_str("\\n"),
            '\r' => {}
            c if (c as u32) < 32 => {}
            c => o.push(c),
        }
    }
    o.push('"');
    o
}

/// The average colour of a texture, as #rrggbb (for the style's swatch).
fn swatch(key: &str) -> String {
    if let Some(hex) = key.strip_prefix("colors/") {
        if hex.len() == 6 && hex.chars().all(|c| c.is_ascii_hexdigit()) {
            return format!("#{hex}");
        }
    }
    if let Some((w, h, _, px)) = texstore::get(key) {
        let n = (w as usize * h as usize).min(px.len() / 4);
        if n > 0 {
            let step = (n / 4096).max(1);
            let (mut r, mut g, mut b, mut c) = (0u64, 0u64, 0u64, 0u64);
            let mut i = 0;
            while i < n {
                r += px[i * 4] as u64;
                g += px[i * 4 + 1] as u64;
                b += px[i * 4 + 2] as u64;
                c += 1;
                i += step;
            }
            return format!("#{:02x}{:02x}{:02x}", r / c, g / c, b / c);
        }
    }
    "#a0a0a0".into()
}

/// A colour swatch's colour ("colors/d06030" → (208, 96, 48)); None for textures.
/// Swatches renamed in Bonk keep working through `colors` in ExportInput.
pub fn color_of(key: &str) -> Option<[u8; 3]> {
    let hex = key.strip_prefix("colors/")?;
    if hex.len() != 6 || !hex.chars().all(|c| c.is_ascii_hexdigit()) {
        return None;
    }
    let p = |i: usize| u8::from_str_radix(&hex[i..i + 2], 16).ok();
    Some([p(0)?, p(2)?, p(4)?])
}

/// What a material shows as in STHC.
#[derive(Clone, Debug, PartialEq)]
enum Look {
    /// The piece's own VMT (LV.CustomMaterials key)
    Vmt(String),
    /// One of STHC's own tinted materials (LV.Materials: paint, metal, wood…) and the tint
    Tint(String, [u8; 3]),
    /// Not drawn
    Hidden,
}

impl<'a> ExportInput<'a> {
    fn color(&self, key: &str) -> Option<[u8; 3]> {
        self.colors.iter().find(|c| c.0 == key).map(|c| c.1).or_else(|| color_of(key))
    }
    fn finish(&self, key: &str) -> String {
        self.finishes.iter().find(|f| f.0 == key).map(|f| f.1.clone()).filter(|f| FINISHES.iter().any(|x| x.0 == f)).unwrap_or_else(|| "paint".into())
    }
    fn look(&self, key: &str) -> Look {
        if key == geom::NODRAW || key == HIDDEN {
            Look::Hidden
        } else if key.is_empty() {
            Look::Tint("paint".into(), [200, 200, 200])
        } else if let Some(c) = self.color(key) {
            Look::Tint(self.finish(key), c)
        } else {
            Look::Vmt(mat_key(self.id, key))
        }
    }
}

/// STHC's own materials a colour can use (LV.Materials in living/cl_living.lua): key, name.
/// The colour tints them, as STHC's built-in furniture is coloured.
pub const FINISHES: &[(&str, &str)] = &[
    ("paint", "Paint (satin)"),
    ("metal", "Metal"),
    ("wood", "Oak grain"),
    ("walnut", "Walnut grain"),
    ("fabric", "Fabric"),
    ("leather", "Leather"),
    ("ceramic", "Ceramic"),
    ("glass", "Glass"),
    ("clearglass", "See-through glass"),
    ("mirror", "Mirror"),
    ("plant", "Plant"),
];

fn hex(c: [u8; 3]) -> String {
    format!("#{:02x}{:02x}{:02x}", c[0], c[1], c[2])
}

/// Bonk's south (-Y) is the piece's front; STHC's front is +X. A quarter turn
/// (counter-clockwise seen from above) takes one to the other, keeping winding.
pub fn to_game(q: V3) -> V3 {
    v3(-q.y, q.x, q.z)
}

/// The piece as Lua.
pub fn export(ed: &Editor, inp: &ExportInput) -> Result<ExportOutput, String> {
    let doc = &ed.doc;
    let piece = &doc.piece;
    let origin = doc.origin;
    let v = &doc.variants;
    let mut out = ExportOutput::default();

    // the base look: what's shown with no skin (each bodygroup's shown option)
    let choices = v.shown.clone();
    let base = crate::variants::compiled_view(doc, 0, &choices, 0);
    let visual: Vec<&Brush> = base.brushes.iter().filter(|b| b.faces.iter().any(|f| f.material != geom::NODRAW)).collect();
    if visual.is_empty() {
        return Err("Nothing to export yet: every face is nodraw. Paint some faces first (new brushes start out nodraw; collision brushes never render).".into());
    }

    // roles: one per base material, and one per (brush a skin hides, material)
    struct Role {
        name: String,
        mat: String,
        hidden_brush: Option<u32>,
    }
    let mut roles: Vec<Role> = Vec::new();
    let hidden_by_skin: std::collections::HashSet<u32> = v.skins.iter().flat_map(|s| s.hidden.iter().copied()).collect();

    let mut mins = v3(f32::MAX, f32::MAX, f32::MAX);
    let mut maxs = v3(f32::MIN, f32::MIN, f32::MIN);
    let mut parts = String::new();
    for b in &visual {
        // a brush's faces grouped by material, in first-seen order
        let mut by_mat: Vec<(String, Vec<&geom::Face>)> = Vec::new();
        for f in b.faces.iter().filter(|f| f.material != geom::NODRAW) {
            match by_mat.iter_mut().find(|x| x.0 == f.material) {
                Some(x) => x.1.push(f),
                None => by_mat.push((f.material.clone(), vec![f])),
            }
        }
        for (mat, faces) in by_mat {
            if mat.is_empty() {
                out.untextured += faces.len();
            }
            let hb = hidden_by_skin.contains(&b.id).then_some(b.id);
            let ri = match roles.iter().position(|r| r.mat == mat && r.hidden_brush == hb) {
                Some(i) => i,
                None => {
                    let n = roles.len() + 1;
                    let name = match hb {
                        Some(id) => format!("h{id}_{n}"),
                        None => format!("r{n}"),
                    };
                    roles.push(Role { name, mat: mat.clone(), hidden_brush: hb });
                    roles.len() - 1
                }
            };
            let look = inp.look(&mat);
            let mk = match &look {
                Look::Vmt(k) => k.clone(),
                Look::Tint(f, _) => f.clone(),
                Look::Hidden => mat_key(inp.id, HIDDEN),
            };
            let _ = write!(parts, "\t{{ mat = {}, role = \"{}\", faces = {{\n", lua_str(&mk), roles[ri].name);
            let textured = matches!(look, Look::Vmt(_));
            let (tw, th) = texstore::size(&mat).map(|(w, h)| (w as f32, h as f32)).unwrap_or((512.0, 512.0));
            for f in faces {
                let tm = f.tex.or_default_for(f.normal);
                let n = to_game(f.normal);
                let _ = write!(parts, "\t\t{{ n = {{ {}, {}, {} }}, v = {{ ", n3(n.x), n3(n.y), n3(n.z));
                let mut first = true;
                for &i in &f.idx {
                    let p = b.verts[i];
                    let q = to_game(p - origin);
                    mins = v3(mins.x.min(q.x), mins.y.min(q.y), mins.z.min(q.z));
                    maxs = v3(maxs.x.max(q.x), maxs.y.max(q.y), maxs.z.max(q.z));
                    if !first {
                        parts.push_str(", ");
                    }
                    first = false;
                    if textured {
                        // mesh UVs run down the image, as Bonk's do (no flip, unlike SMD)
                        let (u, vv) = tm.uv(p);
                        let _ = write!(parts, "{{ {}, {}, {}, {}, {} }}", n3(q.x), n3(q.y), n3(q.z), n5(u / tw), n5(vv / th));
                    } else {
                        // colours: STHC lays its own material on (one repeat per 32 units)
                        let _ = write!(parts, "{{ {}, {}, {} }}", n3(q.x), n3(q.y), n3(q.z));
                    }
                }
                parts.push_str(" } },\n");
                out.faces += 1;
                out.tris += f.idx.len().saturating_sub(2);
            }
            parts.push_str("\t} },\n");
        }
    }
    out.mins = mins;
    out.maxs = maxs;

    // collision
    let model_origin = origin;
    let phys: Vec<Brush> = match inp.phys_mode {
        0 => doc.brushes.iter().filter(|b| b.entity.is_none() && doc.layer(b.layer).is_some_and(|l| l.kind == LayerKind::Collision)).cloned().collect(),
        1 => visual.iter().map(|b| (*b).clone()).collect(),
        2 => crate::collision::simplify(&visual, inp.detail),
        _ => Vec::new(),
    };
    let mut hulls = String::new();
    for b in &phys {
        let o = doc.layer(b.layer).and_then(|l| l.origin).filter(|_| inp.phys_mode == 0).unwrap_or(model_origin);
        let (lo, hi) = b.bounds();
        let size = hi - lo;
        if size.x.min(size.y).min(size.z) < 0.5 {
            out.thin += 1;
            continue;
        }
        let pts: Vec<String> = b.verts.iter().map(|p| {
            let q = to_game(*p - o);
            format!("{{ {}, {}, {} }}", n3(q.x), n3(q.y), n3(q.z))
        }).collect();
        let _ = writeln!(hulls, "\t{{ pts = {{ {} }} }},", pts.join(", "));
        out.hulls += 1;
    }

    // styles: the default, then one per skin. Every style names each role's
    // material and tint, so a skin can swap a texture for a colour and back.
    let mut used: Vec<String> = Vec::new();
    let mut styles = String::new();
    let mut skins: Vec<(String, Option<&crate::variants::Skin>)> = vec![("Default".into(), None)];
    for sk in &v.skins {
        skins.push((sk.name.clone(), Some(sk)));
    }
    for (name, sk) in &skins {
        let mut mats: Vec<String> = Vec::new();
        let mut cols: Vec<String> = Vec::new();
        let mut first_look: Option<String> = None;
        for r in &roles {
            let shown = match sk {
                Some(s) if r.hidden_brush.is_some_and(|b| s.hidden.contains(&b)) => geom::NODRAW.to_string(),
                Some(s) => s.swap(&r.mat).to_string(),
                None => r.mat.clone(),
            };
            let look = inp.look(&shown);
            match &look {
                Look::Vmt(k) => {
                    if !used.contains(&shown) {
                        used.push(shown.clone());
                    }
                    mats.push(format!("{} = {}", r.name, lua_str(k)));
                    cols.push(format!("{} = \"#ffffff\"", r.name));
                    first_look.get_or_insert_with(|| swatch(&shown));
                }
                Look::Tint(f, c) => {
                    mats.push(format!("{} = {}", r.name, lua_str(f)));
                    cols.push(format!("{} = \"{}\"", r.name, hex(*c)));
                    first_look.get_or_insert_with(|| hex(*c));
                }
                Look::Hidden => {
                    if !used.iter().any(|u| u == HIDDEN) {
                        used.push(HIDDEN.into());
                    }
                    mats.push(format!("{} = {}", r.name, lua_str(&mat_key(inp.id, HIDDEN))));
                }
            }
        }
        // the swatch: what the skin changes first, else its first material
        let changed = sk.and_then(|s| s.swaps.iter().find(|(_, t)| t != geom::NODRAW)).map(|(_, t)| t.clone());
        let sw = match changed {
            Some(t) => match inp.look(&t) {
                Look::Tint(_, c) => hex(c),
                _ => swatch(&t),
            },
            None => first_look.unwrap_or_else(|| "#a0a0a0".into()),
        };
        let _ = writeln!(styles, "\t{{ name = {}, color = \"{sw}\",\n\t\tmats = {{ {} }},\n\t\tcols = {{ {} }} }},", lua_str(name), mats.join(", "), cols.join(", "));
    }

    // materials: the piece's own VMTs (colours use STHC's)
    let mut mats = String::new();
    for m in &used {
        let clear = inp.clear.iter().any(|c| c == m) || m == HIDDEN;
        let _ = writeln!(
            mats,
            "\t[ {} ] = {{ vmt = {}{} }},",
            lua_str(&mat_key(inp.id, m)),
            lua_str(&format!("{}/{}", inp.vmt_dir.trim_end_matches('/'), flat(m))),
            if clear { ", clear = true" } else { "" }
        );
    }
    out.materials = used;

    // the footprint in squares: w along the front (y), d deep (x)
    let sq = |a: f32| ((a / 32.0) - 0.05).ceil().max(1.0) as u32;
    out.fp = (sq(maxs.y - mins.y), sq(maxs.x - mins.x));

    // --- the file
    let mut o = String::new();
    let _ = writeln!(o, "-- Written by Bonk! Model Prop-Inator! T&C Edition on every export: change the model in Bonk, not this file.");
    let _ = writeln!(o, "-- A Towns & Cities Furnish piece (LV.AddCustomPiece, living/sh_living.lua in st_homeconstruct).");
    let _ = writeln!(o, "local LV = STHC and STHC.Living");
    let _ = writeln!(o, "if not ( LV and LV.AddCustomPiece ) then");
    let _ = writeln!(o, "\tMsgC( Color( 255, 140, 60 ), \"[Bonk! T&C] \", color_white, {} .. \" needs a newer Steventechno's Towns & Cities (custom pieces).\\n\" )", lua_str(inp.id));
    let _ = writeln!(o, "\treturn");
    let _ = writeln!(o, "end");
    if !piece.room.is_empty() {
        // a room of its own: added to Furnish (before Other) or to Build → Cities
        let _ = writeln!(o, "do");
        let _ = writeln!(o, "\tlocal id, name = {}, {}", lua_str(&piece.cat), lua_str(&piece.room));
        if piece.cities {
            let _ = writeln!(o, "\tlocal CT = STHC.Cities");
            let _ = writeln!(o, "\tif CT and CT.AddCategory then");
            let _ = writeln!(o, "\t\tlocal known = false");
            let _ = writeln!(o, "\t\tfor _, c in ipairs( CT.Categories or {{}} ) do if c.id == id then known = true end end");
            let _ = writeln!(o, "\t\tif not known then CT.AddCategory( {{ id = id, name = name, icon = \"icon16/building.png\", order = 90, always = true }} ) end");
            let _ = writeln!(o, "\tend");
        } else {
            let _ = writeln!(o, "\tlocal F = STHC.Furnish");
            let _ = writeln!(o, "\tif F and F.Categories then");
            let _ = writeln!(o, "\t\tF.CategoryById = F.CategoryById or {{}}");
            let _ = writeln!(o, "\t\tif not F.CategoryById[ id ] then");
            let _ = writeln!(o, "\t\t\tlocal at = #F.Categories + 1");
            let _ = writeln!(o, "\t\t\tfor i, c in ipairs( F.Categories ) do if c.id == \"misc\" then at = i break end end");
            let _ = writeln!(o, "\t\t\tlocal c = {{ id = id, name = name, icon = \"icon16/folder.png\", keys = {{}} }}");
            let _ = writeln!(o, "\t\t\ttable.insert( F.Categories, at, c )");
            let _ = writeln!(o, "\t\t\tF.CategoryById[ id ] = c");
            let _ = writeln!(o, "\t\tend");
            let _ = writeln!(o, "\tend");
        }
        let _ = writeln!(o, "end");
    }
    let grid = piece.grid && piece.place == Placement::Floor;
    if grid {
        o.push_str(GRID_PLACE);
    }
    let _ = writeln!(o, "LV.AddCustomPiece{{");
    let _ = writeln!(o, "\tid = {},", lua_str(inp.id));
    let _ = writeln!(o, "\tname = {},", lua_str(if piece.name.trim().is_empty() { inp.name } else { piece.name.trim() }));
    let _ = writeln!(o, "\tcat = {},", lua_str(&piece.cat));
    if piece.cities {
        let _ = writeln!(o, "\ttab = \"cities\",");
    }
    if !piece.room.is_empty() {
        // read by the live link (sthc_bonk_link), which adds the room itself
        let _ = writeln!(o, "\troom = {{ name = {} }},", lua_str(&piece.room));
    }
    if !piece.tip.trim().is_empty() {
        let _ = writeln!(o, "\ttip = {},", lua_str(piece.tip.trim()));
    }
    let _ = writeln!(o, "\torder = {},", if piece.order != 0 { piece.order } else { 900 });
    let _ = writeln!(o, "\tprop = {},", lua_str(&piece.prop));
    match piece.place {
        Placement::Floor => {}
        Placement::Surface => {
            let _ = writeln!(o, "\tsurface = true,");
        }
        Placement::Wall => {
            let _ = writeln!(o, "\twall = true,");
        }
        Placement::Hang => {
            let _ = writeln!(o, "\thang = true,");
        }
    }
    if piece.top {
        let _ = writeln!(o, "\ttop = true,");
    }
    if grid {
        let _ = writeln!(o, "\tgrid = 64,");
    }
    if grid || (piece.squares && piece.place != Placement::Hang && piece.place != Placement::Surface) {
        let _ = writeln!(o, "\tfp = {{ {}, {} }},", out.fp.0, out.fp.1);
        let _ = writeln!(o, "\tyawStep = 90,");
    } else {
        let _ = writeln!(o, "\tyawStep = 45,");
    }
    let reach = (maxs.x.max(-mins.x).max(maxs.y.max(-mins.y)) * 0.8).clamp(10.0, 60.0);
    let _ = writeln!(o, "\tarrowLen = {},", reach.round());
    let _ = writeln!(o, "\tmaterials = {{\n{mats}\t}},");
    let _ = writeln!(o, "\tstyles = {{\n{styles}\t}},");
    let _ = writeln!(o, "\thulls = {{\n{hulls}\t}},");
    let _ = writeln!(o, "\tparts = {{\n{parts}\t}},");
    let _ = writeln!(o, "}}");
    out.lua = o;
    Ok(out)
}

/// Placement for pieces with `grid`: the piece's own origin goes on the game's
/// grid (held by the middle of its bounds), so a line on Bonk's 64 grid is a
/// line on the lot grid, whichever way the piece is turned. Without this,
/// Towns & Cities centres a piece's outer edges on its furniture grid. Each
/// exported file and the live link carry it; it installs itself once.
pub const GRID_PLACE: &str = r#"if CLIENT and not LV.BonkGrid then
	LV.BonkGrid = 1
	local function place( kind )
		return function( p, yaw, free )
			if free then return p.x, p.y end
			local it = LV.Items[ kind ]
			local s = it and it.grid or 64
			local mn, mx = LV.Bounds( kind )
			local c = Vector( ( mn.x + mx.x ) / 2, ( mn.y + mx.y ) / 2, 0 )
			c:Rotate( Angle( 0, math.Round( ( yaw or 0 ) / 90 ) * 90, 0 ) )
			return math.Round( ( p.x - c.x ) / s ) * s, math.Round( ( p.y - c.y ) / s ) * s
		end
	end
	function LV.BonkGridApply()
		local F = STHC.Furnish
		if not ( F and F.Builtins ) then return end
		for _, def in pairs( F.Builtins ) do
			local it = def.living and LV.Items[ def.kind ]
			if it and it.grid then def.Place = place( def.kind ) end
		end
	end
	local base = LV.SetupClient
	if base then function LV.SetupClient( ... ) base( ... ) LV.BonkGridApply() end end
	hook.Add( "STHC_ModulesLoaded", "Bonk_GridPlace", function() timer.Simple( 0, LV.BonkGridApply ) end )
	timer.Simple( 0, LV.BonkGridApply )
end
"#;

/// A material's key in STHC (unique per piece: LV.CustomMaterials is shared).
pub fn mat_key(id: &str, m: &str) -> String {
    format!("{id}:{}", flat(m))
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::editor::Editor;

    fn box_model() -> Editor {
        let mut e = Editor::new();
        e.doc.origin = v3(0.0, 0.0, 0.0);
        // 64 wide along Bonk's south side (the front), 32 deep
        let a = e.doc.add_brush(v3(-32.0, -16.0, 0.0), v3(32.0, 16.0, 30.0));
        for f in &mut e.doc.brush_mut(a).unwrap().faces {
            f.material = "furniture/oak".into();
        }
        e
    }

    #[test]
    fn piece_settings_round_trip() {
        let p = Piece { name: "Big; \"odd\" = name".into(), id: "lamp_1".into(), cat: "lighting".into(), tip: "Line one\nline two".into(),
            cities: false, room: String::new(), place: Placement::Hang, top: true, squares: false, grid: true, prop: "metal".into(), order: 12 };
        assert_eq!(Piece::parse(&p.serialize()), p);
        assert_eq!(Piece::parse(""), Piece::default());
        assert_eq!(Piece::parse("cat=nonsense").cat, "misc");
        // Build → Cities, and rooms of their own
        let c = Piece::parse("cat=skyscrapers;cities=1");
        assert!(c.cities && c.cat == "skyscrapers" && c.room_name() == "Skyscrapers");
        // the lot grid: on for city pieces unless the file says otherwise
        assert!(c.grid && !Piece::parse("cat=skyscrapers;cities=1;grid=0").grid && !Piece::parse("cat=living").grid);
        assert_eq!(Piece::parse("cat=living;cities=1").cat, "skyscrapers");
        let r = Piece::parse("cities=1;room=Office Towers");
        assert_eq!((r.cat.as_str(), r.room.as_str()), ("office_towers", "Office Towers"));
        assert_eq!(Piece::parse(&r.serialize()), r);
        let k = Piece::parse("room=kitchen");
        assert_eq!((k.cat.as_str(), k.room.as_str()), ("kitchen", ""));
    }

    #[test]
    fn ids_and_names() {
        assert_eq!(piece_id("My Project", "Floor Lamp (v2)"), "bk_my_project_floor_lamp_v2");
        assert_eq!(slug("  --A B--"), "a_b");
        assert_eq!(flat("walls/red_brick"), "walls__red_brick");
        assert_eq!(mat_key("bk_x_y", "walls/red_brick"), "bk_x_y:walls__red_brick");
        assert_eq!(lua_str("a\"b\\c\nd"), "\"a\\\"b\\\\c\\nd\"");
        assert_eq!(n3(-0.0001), "0");
        assert_eq!(n3(12.5), "12.5");
        assert_eq!(n3(-3.0), "-3");
    }

    #[test]
    fn exports_faces_hulls_and_materials() {
        let mut e = box_model();
        e.doc.piece.name = "Crate".into();
        let clear = vec![];
        let inp = ExportInput { id: "bk_t_crate", name: "crate", vmt_dir: "t/pieces/bk_t_crate", clear: &clear, phys_mode: 1, detail: 16.0, colors: &[], finishes: &[] };
        let o = export(&e, &inp).unwrap();
        assert_eq!(o.faces, 6);
        assert_eq!(o.tris, 12);
        assert_eq!(o.hulls, 1);
        assert_eq!(o.materials, vec!["furniture/oak".to_string()]);
        assert_eq!(o.fp, (2, 1));
        assert!(o.lua.contains("LV.AddCustomPiece{"));
        assert!(o.lua.contains("id = \"bk_t_crate\""));
        assert!(o.lua.contains("name = \"Crate\""));
        assert!(o.lua.contains("[ \"bk_t_crate:furniture__oak\" ] = { vmt = \"t/pieces/bk_t_crate/furniture__oak\" }"), "{}", o.lua);
        assert!(o.lua.contains("fp = { 2, 1 }"));
        // Bonk's south face is the piece's front: STHC's +X, the Furnish arrow's way
        assert!(o.lua.contains("{ n = { 1, 0, 0 }"), "{}", o.lua);
        assert!((o.maxs.x - 16.0).abs() < 1e-3 && (o.maxs.y - 32.0).abs() < 1e-3);
        assert_eq!(to_game(v3(0.0, -1.0, 0.0)), v3(1.0, 0.0, 0.0));
        assert_eq!(to_game(v3(1.0, 0.0, 0.0)), v3(0.0, 1.0, 0.0));
        assert!(o.lua.contains("role = \"r1\""));
        // every face winds counter-clockwise from outside
        for line in o.lua.lines().filter(|l| l.trim_start().starts_with("{ n = {")) {
            let nums: Vec<f32> = line.replace(['{', '}', ',', '='], " ").split_whitespace().filter_map(|x| x.parse().ok()).collect();
            let n = v3(nums[0], nums[1], nums[2]);
            let p: Vec<V3> = nums[3..].chunks(5).map(|c| v3(c[0], c[1], c[2])).collect();
            assert_eq!(p.len(), 4);
            let c = (p[1] - p[0]).cross(p[2] - p[0]);
            assert!(c.dot(n) > 0.0, "{line}");
        }
        // no collision asked for
        let inp0 = ExportInput { phys_mode: -1, ..inp };
        assert_eq!(export(&e, &inp0).unwrap().hulls, 0);
        assert!(export(&e, &ExportInput { phys_mode: 0, ..inp0 }).unwrap().hulls == 0);
    }

    #[test]
    fn skins_become_styles() {
        let mut e = box_model();
        let b = e.doc.add_brush(v3(-4.0, -4.0, 30.0), v3(4.0, 4.0, 40.0));
        for f in &mut e.doc.brush_mut(b).unwrap().faces {
            f.material = "deco/brass".into();
        }
        e.doc.add_skin(0);
        e.doc.variants.skins[0].name = "Walnut".into();
        e.doc.skin_swap("furniture/oak", "furniture/walnut");
        e.doc.add_skin(0);
        e.doc.variants.skins[1].name = "Plain".into();
        e.doc.skin_hide(&[b], true);
        let clear = vec![];
        let inp = ExportInput { id: "bk_t_x", name: "x", vmt_dir: "t/p/bk_t_x", clear: &clear, phys_mode: -1, detail: 16.0, colors: &[], finishes: &[] };
        let o = export(&e, &inp).unwrap();
        assert!(o.lua.contains("{ name = \"Walnut\", color = "), "{}", o.lua);
        assert!(o.lua.contains("r1 = \"bk_t_x:furniture__walnut\""), "{}", o.lua);
        assert!(o.lua.contains(&format!("h{b}_2 = \"bk_t_x:bonk_hidden\"")), "{}", o.lua);
        assert!(o.lua.contains(&format!("h{b}_2 = \"bk_t_x:deco__brass\"")), "{}", o.lua);
        assert!(o.materials.contains(&"furniture/walnut".to_string()));
        assert!(o.materials.contains(&HIDDEN.to_string()));
        assert!(o.lua.contains("[ \"bk_t_x:bonk_hidden\" ] = { vmt = \"t/p/bk_t_x/bonk_hidden\", clear = true }"), "{}", o.lua);
    }

    #[test]
    fn colors_use_sthc_tinted_materials() {
        let mut e = box_model();
        let a = e.doc.brushes[0].id;
        e.doc.brush_mut(a).unwrap().faces[0].material = "colors/d06030".into();
        e.doc.brush_mut(a).unwrap().faces[1].material = "colors/my red".into();
        e.doc.add_skin(0);
        e.doc.variants.skins[0].name = "Blue".into();
        e.doc.skin_swap("colors/d06030", "colors/2040ff");
        let clear = vec![];
        let colors = vec![("colors/my red".to_string(), [200u8, 10, 10])];
        let finishes = vec![("colors/my red".to_string(), "metal".to_string())];
        let inp = ExportInput { id: "bk_t_c", name: "c", vmt_dir: "t/p/bk_t_c", clear: &clear, phys_mode: -1, detail: 16.0, colors: &colors, finishes: &finishes };
        let o = export(&e, &inp).unwrap();
        // no VMT for colours: only the oak texture needs one
        assert_eq!(o.materials, vec!["furniture/oak".to_string()]);
        assert!(o.lua.contains("mat = \"paint\", role = \"r1\""), "{}", o.lua);
        assert!(o.lua.contains("mat = \"metal\", role = \"r2\""), "{}", o.lua);
        assert!(o.lua.contains("r1 = \"#d06030\""), "{}", o.lua);
        assert!(o.lua.contains("r2 = \"#c80a0a\""), "{}", o.lua);
        assert!(o.lua.contains("r1 = \"#2040ff\""), "{}", o.lua);
        assert!(o.lua.contains("r3 = \"#ffffff\""), "{}", o.lua);
        assert!(o.lua.contains("{ name = \"Blue\", color = \"#2040ff\""), "{}", o.lua);
        assert!(!o.lua.contains("colors__"), "{}", o.lua);
        assert_eq!(color_of("colors/0a0B0c"), Some([10, 11, 12]));
        assert_eq!(color_of("walls/brick"), None);
    }

    #[test]
    fn nothing_painted_is_an_error() {
        let mut e = Editor::new();
        e.doc.add_brush(v3(0.0, 0.0, 0.0), v3(8.0, 8.0, 8.0));
        let clear = vec![];
        let inp = ExportInput { id: "bk_x", name: "x", vmt_dir: "x", clear: &clear, phys_mode: 1, detail: 16.0, colors: &[], finishes: &[] };
        assert!(export(&e, &inp).is_err());
    }

    /// Writes a sample model (a side table: oak top, dark legs, a walnut style)
    /// to $BONK_TC_SAMPLE, for trying the export end to end.
    #[test]
    #[ignore]
    fn write_sample_model() {
        let Some(path) = std::env::var_os("BONK_TC_SAMPLE") else { return };
        let mut e = Editor::new();
        e.doc.origin = v3(0.0, 0.0, 0.0);
        let top = e.doc.add_brush(v3(-14.0, -22.0, 24.0), v3(14.0, 22.0, 26.0));
        for f in &mut e.doc.brush_mut(top).unwrap().faces {
            f.material = "furniture/oak".into();
        }
        for (x, y) in [(-12.0, -20.0), (10.0, -20.0), (-12.0, 18.0), (10.0, 18.0)] {
            let l = e.doc.add_brush(v3(x, y, 0.0), v3(x + 2.0, y + 2.0, 24.0));
            for f in &mut e.doc.brush_mut(l).unwrap().faces {
                f.material = "colors/2a2c2e".into();
            }
        }
        e.doc.piece.name = "Bonk side table".into();
        e.doc.piece.cat = "living".into();
        e.doc.piece.top = true;
        e.doc.piece.tip = "A test piece made in Bonk! T&C Edition.".into();
        e.doc.add_skin(0);
        e.doc.variants.skins[0].name = "White legs".into();
        e.doc.skin_swap("colors/2a2c2e", "colors/f0f0ec");
        crate::bonk_test_add_collision(&mut e);
        std::fs::write(path, crate::io::write(&e)).unwrap();
    }
}
