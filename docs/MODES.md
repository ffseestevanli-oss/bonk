# Modes: how Towns & Cities mode sits in Bonk

Bonk has two modes, picked in **File → Mode**: **Propper** (the default) and
**Towns & Cities**. This page is for whoever brings this tree into the main
Bonk repository. It was made on top of commit `619a9e0` ("Spawnlist folders in
Bonk Projects/Spawnlist; separate Creator AppImage").

## The shape of it

Towns & Cities mode began as a fork, the "T&C Edition", which rewrote a good
part of the Qt interface (the studiomdl compile became a Lua export, with a
live link, its own Model Properties, its own look). Rather than weave that
back through `cpp/host.cpp` line by line, each mode has its own interface file
over the one Rust editor:

| File | What it is |
| --- | --- |
| `cpp/host.cpp`, `cpp/guide.inc`, `cpp/prefabs.inc`, `cpp/variants.inc`, `cpp/workshop.inc` | Propper mode: the files as they were at `619a9e0`, plus the small changes listed below |
| `cpp/tc/host.cpp`, `cpp/tc/guide.inc`, `cpp/tc/prefabs.inc`, `cpp/tc/variants.inc`, `cpp/tc/workshop.inc` | Towns & Cities mode: the T&C Edition's versions of the same files |
| `cpp/spawnlist.inc`, `cpp/importer.inc` | Shared by both (`importer.inc` gained one method, `MatSource::modified`) |
| `cpp/mode.h`, `cpp/mode.cpp` | The Mode menu, the saved choice, and `bonk_qt_run`, which starts the right interface |
| `assets/tools/*.svg` | Propper's tool icons (unchanged) |
| `assets/tools/tc/*.svg` | Towns & Cities mode's tool icons (installed to `icons/tc/`) |

Everything in each host file is in an anonymous namespace, so the two link
side by side. Their entry points are `bonk_qt_run_propper` and
`bonk_qt_run_tc`; Rust still calls `bonk_qt_run`.

The mode is read when Bonk starts. Picking the other one saves the choice
(`~/.config/bonk/mode.ini`), closes the window the usual way (so unsaved work
is asked about) and starts Bonk again with the same model. `BONK_MODE=propper`
or `BONK_MODE=tc` picks a mode for one run.

Each mode keeps its own settings: Propper's are Bonk's (`bonk`), Towns &
Cities mode's are the T&C Edition's (`bonk-tc`).

## What changed in the Propper files

`cpp/host.cpp` against `619a9e0`:

- `#include "mode.h"`, and `bonkmode::addMenu(...)` as the first thing in the File menu.
- `bonk_qt_run` is now `bonk_qt_run_propper`; `packagedId` and `runSpawnlistCreator` are `static`.
- Mouse capture: `Viewport::strayed`, the early re-warp in `relDelta`, the hidden
  cursor in `MainWindow::syncPin` and its stand-in in `Viewport::paintOverlay`.

`cpp/guide.inc`: one new page, "Modes: Propper and Towns & Cities".

If the main repository's `cpp/host.cpp` has moved on since `619a9e0`, keep its
version and re-apply those three small changes; nothing else in it is needed.

That is what was done when this tree joined `main`: Propper's files are `main`'s
(Beta 8: Windows port, VPK and Steam game import) with those changes, and the
Beta 8 changes were ported into `cpp/tc/host.cpp`, `cpp/tc/workshop.inc` and
`cpp/tc/guide.inc` as well.

## What changed in Rust

All of it is additive, and shared by both modes:

- `src/sthc.rs` (the Lua export), `src/link.rs` (the live link), `src/tcfabs.rs`
  and `src/tcfabs_files.rs` (the built-in window and door prefabs): new files.
- `src/doc.rs`, `src/editor.rs`, `src/io.rs`, `src/main.rs`, `src/render.rs`: the
  Walls measurement buddy, the Towns & Cities grid, piece settings saved in the
  model (`tc_piece`, only written when set), the front arrow at the origin.
- `sthc::tc_mode()` (set by `bonk_set_tc_mode`, which only the Towns & Cities
  interface calls) keeps the front arrow and the Towns & Cities grid out of
  Propper mode.
- `render::legible`: 2D wireframes always stand out from the background.

`build.rs` compiles the three C++ files side by side. The packaging scripts
(`Build Bonk.sh`, the AppImage and Flatpak recipes) also install `icons/tc/`.

## Not done yet

- Features added to one interface file don't appear in the other until they're
  written there too. Bringing the two files together, one feature at a time,
  is the way to end that.
- Towns & Cities mode still calls itself "T&C Edition" in its window title and
  in the comment at the top of the Lua it writes.
