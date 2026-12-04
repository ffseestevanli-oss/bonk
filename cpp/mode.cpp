// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Steventechno and the Bonk! contributors
//
// File → Mode: picks which of Bonk's two interfaces runs (see mode.h).

#include "mode.h"

#include <QAction>
#include <QActionGroup>
#include <QCoreApplication>
#include <QFileInfo>
#include <QMenu>
#include <QMessageBox>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSettings>
#include <QString>
#include <QTimer>
#include <QWidget>

extern "C" int bonk_qt_run_propper(int *argc, char **argv);
extern "C" int bonk_qt_run_tc(int *argc, char **argv);

namespace bonkmode {

namespace {

Mode gCurrent = Propper;

/// The choice lives in its own small file (~/.config/bonk/mode.ini), apart
/// from either mode's settings: it's read before there is an application.
QSettings store() { return QSettings(QSettings::IniFormat, QSettings::UserScope, QStringLiteral("bonk"), QStringLiteral("mode")); }

Mode parse(const QString &s, Mode fallback) {
    const QString v = s.trimmed().toLower();
    if (v == QStringLiteral("tc") || v == QStringLiteral("towns") || v == QStringLiteral("towns-cities") || v == QStringLiteral("townscities")) return TownsCities;
    if (v == QStringLiteral("propper") || v == QStringLiteral("prop")) return Propper;
    return fallback;
}

Mode saved() {
    QSettings s = store();
    return parse(s.value(QStringLiteral("mode")).toString(), Propper);
}

void save(Mode m) {
    QSettings s = store();
    s.setValue(QStringLiteral("mode"), m == TownsCities ? QStringLiteral("tc") : QStringLiteral("propper"));
    s.sync();
}

} // namespace

Mode current() { return gCurrent; }

void addMenu(QMenu *file, QWidget *window, std::function<QString()> currentFile) {
    QMenu *menu = file->addMenu(QStringLiteral("&Mode"));
    menu->setToolTipsVisible(true);
    auto *group = new QActionGroup(menu);
    struct Item { Mode mode; const char *name, *tip; };
    static const Item items[] = {
        {Propper, "&Propper", "Props for Garry's Mod: models compiled with studiomdl"},
        {TownsCities, "&Towns && Cities", "Pieces for Steventechno's Towns & Cities: exported as Lua, with the live link to the game"},
    };
    for (const Item &it : items) {
        QAction *a = menu->addAction(QString::fromUtf8(it.name));
        a->setCheckable(true);
        a->setChecked(it.mode == gCurrent);
        a->setToolTip(QString::fromUtf8(it.tip));
        group->addAction(a);
        const Mode mode = it.mode;
        QObject::connect(a, &QAction::triggered, window, [=] {
            auto recheck = [group] {
                for (QAction *x : group->actions()) x->setChecked(false);
                group->actions().at(gCurrent == TownsCities ? 1 : 0)->setChecked(true);
            };
            if (mode == gCurrent) {
                recheck();
                return;
            }
            const QString name = mode == TownsCities ? QStringLiteral("Towns & Cities") : QStringLiteral("Propper");
            if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES") &&
                QMessageBox::question(window, QStringLiteral("Mode"),
                                      QStringLiteral("Switch to %1 mode? Bonk closes and opens again in that mode.").arg(name),
                                      QMessageBox::Ok | QMessageBox::Cancel, QMessageBox::Ok) != QMessageBox::Ok) {
                recheck();
                return;
            }
            const QString model = currentFile ? currentFile() : QString();
            const Mode before = saved();
            save(mode);
            if (!window->close()) { // unsaved work, and the answer was Cancel
                save(before);
                recheck();
                return;
            }
            // the AppImage's own file, not the copy mounted for this run
            QString program = qEnvironmentVariable("APPIMAGE");
            if (program.isEmpty() || !QFileInfo::exists(program)) program = QCoreApplication::applicationFilePath();
            QProcess next;
            next.setProgram(program);
            if (!model.isEmpty() && QFileInfo::exists(model)) next.setArguments({model});
            QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
            env.remove(QStringLiteral("BONK_MODE")); // a mode forced for this run doesn't outlive it
            env.remove(QStringLiteral("BONK_SWITCH_TO"));
            next.setProcessEnvironment(env);
            next.startDetached();
            QCoreApplication::quit();
        });
    }
    file->addSeparator();
    // developer aid: BONK_SWITCH_TO=tc|propper picks that mode shortly after the window opens
    if (qEnvironmentVariableIsSet("BONK_SWITCH_TO")) {
        QAction *a = group->actions().at(parse(qEnvironmentVariable("BONK_SWITCH_TO"), gCurrent) == TownsCities ? 1 : 0);
        QTimer::singleShot(1500, a, [a] { a->trigger(); });
    }
}

} // namespace bonkmode

/// Bonk's entry from Rust: run the interface of the mode in use. BONK_MODE
/// (propper / tc) picks one for this run without changing the saved choice.
extern "C" int bonk_qt_run(int *argc, char **argv) {
    using namespace bonkmode;
    gCurrent = parse(qEnvironmentVariable("BONK_MODE"), saved());
    return gCurrent == TownsCities ? bonk_qt_run_tc(argc, argv) : bonk_qt_run_propper(argc, argv);
}
