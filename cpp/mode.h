// SPDX-License-Identifier: GPL-3.0-or-later
// Bonk's two modes (File → Mode):
//   Propper          props for Garry's Mod, compiled with studiomdl (the default)
//   Towns & Cities   Lua pieces for Steventechno's Towns & Cities
// Each mode has its own interface: cpp/host.cpp (Propper) and cpp/tc/host.cpp
// (Towns & Cities), over the one Rust editor. The mode is chosen when Bonk
// starts; switching saves the choice and starts Bonk again.
#pragma once

#include <functional>

class QMenu;
class QString;
class QWidget;

namespace bonkmode {

enum Mode { Propper = 0, TownsCities = 1 };

/// The mode this run of Bonk is in.
Mode current();

/// File → Mode, put first in `file` with a separator after it. Picking the
/// other mode closes `window` (so unsaved work is asked about as usual) and
/// starts Bonk again in that mode, reopening `currentFile()` if there is one.
void addMenu(QMenu *file, QWidget *window, std::function<QString()> currentFile);

} // namespace bonkmode
