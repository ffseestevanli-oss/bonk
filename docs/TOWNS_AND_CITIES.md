<p align="center">
  <img src="../assets/bonk.svg" width="128" alt="Bonk! icon">
</p>

<h1 align="center">Bonk! Towns &amp; Cities mode</h1>

<p align="center">
  <b>Hand-crafted furniture for Steventechno's Towns &amp; Cities.</b><br>
  The Bonk brush modeler, rebuilt to export Lua Furnish pieces straight into an addon folder.
  No studiomdl, no MDL, no Proton compile step.
</p>

<p align="center">
  <a href="../LICENSE"><img alt="License: GPL-3.0-or-later" src="https://img.shields.io/badge/license-GPL--3.0--or--later-blue"></a>
  <img alt="Platform: Linux" src="https://img.shields.io/badge/platform-Linux%20%7C%20Steam%20Deck-informational">
  <img alt="Rust + Qt 6" src="https://img.shields.io/badge/built%20with-Rust%20%2B%20Qt%206-orange">
</p>

---

This is what Bonk does in **Towns &amp; Cities mode** (File → Mode → Towns &amp; Cities). Where this page
says "T&amp;C Edition", read "Towns &amp; Cities mode": it began as a separate edition and is now a mode of
the one Bonk. Building and installing are in the main [README](../README.md).

## What Towns &amp; Cities mode does

Build a piece with brushes, press **F9 (File → Export to Towns &amp; Cities)**, and the project's
`addon/<project>/` folder holds a ready addon:

```
lua/st_homeconstruct/zz_bonk_<project>/sh_bk_<project>_<model>.lua   the piece (shape, collision, styles)
lua/st_homeconstruct/zz_bonk_<project>/sv_bonk_downloads.lua         resource.AddSingleFile for every material
materials/<texture pool>/*.vtf                                        textures
materials/<texture pool>/pieces/<piece id>/*.vmt                      the piece's VMTs
materials/st_homeconstruct/ui/tools/living_<piece id>.png             Furnish catalogue icon
addon.json
```

Drop that folder into `garrysmod/addons` (or use File → Copy to GMod Addons Folder) and the
piece appears in Build Mode → Furnish → Towns &amp; Cities, under the room picked in
**File → Piece Properties** (Ctrl+P), where you also set its name, placement (floor, tables
and shelves, wall, hanging), whether it carries small pieces on top, and its tooltip.

- **Colors are Towns &amp; Cities colors.** A Color tile tints one of T&amp;C's own materials
  (paint, metal, oak, walnut, fabric, leather, ceramic, glass, clear glass, mirror, plant)
  the same way the built-in furniture is colored. No VTFs are made for them. Double-click a
  color to pick its finish.
- **Skins are styles.** Each skin becomes a style on the piece's swatch card; a skin can swap
  textures and colors or hide brushes.
- **Collision** comes from the collision layer as convex hulls (or is generated from the
  visual brushes); Towns &amp; Cities builds the physics from them.
- **Multiplayer-ready.** The piece is shared Lua, so the server sends it to every client,
  late joiners included; the download list makes clients fetch the materials.
- **Grid and Walls buddies.** Measurement Buddies → Grid shows Towns &amp; Cities' own grid at
  true size (64-unit cells, 32-unit footprint squares, the 128 ceiling); Walls draws reference
  walls the way the game does (drag to build, Shift+drag for a room, right-drag to delete;
  straight or at 45°, 8 thick, 128 tall) to build against. Neither is ever exported.
- **Budget** meters show Towns &amp; Cities' limits: triangles per material (hard: one mesh
  per material), total triangles, materials and collision pieces.

Pieces need a Towns &amp; Cities build with `LV.AddCustomPiece` (custom piece API 1).
South (down in Bonk's top view, where the origin's green arrow points) is the front of the piece in game, and `z = 0` the floor it stands on.

## Editing

- **Hammer-style editing:** four views, brushes you draw, size, move, rotate, mirror, clip
  (Bisect) and edit vertex by vertex, with Hammer-style keys available.
- **Shapes and quick building:** blocks, cylinders, wedges, spikes and orbs with a sides slider,
  right-drag Quick Draw for walls and floors, multi-vertex move / rotate / scale, and copy and
  paste between models and projects (textures come along).
- **Hold-key editing:** hold G to grab, S to size, R to rotate or Shift to carry a copy, from
  anywhere in a view. Moves lock to one axis (Alt frees them), the corner of the view says what
  the held key does, and the 3D view takes the editing keys too when you're not flying.
- **Textures done right:** a Texture Picker with folders, Face Select & Paint, Hammer-style
  alignment (shift, scale, rotate, justify, wrap, Texture Lock), and Material Properties that
  become the VMT: shaders, surface type, transparency, phong, normal / detail / mask maps,
  reflections, and scrolling, pulsing or animated materials that play in the 3D view.
- **Built-in VTF conversion:** drop PNG or JPG files in and Bonk writes the VTFs itself.
- **Collision models:** a separate collision layer you shape yourself, or one generated from the
  visual brushes (complete, or simplified automatically), with a live Budget bar.
- **Import from Hammer:** open a `.vmf` with its texture alignment, groups and visgroups, and
  bring its materials along from a `materials` folder or a Workshop `.gma`.
- **Projects:** one folder per addon, shared textures, and a start screen with recent projects
  and models.
- **Walk it:** press <kbd>`</kbd> to walk around your model on its collision, as the player would
  (jump, crouch, climb steps).
- **Simple or Advanced:** Bonk starts simple; Settings → Advanced mode shows every expert tool.
- **Help built in:** Help → Bonk! Guide (F1) has every key and tool, a search box and a cheat
  sheet.

## Requirements

- Linux (made on Bazzite / KDE Plasma; any desktop works), or a Steam Deck in desktop mode.
- **To test and publish pieces:** Steam with **Garry's Mod** and Towns &amp; Cities. Bonk finds
  Garry's Mod automatically, including Flatpak Steam. Exporting itself needs nothing else.
- **To build Bonk:** Rust and Qt 6 (see below).

Bonk only touches the Garry's Mod folder for two things: writing
`garrysmod/addons/<project>` when you choose File → Copy to GMod Addons Folder, and running its
`gmad` / `gmpublish` when you publish from File → Manage Workshop. Your Steam profile is only used
by gmpublish, to list and upload your Workshop addons; Bonk asks before using it, and fetches your
addons' thumbnails and dates from Steam's public Workshop lookup.

## Downloads

Each release on the [Releases page](../../releases) has two **AppImages**, Bonk itself and the
standalone **Bonk Spawnlist Creator** (make them executable and run them), and a **Flatpak**
bundle with both (`flatpak install --user Bonk.flatpak`), built by GitHub Actions from the tagged
source. Or build it yourself:

## Building

### The easy way

Download the source (a release archive, or `git clone`), then double-click **Build Bonk.sh**
(or run it from a terminal). It checks for Rust, a C++ compiler and Qt 6, offers to install
what's missing, builds Bonk, and puts the program with a desktop launcher in `Built Binaries`.
It can also add Bonk to your application menu.

On immutable systems (Bazzite, SteamOS, Silverblue/Kinoite, Bluefin, Aurora, openSUSE Aeon…)
nothing is installed on the base system: the build runs inside a distrobox or toolbox container.

```sh
git clone https://github.com/ffseestevanli-oss/bonk.git
cd bonk
./"Build Bonk.sh"
```

### By hand

You need Rust (via [rustup](https://rustup.rs)) and the Qt 6 base development package:

| Distro | Package(s) |
|---|---|
| Arch / EndeavourOS / SteamOS | `qt6-base` |
| Fedora | `qt6-qtbase-devel` |
| Ubuntu / Kubuntu / Debian / KDE neon | `qt6-base-dev qt6-base-dev-tools libgl-dev` |
| openSUSE | `qt6-base-devel qt6-openglwidgets-devel` |

```sh
cargo build --release      # the program ends up in target/release/bonk
cargo test                 # the test suite
```

`build.rs` finds Qt through pkg-config, then `qmake6` / `qmake`. To use a specific Qt, set
`QMAKE=/path/to/qt6/bin/qmake`. Bonk has no crate dependencies.

### Wayland note (Plasma 6)

Mouselook warps the cursor, and native Wayland doesn't allow normal apps to do that, so Bonk runs
through XWayland automatically on Wayland sessions. Set `BONK_WAYLAND=1` to force native Wayland
(mouselook will then hit the screen edges). Plasma 6 uses Meta, not Alt, for dragging windows,
so Alt+drag reaches Bonk; if you changed that setting, Alt+drag will move the window instead.

## Getting started

1. Open Bonk. The start screen offers **New Project**.
2. Drop PNG or JPG textures onto the Texture Picker, draw brushes with the Block tool (2), and
   paint faces with Face Select & Paint (6). Or bring in a Hammer map with
   **File → Import VMF…** (Ctrl+I).
3. Set its name, room and placement in **File → Piece Properties** (Ctrl+P).
4. Add a collision layer in the Layers pane, or let Bonk generate one when you export.
5. **File → Export to Towns &amp; Cities** (F9), then **File → Copy to GMod Addons Folder**
   (Ctrl+Shift+E).

Press **F1** at any time for the guide page about the tool you're using.

## Reporting bugs

Please [open an issue](../../issues/new/choose). If Bonk crashed, it wrote a log to
`~/.local/share/bonk/crash.log` and mentions it the next time it starts: attach that file.
**Help → About Bonk! → System Info** copies the versions and paths that help too.

## Project layout

```
Build Bonk.sh     one-click builder (installs what's missing, uses a container on immutable systems)
build.rs          finds Qt 6 and compiles the C++ host
assets/           the app icon and tool panel icons
cpp/host.cpp      Qt main window, docks, viewports, menus, projects, texture picker, settings, compiling
cpp/guide.inc     the Bonk! Guide (Help → F1) and the About dialog
cpp/importer.inc  Source material sources (folders, .gma) and the import dialogs
src/main.rs       C ABI bridge between Qt and the editor, crash log
src/editor.rs     tools, 2D views, camera, input handling
src/doc.rs        convex brushes, selection, groups, layers, undo/redo
src/io.rs         .bpmdl save / load
src/geom.rs       convex hulls, planes, picking
src/render.rs     OpenGL 3.3 core renderer for the 2D and 3D views
src/tex.rs        per-face texture mapping: lock, wrap, justify, fit
src/texstore.rs   decoded texture images handed over from Qt
src/export.rs     SMD export for studiomdl
src/vmf.rs        KeyValues, VMF import, VMT parsing
src/vtf.rs        VTF 7.2 writer with DXT1 / DXT5 compression
src/vtfread.rs    VTF 7.0–7.5 reader
src/mdl.rs        compiled model (.mdl / .vvd / .vtx) reader, for spawn icons of addon models
src/walk.rs       walk mode: the player against the collision model
src/collision.rs  simplified collision, joining brushes
packaging/        AppImage script, Flatpak test manifest, desktop files and AppStream metadata
src/gl.rs         tiny GL function loader
src/math.rs       vectors and matrices
```

See [CONTRIBUTING.md](CONTRIBUTING.md) for how the pieces fit together and how to send changes.

## Roadmap

- [x] Editor core: convex brushes, vertex tool, rotate, sizing, Bisect, Hammer-style keys
- [x] Layers (visual / collision), groups, scale mannequin, model origin, selection box
- [x] Projects, Texture Picker, textured 3D view, texture tools, Material Properties, VTF conversion
- [x] T&amp;C Edition: Lua Furnish piece export, T&amp;C colors and finishes, skins as styles, Piece Properties
- [x] VMF import with materials from folders or Workshop `.gma` files
- [x] Hold-key editing everywhere: G grab with axis lock, H hide, mirror, 3D nudging, FOV
- [x] Modeling power: Quick Draw, primitives, multi-vertex editing, copy between models, overlap check
- [x] Simplified collision, joining brushes, mass presets, compiler choice
- [x] Spawnlist Editor: spawn menu categories, category icons, framed spawn icons, written into the addon
- [x] Prefabs, settings in tabs, a low-resolution mode with Bonk's own pixel font
- [x] Workshop publishing: your addons, new submissions and updates, thumbnails from a model
- [x] Shader work: shader picker (incl. MonitorScreen), more texture slots, live VMT editing
- [x] Animated, scrolling and pulsing materials; texture find / replace; paint by dragging
- [x] Skins (material swaps, hidden brushes), bodygroups, LODs and a model preview
- [x] Simple / Advanced modes, walk mode, the Spawnlist Creator, AppImage and Flatpak builds
- [ ] Flathub release

Every release is listed in [CHANGELOG.md](CHANGELOG.md).

## Credits

Authored by **Claude Opus 5.5** (Anthropic), designed with input from **Steventechno**.
Designs inspired by Valve's Hammer editor, VTFEdit, SketchUp and Blender.

## License

Bonk! Model Prop-Inator! T&amp;C Edition is free software: you can redistribute it and/or modify it under the
terms of the **GNU General Public License, version 3 or (at your option) any later version**.
See [LICENSE](LICENSE).

Bonk is not affiliated with or endorsed by Valve Corporation or Facepunch Studios. Garry's Mod,
Source, Hammer, Steam and Proton are trademarks of their respective owners. Bonk does not include
any of their software.
