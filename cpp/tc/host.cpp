// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Steventechno and the Bonk! contributors

// Qt6 host for Bonk! Model Prop-inator!: main window, four OpenGL viewports,
// menus, toolbar, settings dialog, file handling and the Hammer-style "Z"
// mouselook capture. All editor logic and drawing is done in Rust through the
// bonk_* functions declared below.
//
// No Q_OBJECT classes are used, so no moc step is needed.

#include <QAction>
#include <QActionGroup>

#include "../mode.h"
#include <QApplication>
#include <QPainterPath>
#include <QRadialGradient>
#include <QRegularExpressionValidator>
#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#endif
#include <QButtonGroup>
#include <QVector3D>
#include <QCheckBox>
#include <QCloseEvent>
#include <QColorDialog>
#include <QComboBox>
#include <QCursor>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QDockWidget>
#include <QFileSystemWatcher>
#include <QFontDatabase>
#include <QRegularExpression>
#include <QSet>
#include <QSignalBlocker>
#include <QElapsedTimer>
#include <QFileDialog>
#include <QFileInfo>
#include <QFocusEvent>
#include <QFontMetrics>
#include <QFormLayout>
#include <QGraphicsEffect>
#include <QDoubleSpinBox>
#include <QPlainTextEdit>
#include <QProcess>
#include <QBuffer>
#include <QProcessEnvironment>
#include <QCryptographicHash>
#include <QStandardPaths>
#include <QLocale>
#include <QProgressDialog>
#include <QProgressBar>
#include <QPointer>
#include <QImageWriter>
#include <QDesktopServices>
#include <QUrl>
#include <QGridLayout>
#include <QTabBar>
#include <QMimeData>
#include <QDrag>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMenu>
#include <QTreeWidget>
#include <QListWidget>
#include <QInputDialog>
#include <QCollator>
#include <QHeaderView>
#include <QAbstractButton>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QImage>
#include <QImageReader>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMenuBar>
#include <QMessageBox>
#include <QMouseEvent>
#include <QOpenGLContext>
#include <QOffscreenSurface>
#include <QOpenGLFramebufferObject>
#include <QOpenGLFunctions>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#ifndef _WIN32
#include <sys/xattr.h>
#endif
#include <QShortcut>
#include <QStackedWidget>
#include <QTableWidget>
#include <QStyledItemDelegate>
#include <QOpenGLWidget>
#include <QPainter>
#include <QPushButton>
#include <QProxyStyle>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QSlider>
#include <QStandardItemModel>
#include <QSpinBox>
#include <QWidgetAction>
#include <QToolButton>
#include <QSplitter>
#include <QStatusBar>
#include <QStyleFactory>
#include <QSurfaceFormat>
#include <QTimer>
#include <QTabWidget>
#include <QRadioButton>
#include <QTextBrowser>
#include <QClipboard>
#include <QSysInfo>
#include <QTreeWidgetItemIterator>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWheelEvent>

#include <algorithm>
#include <csignal>
#include <map>
#include <cmath>
#include <functional>
#include <vector>

extern "C" {
typedef const void *(*BonkGetProc)(const char *);
typedef void (*BonkTextCb)(void *ctx, float x, float y, int align, const char *s, unsigned rgba);

void bonk_view_init(int view, BonkGetProc gp);
void bonk_view_paint(int view, float w, float h, float dpr, BonkTextCb cb, void *ctx);
void bonk_view_resize(int view, float w, float h);
unsigned bonk_mouse(int view, int kind, float x, float y, int button, int mods);
unsigned bonk_mouse_delta(float dx, float dy);
unsigned bonk_wheel(int view, float x, float y, float delta);
unsigned bonk_key(int view, int key, int pressed, int mods, int repeat);
unsigned bonk_focus_lost(int view);
unsigned bonk_tick(float dt);
unsigned bonk_command(int cmd);
int bonk_tool();
int bonk_render_preview(int view, int skin, const char *choices, int lod, float yaw, float pitch, float dist, float tx, float ty, float tz, float fov, int w, int h, int grid);
int bonk_preview_fit(int skin, const char *choices, int lod, float yaw, float pitch, float fov, float aspect, float *out);
const char *bonk_variants_info();
unsigned bonk_skin_op(int op, int index, const char *text);
unsigned bonk_bodygroup_op(int op, int id, const char *text, const char *text2);
unsigned bonk_set_lods(const char *text);
void bonk_lod_tris(float detail, int *out);
void bonk_thumb_grid(int on);
const char *bonk_prefab_text(const char *source);
float bonk_selection_lift();
int bonk_tc_prefabs_install(const char *dir);
void bonk_set_tc_mode(int on);
unsigned bonk_place_prefab(const char *text, int view, float x, float y, int keep, float lift);
const unsigned char *bonk_pixel_font(int *len);
int bonk_render_thumb(int view, const char *path, float yaw, float pitch, float dist, float tx, float ty, float tz, float fov, int w, int h);
int bonk_model_bounds(const char *path, float *out);
int bonk_model_fit(const char *path, float yaw, float pitch, float fov, float aspect, float *out);
int bonk_is_captured();
const char *bonk_status();
int bonk_save(const char *path);
int bonk_load(const char *path);
const char *bonk_last_error();
int bonk_is_dirty();
int bonk_link_install(const char *dir);
const char *bonk_link_literal(const char *lua_file, const char *icon);
unsigned long long bonk_doc_fingerprint();
void bonk_set_config(int nudge, int swap_alt, float grid_intensity, float r, float g, float b, float rot_snap);
int bonk_bisect_delete(); // the Bisect mode: 0 Split, 1 Split & Delete smaller, 2 larger
unsigned long long bonk_layers_rev();
int bonk_layer_count();
const char *bonk_layer_info(int i, int *out);
unsigned bonk_layer_op(int op, int id);
unsigned bonk_layer_rename(int id, const char *name);
int bonk_apply_material(const char *name);
const char *bonk_material_target();
int bonk_show_mannequins();
int bonk_show_tc_grid();
int bonk_tc_size(float *out);
void bonk_set_current_material(const char *name);
const char *bonk_current_material();
void bonk_texture_set(const char *name, int w, int h, const unsigned char *rgba);
void bonk_texture_remove(const char *name);
void bonk_texture_clear();
void bonk_texture_alpha(const char *name, int mode, float reference);
void bonk_texture_look(const char *name, float reflect, const char *reflectMask, int glow, const char *glowMask, float shine, float shineExp, const char *shineMask);
const char *bonk_model_path();
const char *bonk_mat_override(const char *name);
void bonk_set_mat_override(const char *name, const char *props);
int bonk_write_vtf(const char *path, int w, int h, const unsigned char *rgba, int flags);
int bonk_write_vtf_frames(const char *path, int w, int frame_h, int frames, const unsigned char *rgba, int flags);
void bonk_texture_anim(const char *name, int frames, float fps, float scroll_rate, float scroll_angle, int pulse_mode, float pmin, float pmax, float period);
int bonk_face_info(float *out);
unsigned bonk_face_set(int field, float value);
unsigned bonk_face_justify(int mode);
void bonk_set_tex_group(int on);
void bonk_set_texlock(int lock, int scale);
void bonk_set_shift_clone(int on);
int bonk_group_count();
const char *bonk_group_info(int i, int *out);
unsigned bonk_group_op(int op, int id);
unsigned bonk_group_rename(int id, const char *name);
void bonk_set_ghost_opacity(float a);
int bonk_editing_collision();
int bonk_view_flags();
void bonk_set_nodraw_look(int style, float r, float g, float b, float intensity, float width, float speed, int show2d);
void bonk_set_nodraw_flow(float px);
void bonk_set_sel_touch(int on);
void bonk_budget(int *out);
float bonk_grid();
int bonk_show_edges();
void bonk_set_show_edges(int on);
const char *bonk_budget_offenders(int kind, int select);
int bonk_material_usage(const char *name);
int bonk_rename_material(const char *old_name, const char *new_name);
int bonk_hold_view();
void bonk_set_model_path(const char *path);
int bonk_export_smd(const char *reference, const char *phys, int phys_mode, int *out);
const char *bonk_tc_piece();
void bonk_set_tc_piece(const char *text);
const char *bonk_tc_choices();
const char *bonk_tc_piece_id(const char *project, const char *model);
const char *bonk_tc_flat(const char *key);
int bonk_tc_color_of(const char *key, int *out);
const char *bonk_tc_export(const char *id, const char *name, const char *vmt_dir, const char *clear, const char *colors, const char *finishes,
                           int phys_mode, float detail, const char *lua_path, int *out);
int bonk_collision_pieces();
const char *bonk_used_materials();
const char *bonk_variant_export_info();
const char *bonk_set_color_prefix(const char *modelPath);
void bonk_set_fly(float min, float max, float lerp);
int bonk_debug_sel_bounds(float *out);
const char *bonk_vmf_scan(const char *path);
int bonk_vmf_import(const char *path, const char *skip);
const char *bonk_vmf_report();
int bonk_vtf_info(const unsigned char *data, size_t len, int *out);
const unsigned char *bonk_vtf_decode(const unsigned char *data, size_t len, int *w, int *h);
const char *bonk_parse_vmt(const char *text);
const char *bonk_clean_texture_path(const char *p);
const char *bonk_source_games(const char *libraries);
const char *bonk_game_title(const char *dir);
const char *bonk_content_list(const char *path, const char *prefix);
int bonk_content_extract_models(const char *path, const char *models, const char *dest);
int bonk_tidy_groups();
const char *bonk_hold_hint(int *out);
void bonk_selection_options(int *out);
void bonk_set_axis_lock(int on);
void bonk_set_collision_solid(int on);
void bonk_set_sel_box_wait(int on);
void bonk_set_fov(float deg);
int bonk_vertex_pick();
unsigned bonk_set_block_shape(int shape, int faces);
unsigned bonk_set_arch_thickness(float t);
void bonk_block_shape(int *out);
int bonk_place_kind();
const char *bonk_copy(const char *source, int cut);
unsigned bonk_paste(const char *text, int at_mouse);
const char *bonk_overlap_scan();
unsigned bonk_select_ids(const char *ids);
int bonk_selected_group();
int bonk_sel_box_mode();
int bonk_select_faces_with(const char *material);
int bonk_new_collision(int mode, float detail);
int bonk_simplify_count(float detail, int *out);
void bonk_set_simplify_detail(float d);
void bonk_set_join_exact(int on);
float bonk_mass();
void bonk_set_mass(float kg);
int bonk_replace_material(const char *find, const char *with, int selected_only);
const char *bonk_selected_face_materials();
}

#ifndef BONK_VERSION
#define BONK_VERSION "dev"
#endif

namespace {

/// A path as the Rust side expects it: UTF-8 on Windows (Rust's std converts it
/// to UTF-16), the locale's file name encoding elsewhere.
inline QByteArray rustPath(const QString &p) {
#ifdef _WIN32
    return p.toUtf8();
#else
    return QFile::encodeName(p);
#endif
}

const char *kAppName = "Bonk! Model Prop-Inator! T&C Edition";

/// Towns & Cities' build UI palette (st_homeconstruct/cl_skin.lua, the "mockup" skin):
/// dark slate panels, amber for what's selected, mint for view toggles.
namespace tc {
const QColor Base(28, 40, 48), Panel(36, 52, 62), Button(47, 67, 80), Hover(59, 84, 99), Pressed(40, 58, 70),
    Edge(63, 88, 102), Text(238, 244, 246), Dim(159, 178, 188), Amber(242, 184, 75), AmberInk(42, 29, 4),
    Mint(92, 198, 180), MintInk(6, 35, 30), Disabled(40, 50, 58), Field(22, 32, 39);
}

/// Compact UI (screens under 1440p unless Settings says otherwise)
bool gCompact = false;
/// Low-resolution mode (Settings → Appearance → Compact (Low Resolution)): Bonk Pixel,
/// unsmoothed, gLowPx pixels tall.
bool gLowRes = false, gPixelFont = false;
int gLowPx = 6;
QString gPixelFamily; // "Bonk Pixel", once registered

/// `f` at `rel` times the normal text size. In low-resolution mode that's a whole number of
/// pixels (whole multiples for Bonk Pixel, so it stays crisp); otherwise it scales the point size.
QFont uiScaled(QFont f, double rel) {
    if (gLowRes) {
        f.setPixelSize(gPixelFont ? gLowPx * std::max(1, int(std::lround(rel))) : std::max(6, int(std::lround(gLowPx * rel))));
        return f;
    }
    if (f.pointSizeF() > 0) f.setPointSizeF(f.pointSizeF() * rel);
    else if (f.pixelSize() > 0) f.setPixelSize(std::max(6, int(std::lround(f.pixelSize() * rel))));
    return f;
}
/// A compact size, or a smaller one in low-resolution mode.
int lowOr(int compact, int low) { return gLowRes ? low : compact; }
/// The system font, smoothed: for text drawn into icons and cursors, whatever the interface uses.
QFont smoothFont() {
    QFont f = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
    f.setStyleStrategy(QFont::PreferAntialias);
    return f;
}
/// `f` at `px` pixels as the regular interface draws it (≈12 px text), scaled for low resolution.
QFont uiPx(QFont f, int px) {
    if (gLowRes) return uiScaled(f, px / 12.0);
    f.setPixelSize(px);
    return f;
}
/// `f` at `pt` points as the regular interface draws it (≈9 pt text), scaled for low resolution.
QFont uiPt(QFont f, double pt) {
    if (gLowRes) return uiScaled(f, pt / 9.0);
    f.setPointSizeF(pt);
    return f;
}
constexpr double kPi = 3.14159265358979323846;

// Keep in sync with src/editor.rs
enum : unsigned { F_R3D = 1, F_R2D = 2, F_CAP_ON = 8, F_CAP_OFF = 16, F_TOOL = 32 };
enum Cmd {
    CMD_UNDO = 1, CMD_REDO, CMD_DELETE, CMD_SELECT_ALL, CMD_GRID_SMALLER, CMD_GRID_LARGER,
    CMD_TOOL_SELECT, CMD_TOOL_BLOCK, CMD_NEW, CMD_CENTER_2D, CMD_RELEASE_CAPTURE, CMD_CREATE_BLOCK,
    CMD_TOOL_VERTEX, CMD_QUANTIZE, CMD_TOOL_BISECT, CMD_BISECT_MODE_SPLIT, CMD_BISECT_MODE_DELETE, CMD_BISECT_APPLY,
    CMD_TOOL_MANNEQUIN, CMD_TOOL_ORIGIN, CMD_TOOL_FACE, CMD_ORIGIN_TO_SEL_BOTTOM, CMD_ORIGIN_TO_SEL_CENTER, CMD_TOGGLE_MANNEQUINS,
    CMD_GROUP, CMD_UNGROUP, CMD_IGNORE_GROUPS, CMD_TOGGLE_NODRAW_2D, CMD_DESELECT, CMD_TOGGLE_EDGES_3D,
    CMD_BISECT_MODE_DELETE_LARGER, CMD_HIDE_TOGGLE, CMD_MIRROR_H, CMD_MIRROR_V, CMD_TOGGLE_AXIS_LOCK, CMD_TOGGLE_BOX_TOUCH,
    CMD_TOGGLE_COLLISION_SOLID, CMD_TOGGLE_VERTEX_PICK, CMD_TOOL_CAR, CMD_TOGGLE_SEL_BOX_MODE,
    CMD_JOIN, CMD_JOIN_HULL, CMD_JOIN_EXACT, CMD_TOOL_WALL, CMD_TOGGLE_TC_GRID
};

const char *kViewNames[4] = {"camera", "top (x/y)", "front (y/z)", "side (x/z)"};

const void *getProc(const char *name) {
    QOpenGLContext *c = QOpenGLContext::currentContext();
    return c ? reinterpret_cast<const void *>(c->getProcAddress(name)) : nullptr;
}

int modsOf(Qt::KeyboardModifiers m) {
    int r = 0;
    if (m & Qt::ShiftModifier) r |= 1;
    if (m & Qt::ControlModifier) r |= 2;
    if (m & Qt::AltModifier) r |= 4;
    return r;
}

Qt::CursorShape cursorOf(unsigned c) {
    switch (c) {
    case 2: return Qt::CrossCursor;
    case 3: return Qt::SizeAllCursor;
    case 4: return Qt::SizeHorCursor;
    case 5: return Qt::SizeVerCursor;
    case 6: return Qt::SizeFDiagCursor;
    case 7: return Qt::SizeBDiagCursor;
    case 8: return Qt::ClosedHandCursor;
    case 9: return Qt::PointingHandCursor;
    case 10: return Qt::DragCopyCursor;
    default: return Qt::ArrowCursor;
    }
}

/// Lines Proton / Wine / the GPU driver print that have nothing to do with the model.
bool protonChatter(const QString &l) {
    if (l.isEmpty()) return false;
    static const QRegularExpression wineDbg(QStringLiteral("^[0-9a-f]{4,}:(fixme|err|warn|trace):"));
    return l.startsWith(QStringLiteral("Proton:")) || l.startsWith(QStringLiteral("fixme:")) || l.startsWith(QStringLiteral("wine:")) ||
           l.startsWith(QStringLiteral("WARNING: radv")) || l.contains(QStringLiteral("ntsync"), Qt::CaseInsensitive) ||
           l.startsWith(QStringLiteral("esync:")) || l.startsWith(QStringLiteral("fsync:")) || l.startsWith(QStringLiteral("ProtonFixes")) ||
           l.startsWith(QStringLiteral("pressure-vessel")) || wineDbg.match(l).hasMatch();
}

// ------------------------------------------------------------------ preferences

struct Prefs {
    bool nudge = true;
    bool swapAlt = false;
    int gridIntensity = 100; // percent
    QColor bg = QColor(20, 29, 35); // Towns & Cities' deep slate
    int rotSnap = 15; // degrees
    bool greyTools = false;      // tool buttons: system accent (false) or plain gray
    bool rememberBisect = false; // keep the Bisect mode between sessions
    int bisectMode = 0;          // the remembered Bisect mode (0 split, 1 delete smaller, 2 delete larger)
    bool applyOnClick = false;   // Texture Picker: clicking a swatch applies it
    bool shiftClone = true;      // hold Shift and move to clone the selection
    bool pinCursor = true;       // pin the cursor while holding S / Shift / R
    bool selInsideOnly = false;  // selection box takes only brushes fully inside it (default: what it touches)
    int toolLayout = 1;          // 0 icons, 1 list (default since 0.12), 2 compact list
    bool axisLock = true;        // G / Shift moves stay on one axis (Alt flips it while holding)
    bool selBoxWait = false;     // the selection box waits for Enter (the old way)
    bool collisionSolid = false; // View → Collision Look: Solid
    int fov = 75;                // 3D view field of view
    bool fovUnlocked = false;    // allow more than 120°
    bool askResize = true;       // ask to shrink oversized textures when they're added
    int density = 0;             // 0 auto (compact under 1440p), 1 compact (low resolution), 2 regular
    int lowPx = 6;               // low resolution: Bonk Pixel's size in px (6, 12 or 18)
    int settingsTab = 0;         // the Settings tab last open
    // Nodraw look
    int ndStyle = 0;             // 0 solid, 1 RGB cycle, 2 rainbow flow
    QColor ndColor = QColor(219, 189, 64);
    int ndIntensity = 60;        // percent
    int ndWidth = 6;             // stripe length in px (a stripe and the gap after it are each this long)
    int ndFlow = 72;             // Rainbow flow: px for one full rainbow
    int ndSpeed = 25;            // percent of 1 cycle/second
    bool nd2d = false;           // nodraw stripes in the 2D views
    // Budget limits (Towns & Cities pieces: Lua meshes)
    int budTris = 10922, budVerts = 6000, budMats = 12, budPieces = 48; // tris: per material (hard); the rest turn the bar yellow
    bool joinExactOnly = false;  // J only joins when the shape stays exactly the same
    double simplifyDetail = 8.0; // simplified collision: what counts as a detail (units)
    bool launchGmod = false;     // start Garry's Mod after exporting
    bool openAfterPublish = true; // show the Workshop page after publishing
    int flyMin = 300, flyMax = 600; // 3D flying speed (units / second): starts at min, eases up to max
    double flyLerp = 3.0;           // how quickly it eases up (per second)
    bool advanced = false;        // Advanced mode: every feature (Simple hides the expert ones)
    bool startScreen = true;     // show the start screen when Bonk opens
    // Garry's Mod
    QString gmodPath;            // empty = find it through Steam
    QString protonPath;          // empty = newest stable Proton (gmad / gmpublish only)
    bool exportAfterCompile = false;

    void load() {
        QSettings s;
        greyTools = s.value("tools/greyButtons", false).toBool();
        rememberBisect = s.value("tools/rememberBisectMode", false).toBool();
        bisectMode = s.value("tools/bisectMode", s.value("tools/bisectDelete", false).toBool() ? 1 : 0).toInt();
        applyOnClick = s.value("picker/applyOnClick", false).toBool();
        shiftClone = s.value("editing/holdShiftClone", true).toBool();
        pinCursor = s.value("editing/pinCursor", true).toBool();
        selInsideOnly = s.value("editing/selectionBoxInsideOnly", false).toBool(); // (0.11: replaces selectionBoxTouching)
        toolLayout = s.value("tools/layout", 1).toInt();
        if (!s.value("tools/layoutDefault012", false).toBool()) {
            toolLayout = 1; // 0.12 makes the list the default layout: everyone starts there once
            s.setValue("tools/layout", 1);
            s.setValue("tools/layoutDefault012", true);
        }
        axisLock = s.value("editing/axisLock", true).toBool();
        selBoxWait = s.value("editing/selectionBoxWaitsForEnter", false).toBool();
        collisionSolid = s.value("view/collisionSolid", false).toBool();
        fovUnlocked = s.value("view/fovUnlocked", false).toBool();
        fov = qBound(30, s.value("view/fov", 75).toInt(), fovUnlocked ? 170 : 120);
        askResize = s.value("textures/askResize", true).toBool();
        density = s.value("view/density", 0).toInt();
        lowPx = s.value("view/lowPx", 6).toInt();
        settingsTab = s.value("view/settingsTab", 0).toInt();
        ndStyle = s.value("nodraw/style", 0).toInt();
        ndColor = QColor(s.value("nodraw/color", "#dbbd40").toString());
        if (!ndColor.isValid()) ndColor = QColor(219, 189, 64);
        ndIntensity = s.value("nodraw/intensity", 60).toInt();
        ndWidth = s.value("nodraw/width", 6).toInt();
        ndFlow = s.value("nodraw/flow", 72).toInt();
        ndSpeed = s.value("nodraw/speed", 25).toInt();
        nd2d = s.value("nodraw/show2d", false).toBool();
        budTris = s.value("tcbudget/trianglesPerMaterial", 10922).toInt();
        budVerts = s.value("tcbudget/triangles", 6000).toInt();
        budMats = s.value("tcbudget/materials", 12).toInt();
        budPieces = s.value("tcbudget/collisionPieces", 48).toInt();
        joinExactOnly = s.value("editing/joinExactOnly", false).toBool();
        simplifyDetail = s.value("collision/simplifyDetail", 8.0).toDouble();
        launchGmod = s.value("gmod/launchAfterExport", false).toBool();
        openAfterPublish = s.value("workshop/openAfterPublish", true).toBool();
        advanced = s.value("ui/advanced", false).toBool();
        flyMin = s.value("fly/min", 300).toInt();
        flyMax = s.value("fly/max", 600).toInt();
        flyLerp = s.value("fly/lerp", 3.0).toDouble();
        startScreen = s.value("ui/startScreen", true).toBool();
        gmodPath = s.value("gmod/path").toString();
        protonPath = s.value("gmod/proton").toString();
        exportAfterCompile = s.value("gmod/exportAfterCompile", false).toBool();
        nudge = s.value("editing/arrowNudge", true).toBool();
        swapAlt = s.value("editing/swapAltDrag", false).toBool();
        rotSnap = s.value("editing/rotationSnap", 15).toInt();
        gridIntensity = s.value("view/gridIntensity", 100).toInt();
        bg = QColor(s.value("view/background", "#141d23").toString());
        if (!bg.isValid()) bg = QColor(20, 29, 35);
        if (!s.value("view/tcBackground", false).toBool()) {
            // the T&C Edition's first run: the old black default becomes T&C's slate
            if (bg == QColor(0, 0, 0)) bg = QColor(20, 29, 35);
            s.setValue("view/tcBackground", true);
        }
    }
    void save() const {
        QSettings s;
        s.setValue("editing/arrowNudge", nudge);
        s.setValue("editing/swapAltDrag", swapAlt);
        s.setValue("editing/rotationSnap", rotSnap);
        s.setValue("view/gridIntensity", gridIntensity);
        s.setValue("view/background", bg.name());
        s.setValue("tools/greyButtons", greyTools);
        s.setValue("tools/rememberBisectMode", rememberBisect);
        s.setValue("picker/applyOnClick", applyOnClick);
        s.setValue("editing/holdShiftClone", shiftClone);
        s.setValue("editing/pinCursor", pinCursor);
        s.setValue("editing/selectionBoxInsideOnly", selInsideOnly);
        s.remove("editing/selectionBoxTouching");
        s.setValue("tools/layout", toolLayout);
        s.setValue("editing/axisLock", axisLock);
        s.setValue("editing/selectionBoxWaitsForEnter", selBoxWait);
        s.setValue("view/collisionSolid", collisionSolid);
        s.setValue("view/fov", fov);
        s.setValue("view/fovUnlocked", fovUnlocked);
        s.setValue("textures/askResize", askResize);
        s.setValue("view/density", density);
        s.setValue("view/lowPx", lowPx);
        s.setValue("view/settingsTab", settingsTab);
        s.setValue("nodraw/style", ndStyle);
        s.setValue("nodraw/color", ndColor.name());
        s.setValue("nodraw/intensity", ndIntensity);
        s.setValue("nodraw/width", ndWidth);
        s.setValue("nodraw/flow", ndFlow);
        s.setValue("nodraw/speed", ndSpeed);
        s.setValue("nodraw/show2d", nd2d);
        s.setValue("tcbudget/trianglesPerMaterial", budTris);
        s.setValue("tcbudget/triangles", budVerts);
        s.setValue("tcbudget/materials", budMats);
        s.setValue("tcbudget/collisionPieces", budPieces);
        s.setValue("editing/joinExactOnly", joinExactOnly);
        s.setValue("collision/simplifyDetail", simplifyDetail);
        s.setValue("gmod/launchAfterExport", launchGmod);
        s.setValue("workshop/openAfterPublish", openAfterPublish);
        s.setValue("ui/advanced", advanced);
        s.setValue("fly/min", flyMin);
        s.setValue("fly/max", flyMax);
        s.setValue("fly/lerp", flyLerp);
        s.setValue("ui/startScreen", startScreen);
        s.setValue("gmod/path", gmodPath);
        s.setValue("gmod/proton", protonPath);
        s.setValue("gmod/exportAfterCompile", exportAfterCompile);
    }
    void apply() const {
        bonk_set_fly(float(flyMin), float(flyMax), float(flyLerp));
        bonk_set_config(nudge, swapAlt, gridIntensity / 100.0f, float(bg.redF()), float(bg.greenF()), float(bg.blueF()), float(rotSnap));
        bonk_set_shift_clone(shiftClone);
        bonk_set_sel_touch(!selInsideOnly);
        bonk_set_axis_lock(axisLock);
        bonk_set_sel_box_wait(selBoxWait);
        bonk_set_collision_solid(collisionSolid);
        bonk_set_fov(float(fov));
        bonk_set_join_exact(joinExactOnly);
        bonk_set_simplify_detail(float(simplifyDetail));
        bonk_set_nodraw_look(ndStyle, float(ndColor.redF()), float(ndColor.greenF()), float(ndColor.blueF()), ndIntensity / 100.0f,
                             float(ndWidth), ndSpeed / 100.0f, nd2d);
        bonk_set_nodraw_flow(float(ndFlow));
    }
    bool lightBg() const { return 0.2126 * bg.redF() + 0.7152 * bg.greenF() + 0.0722 * bg.blueF() > 0.5; }
};

struct Preset { const char *name; const char *color; };
const Preset kPresets[4] = {
    {"Hammer Black", "#000000"},
    {"Graphite", "#1d2026"},
    {"Midnight", "#0f1a33"},
    {"Paper", "#d8d8d2"},
};

// ------------------------------------------------------------------ color wheel

// Hue around the rim, saturation from the center outwards; brightness comes
// from the slider next to it.
class ColorWheel : public QWidget {
public:
    std::function<void(QColor)> onChange;

    explicit ColorWheel(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumSize(170, 170);
        setCursor(Qt::CrossCursor);
    }
    void setColor(const QColor &c) {
        float h, s, v;
        c.getHsvF(&h, &s, &v);
        if (h >= 0) hue = h; // keep the hue for grays
        sat = s;
        val = v;
        cache = QImage();
        update();
    }
    void setValue(float v) {
        val = v;
        cache = QImage();
        update();
        emitColor();
    }
    QColor color() const { return QColor::fromHsvF(hue, sat, val); }
    float value() const { return val; }

protected:
    void paintEvent(QPaintEvent *) override {
        int d = std::min(width(), height()) - 4;
        if (cache.width() != d) buildImage(d);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QPoint o((width() - d) / 2, (height() - d) / 2);
        p.drawImage(o, cache);
        double r = d / 2.0;
        double a = hue * 2 * kPi;
        QPointF m(o.x() + r + std::cos(a) * sat * r, o.y() + r - std::sin(a) * sat * r);
        p.setPen(QPen(Qt::black, 2));
        p.drawEllipse(m, 6, 6);
        p.setPen(QPen(Qt::white, 1.5));
        p.drawEllipse(m, 5, 5);
    }
    void mousePressEvent(QMouseEvent *e) override { pick(e->position()); }
    void mouseMoveEvent(QMouseEvent *e) override {
        if (e->buttons() & Qt::LeftButton) pick(e->position());
    }

private:
    float hue = 0, sat = 0, val = 0;
    QImage cache;

    void buildImage(int d) {
        cache = QImage(d, d, QImage::Format_ARGB32_Premultiplied);
        cache.fill(Qt::transparent);
        double r = d / 2.0;
        for (int y = 0; y < d; ++y) {
            for (int x = 0; x < d; ++x) {
                double dx = x + 0.5 - r, dy = r - (y + 0.5);
                double dist = std::sqrt(dx * dx + dy * dy);
                if (dist > r) continue;
                double h = std::atan2(dy, dx) / (2 * kPi);
                if (h < 0) h += 1;
                QColor c = QColor::fromHsvF(float(h), float(std::min(1.0, dist / r)), 1.0f);
                // soft edge
                double edge = std::min(1.0, r - dist);
                c.setAlphaF(float(edge));
                cache.setPixelColor(x, y, c);
            }
        }
    }
    void pick(QPointF pos) {
        int d = std::min(width(), height()) - 4;
        double r = d / 2.0;
        double dx = pos.x() - (width() / 2.0), dy = (height() / 2.0) - pos.y();
        double h = std::atan2(dy, dx) / (2 * kPi);
        if (h < 0) h += 1;
        hue = float(h);
        sat = float(std::min(1.0, std::sqrt(dx * dx + dy * dy) / r));
        if (val < 0.05f) val = 0.5f; // picking a hue on a black background should show something
        cache = QImage();
        update();
        emitColor();
    }
    void emitColor() {
        if (onChange) onChange(color());
    }
};


/// A path for display: native separators, home folder shown as ~.
QString tildePath(const QString &p) {
    QString n = QDir::cleanPath(p), h = QDir::homePath();
    if (n == h) return QStringLiteral("~");
    if (n.startsWith(h + QLatin1Char('/'))) n = QStringLiteral("~") + n.mid(h.size());
    return QDir::toNativeSeparators(n);
}

// ------------------------------------------------------------------ Garry's Mod & Proton

/// Where Steam, Garry's Mod and Proton live. Bonk only uses the GMod folder
/// when asked to write garrysmod/addons/<project>, and to run gmad / gmpublish
/// from Manage Workshop (through Proton when there's no Linux one).
struct SteamFind {
    QString steamRoot;
    QStringList libraries;
    QString gmodDir;    // .../steamapps/common/GarrysMod
    struct Proton { QString name, path; };
    std::vector<Proton> protons; // newest stable first
#ifdef _WIN32
    bool inFlatpak = false;
    /// Windows runs studiomdl, gmad and gmpublish directly: no Proton.
    static constexpr bool needsProton = false;

    static std::vector<QString> roots() {
        std::vector<QString> r;
        // Steam records where it lives in the registry
        for (const char *key : {"HKEY_CURRENT_USER\\Software\\Valve\\Steam", "HKEY_LOCAL_MACHINE\\SOFTWARE\\WOW6432Node\\Valve\\Steam",
                                "HKEY_LOCAL_MACHINE\\SOFTWARE\\Valve\\Steam"}) {
            QSettings reg(QString::fromLatin1(key), QSettings::NativeFormat);
            for (const char *v : {"SteamPath", "InstallPath"}) {
                const QString p = QDir::fromNativeSeparators(reg.value(QString::fromLatin1(v)).toString());
                if (!p.isEmpty()) r.push_back(p);
            }
        }
        for (const char *env : {"ProgramFiles(x86)", "ProgramFiles"}) {
            const QString pf = QDir::fromNativeSeparators(qEnvironmentVariable(env));
            if (!pf.isEmpty()) r.push_back(pf + QStringLiteral("/Steam"));
        }
        r.push_back(QStringLiteral("C:/Program Files (x86)/Steam"));
        return r;
    }
#else
    bool inFlatpak = QFileInfo::exists(QStringLiteral("/.flatpak-info"));
    static constexpr bool needsProton = true;

    static std::vector<QString> roots() {
#ifdef Q_OS_WIN
        std::vector<QString> w;
        const QString reg = QSettings(QStringLiteral("HKEY_CURRENT_USER\\Software\\Valve\\Steam"), QSettings::NativeFormat).value(QStringLiteral("SteamPath")).toString();
        if (!reg.isEmpty()) w.push_back(QDir::fromNativeSeparators(reg));
        w.push_back(QStringLiteral("C:/Program Files (x86)/Steam"));
        w.push_back(QStringLiteral("C:/Program Files/Steam"));
        return w;
#endif
        const QString h = QDir::homePath();
        return {h + QStringLiteral("/.local/share/Steam"), h + QStringLiteral("/.steam/steam"), h + QStringLiteral("/.steam/root"),
                h + QStringLiteral("/.var/app/com.valvesoftware.Steam/.local/share/Steam"),
                h + QStringLiteral("/.var/app/com.valvesoftware.Steam/data/Steam")};
    }
#endif

    static bool isGmod(const QString &gmod) { return !gmod.isEmpty() && QFileInfo::exists(gmod + QStringLiteral("/garrysmod")); }

    void detect() {
        libraries.clear();
        protons.clear();
        steamRoot.clear();
        for (const QString &r : roots()) {
            const QString vdf = r + QStringLiteral("/steamapps/libraryfolders.vdf");
            if (!QFileInfo::exists(r + QStringLiteral("/steamapps"))) continue;
            const QString canon = QFileInfo(r).canonicalFilePath();
            if (steamRoot.isEmpty()) steamRoot = canon;
            if (!libraries.contains(canon)) libraries << canon;
            QFile f(vdf);
            if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                static const QRegularExpression re(QStringLiteral("\"path\"\\s+\"([^\"]+)\""));
                auto it = re.globalMatch(QString::fromUtf8(f.readAll()));
                while (it.hasNext()) {
                    QString p = QFileInfo(it.next().captured(1).replace(QStringLiteral("\\\\"), QStringLiteral("/"))).canonicalFilePath();
                    if (!p.isEmpty() && !libraries.contains(p)) libraries << p;
                }
            }
        }
        // Garry's Mod (a folder chosen in Settings wins)
        gmodDir = QSettings().value("gmod/path").toString();
        if (!isGmod(gmodDir)) {
            gmodDir.clear();
            for (const QString &lib : libraries) {
                const QString g = lib + QStringLiteral("/steamapps/common/GarrysMod");
                if (QFileInfo::exists(g + QStringLiteral("/garrysmod"))) {
                    gmodDir = g;
                    break;
                }
            }
        }
        // Proton: Steam's, then custom ones (compatibilitytools.d)
        auto add = [this](const QString &dir) {
            if (QFileInfo::exists(dir + QStringLiteral("/proton"))) {
                const QString n = QFileInfo(dir).fileName();
                for (const Proton &p : protons)
                    if (p.name == n) return;
                protons.push_back({n, dir + QStringLiteral("/proton")});
            }
        };
        for (const QString &lib : libraries) {
            QDir common(lib + QStringLiteral("/steamapps/common"));
            for (const QString &d : common.entryList({QStringLiteral("Proton*")}, QDir::Dirs | QDir::NoDotAndDotDot)) add(common.absoluteFilePath(d));
        }
        for (const QString &r : roots()) {
            QDir ct(r + QStringLiteral("/compatibilitytools.d"));
            for (const QString &d : ct.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) add(ct.absoluteFilePath(d));
        }
        // newest stable first ("Proton 9.0" > "Proton 8.0"), then Experimental / Hotfix / others
        auto rank = [](const QString &n) -> double {
            static const QRegularExpression v(QStringLiteral("^Proton (\\d+)\\.(\\d+)"));
            auto m = v.match(n);
            const bool stable = !n.contains(QStringLiteral("Beta"), Qt::CaseInsensitive) && !n.contains(QStringLiteral("Hotfix"), Qt::CaseInsensitive);
            if (m.hasMatch()) return m.captured(1).toDouble() * 100 + m.captured(2).toDouble() + (stable ? 100000 : 0);
            return n.contains(QStringLiteral("Experimental")) ? -1 : -2;
        };
        std::sort(protons.begin(), protons.end(), [&](const Proton &a, const Proton &b) { return rank(a.name) > rank(b.name); });
    }

    /// The Proton to use: the one chosen in Settings, else newest stable.
    QString proton() const {
        const QString chosen = QSettings().value("gmod/proton").toString();
        for (const Proton &p : protons)
            if (p.path == chosen) return p.path;
        return protons.empty() ? QString() : protons.front().path;
    }

    QString addonsDir() const { return gmodDir.isEmpty() ? QString() : gmodDir + QStringLiteral("/garrysmod/addons"); }
};

/// A Linux path as a Windows program running under Proton / Wine sees it
/// (on Windows itself: just the native path).
QString winPath(const QString &p) {
#ifdef _WIN32
    return QDir::toNativeSeparators(QFileInfo(p).absoluteFilePath());
#else
    QString w = QFileInfo(p).absoluteFilePath();
    w.replace(QLatin1Char('/'), QLatin1Char('\\'));
    return QStringLiteral("Z:") + w;
#endif
}

/// Copy a folder's contents into another, replacing files. Returns files copied.
int copyTree(const QString &from, const QString &to, QStringList *errors) {
    int n = 0;
    QDirIterator it(from, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString f = it.next();
        const QString dst = to + QLatin1Char('/') + QDir(from).relativeFilePath(f);
        QDir().mkpath(QFileInfo(dst).absolutePath());
        QFile::remove(dst);
        if (QFile::copy(f, dst)) ++n;
        else if (errors) *errors << QStringLiteral("Couldn't copy %1").arg(QDir(from).relativeFilePath(f));
    }
    return n;
}

/// The export window: what Towns & Cities export wrote, with the problems in plain words.
class CompileWindow : public QDialog {
public:
    std::function<void()> exportReq, openFolderReq;

    explicit CompileWindow(QWidget *parent) : QDialog(parent) {
        setWindowTitle(QStringLiteral("Export to Towns & Cities"));
        auto *v = new QVBoxLayout(this);
        headline = new QLabel;
        headline->setWordWrap(true);
        QFont hf = headline->font();
        hf.setBold(true);
        hf = uiScaled(hf, 1.15);
        headline->setFont(hf);
        v->addWidget(headline);
        summary = new QLabel;
        summary->setWordWrap(true);
        summary->setTextFormat(Qt::RichText);
        summary->setTextInteractionFlags(Qt::TextSelectableByMouse);
        v->addWidget(summary);
        v->addStretch(1);
        auto *row = new QHBoxLayout;
        row->addStretch(1);
        folderBtn = new QPushButton(QStringLiteral("Open Addon Folder"));
        exportBtn = new QPushButton(QStringLiteral("Copy to GMod Addons"));
        exportBtn->setToolTip(QStringLiteral("Copy the project's addon folder to garrysmod/addons, ready to test"));
        auto *close = new QPushButton(QStringLiteral("Close"));
        row->addWidget(folderBtn);
        row->addWidget(exportBtn);
        row->addWidget(close);
        v->addLayout(row);
        QObject::connect(close, &QPushButton::clicked, this, &QDialog::hide);
        QObject::connect(exportBtn, &QPushButton::clicked, this, [this] { if (exportReq) exportReq(); });
        QObject::connect(folderBtn, &QPushButton::clicked, this, [this] { if (openFolderReq) openFolderReq(); });
        resize(720, 300);
    }

    void start(const QString &title) {
        setWindowTitle(QStringLiteral("Export to Towns & Cities — %1").arg(title));
        headline->setText(QStringLiteral("Exporting %1…").arg(title));
        headline->setStyleSheet(QString());
        summary->clear();
        problems.clear();
        exportBtn->setEnabled(false);
    }
    void note(const QString &html) { problems << html; }
    void finish(bool ok, const QString &what) {
        headline->setText(ok ? QStringLiteral("✔ Exported! %1").arg(what) : QStringLiteral("✖ Export failed: %1").arg(what));
        headline->setStyleSheet(ok ? QStringLiteral("color:#5cc46f") : QStringLiteral("color:#ff6b5b"));
        summary->setText(problems.isEmpty() ? QString() : QStringLiteral("<ul style='margin:0'><li>%1</li></ul>").arg(problems.join(QStringLiteral("</li><li>"))));
        exportBtn->setEnabled(ok);
    }

private:
    QLabel *headline, *summary;
    QPushButton *folderBtn, *exportBtn;
    QStringList problems;
};

// ------------------------------------------------------------------ settings dialog

class SettingsDialog : public QDialog {
public:
    SettingsDialog(Prefs &prefs, std::function<void()> onChanged, QWidget *parent)
        : QDialog(parent), p(prefs), original(prefs), changed(std::move(onChanged)) {
        setWindowTitle(QStringLiteral("Configure Bonk!"));
        // tabs, each scrolling on short screens (1366×768); the buttons stay put
        auto *outer = new QVBoxLayout(this);
        tabs = new QTabWidget;
        outer->addWidget(tabs, 1);
        QList<QWidget *> pages;
        auto page = [&](const QString &name) {
            auto *scroll = new QScrollArea;
            scroll->setWidgetResizable(true);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            auto *inner = new QWidget;
            scroll->setWidget(inner);
            tabs->addTab(scroll, name);
            pages << inner;
            auto *l = new QVBoxLayout(inner);
            return l;
        };
        QVBoxLayout *editTab = page(QStringLiteral("Editing"));
        QVBoxLayout *toolsTab = page(QStringLiteral("Tools && Keys"));
        QVBoxLayout *lookTab = page(QStringLiteral("Appearance"));
        QVBoxLayout *gmodTab = page(QStringLiteral("Garry's Mod"));
        QVBoxLayout *advTab = page(QStringLiteral("Advanced"));

        // Simple / Advanced
        auto *modeBox = new QGroupBox(QStringLiteral("Mode"));
        auto *mf = new QVBoxLayout(modeBox);
        advanced = new QCheckBox(QStringLiteral("Advanced mode: show every feature"));
        auto *modeNote = new QLabel(QStringLiteral("Simple keeps Bonk easy: it hides Vertex select, Axis Lock, the selection box options "
                                                   "(the box takes what it touches), Prefabs and Variants, Import VMF, the Visual ghost and Collision look "
                                                   "(collision shows solid), Simplified collision and addon models in the Spawnlist Editor."));
        modeNote->setWordWrap(true);
        modeNote->setEnabled(false);
        mf->addWidget(advanced);
        mf->addWidget(modeNote);
        editTab->addWidget(modeBox);
        QObject::connect(advanced, &QCheckBox::toggled, this, [this](bool v) {
            if (syncing) return;
            p.advanced = v;
            for (QWidget *w : {static_cast<QWidget *>(selTouch), static_cast<QWidget *>(axisLock)}) w->setVisible(v);
            changed();
        });

        // Editing
        auto *editing = new QGroupBox(QStringLiteral("Editing"));
        auto *ef = new QFormLayout(editing);
        nudge = new QCheckBox(QStringLiteral("Arrow keys nudge the selection (any view, unless flying)"));
        swapAlt = new QCheckBox(QStringLiteral("Swap Alt-drag behavior"));
        swapAlt->setToolTip(QStringLiteral("Off: Alt+drag moves freely, Alt+Shift+drag stays on the grid.\n"
                                           "On: Alt+drag stays on the grid, Alt+Shift+drag moves freely."));
        rotSnap = new QComboBox;
        for (int deg : {5, 15, 45, 90}) rotSnap->addItem(QStringLiteral("%1°").arg(deg), deg);
        shiftClone = new QCheckBox(QStringLiteral("Hold Shift and move to clone the selection (2D views)"));
        shiftClone->setToolTip(QStringLiteral("With brushes selected, hold Shift on its own and move the mouse: a copy follows it.\n"
                                              "Release Shift to place it, Esc cancels."));
        ef->addRow(nudge);
        ef->addRow(shiftClone);
        pinCursor = new QCheckBox(QStringLiteral("Pin the cursor while holding G / S / Shift / R or panning"));
        pinCursor->setToolTip(QStringLiteral("The cursor stays put while you size, clone or rotate with a held key,\n"
                                             "so you never run out of room at the window edge. Turn off if cursor warping misbehaves."));
        ef->addRow(pinCursor);
        selTouch = new QCheckBox(QStringLiteral("Selection box only takes brushes fully inside it"));
        selTouch->setToolTip(QStringLiteral("Off (default): the box takes every brush it touches.\nOn: only brushes entirely inside the box."));
        ef->addRow(selTouch);
        selWait = new QCheckBox(QStringLiteral("Box select waits for Enter (select + Enter mode)"));
        selWait->setToolTip(QStringLiteral("The Select button's box half. Off (default): instant, what the box touches is selected as you drag.\n"
                                           "On: the box stays up to be adjusted; Enter selects (Ctrl+Enter adds).\n"
                                           "Clicking the box half while it's on switches between the two."));
        ef->addRow(selWait);
        axisLock = new QCheckBox(QStringLiteral("Lock G / Shift moves to one axis"));
        axisLock->setToolTip(QStringLiteral("The move stays on the axis you move along most. Alt while holding flips it for that move.\n"
                                            "Same as the Axis Lock button under Selection Options."));
        ef->addRow(axisLock);
        joinExact = new QCheckBox(QStringLiteral("J (Join Brushes) only joins when the shape stays exactly the same"));
        joinExact->setToolTip(QStringLiteral("Off (default): brushes that don't make one convex shape are wrapped in a hull.\n"
                                             "On: J refuses those; Edit → Join Brushes (Hull) still wraps them."));
        ef->addRow(joinExact);
        QObject::connect(joinExact, &QCheckBox::toggled, this, [this](bool v) { if (!syncing) { p.joinExactOnly = v; changed(); } });
        ef->addRow(swapAlt);
        ef->addRow(QStringLiteral("Rotation snaps in steps of"), rotSnap);
        editTab->addWidget(editing);
        editTab->addStretch(1);

        // Tools & keys
        auto *toolsBox = new QGroupBox(QStringLiteral("Tools && keys"));
        auto *tf = new QFormLayout(toolsBox);
        toolColor = new QComboBox;
        toolColor->addItem(QStringLiteral("System accent color"));
        toolColor->addItem(QStringLiteral("Plain gray"));
        rememberBisect = new QCheckBox(QStringLiteral("Remember the Bisect mode between sessions"));
        tf->addRow(QStringLiteral("Tool buttons use"), toolColor);
        toolLayout = new QComboBox;
        toolLayout->addItems({QStringLiteral("Icons"), QStringLiteral("List"), QStringLiteral("Compact list")});
        tf->addRow(QStringLiteral("Tool panel layout"), toolLayout);
        tf->addRow(rememberBisect);
        applyOnClick = new QCheckBox(QStringLiteral("Texture Picker: clicking a swatch applies it right away"));
        applyOnClick->setToolTip(QStringLiteral("Off: a click selects the material; Apply or double-click applies it.\n"
                                                "On: a single click applies it."));
        startScreen = new QCheckBox(QStringLiteral("Show the start screen when Bonk opens"));
        tf->addRow(applyOnClick);
        tf->addRow(startScreen);
        askResize = new QCheckBox(QStringLiteral("Offer to resize images that aren't Source-sized when they're added"));
        askResize->setToolTip(QStringLiteral("Textures imported from a Source game or addon are never asked about.\n"
                                             "Compiling converts whatever it needs without asking either way."));
        tf->addRow(askResize);
        toolsTab->addWidget(toolsBox);

        // Flying in the 3D view
        auto *flyBox = new QGroupBox(QStringLiteral("Flying (3D view)"));
        auto *ff = new QFormLayout(flyBox);
        flyMin = new QSpinBox;
        flyMax = new QSpinBox;
        for (QSpinBox *b : {flyMin, flyMax}) {
            b->setRange(10, 20000);
            b->setSingleStep(50);
            b->setSuffix(QStringLiteral(" units/s"));
        }
        flyLerp = new QDoubleSpinBox;
        flyLerp->setRange(0.0, 50.0);
        flyLerp->setSingleStep(0.5);
        flyLerp->setDecimals(1);
        flyMin->setToolTip(QStringLiteral("The speed a move starts at"));
        flyMax->setToolTip(QStringLiteral("The speed it eases up to while you keep moving"));
        flyLerp->setToolTip(QStringLiteral("How quickly it gets there: 0 stays at the minimum, 3 is about a second, 20+ is almost instant"));
        ff->addRow(QStringLiteral("Minimum speed"), flyMin);
        ff->addRow(QStringLiteral("Maximum speed"), flyMax);
        ff->addRow(QStringLiteral("Speed-up (lerp)"), flyLerp);
        auto *flyNote = new QLabel(QStringLiteral("Hold Alt to fly at half speed, Shift for three times."));
        flyNote->setEnabled(false);
        ff->addRow(flyNote);
        toolsTab->addWidget(flyBox);
        QObject::connect(flyMin, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.flyMin = v; changed(); } });
        QObject::connect(flyMax, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.flyMax = v; changed(); } });
        QObject::connect(flyLerp, &QDoubleSpinBox::valueChanged, this, [this](double v) { if (!syncing) { p.flyLerp = v; changed(); } });
        toolsTab->addStretch(1);

        // Interface size (Appearance)
        auto *uiBox = new QGroupBox(QStringLiteral("Interface size (after restart)"));
        auto *uf = new QFormLayout(uiBox);
        density = new QComboBox;
        density->addItems({QStringLiteral("Auto (compact under 1440p)"), QStringLiteral("Compact (Low Resolution)"), QStringLiteral("Regular")});
        density->setToolTip(QStringLiteral("Takes effect the next time Bonk starts.\n"
                                           "Compact (Low Resolution): small, unsmoothed text and tighter panels, for small screens."));
        uf->addRow(QStringLiteral("Size"), density);
        lowPx = new QComboBox;
        lowPx->setToolTip(QStringLiteral("Low Resolution uses Bonk Pixel, Bonk's own pixel font: crisp at 6, 12 and 18 px."));
        uf->addRow(QStringLiteral("Text size"), lowPx);
        lowPreview = new QLabel;
        lowPreview->setToolTip(QStringLiteral("Actual size, then magnified ×2"));
        uf->addRow(lowPreview);
        lookTab->addWidget(uiBox);

        // Nodraw look
        auto *ndBox = new QGroupBox(QStringLiteral("Nodraw look"));
        auto *nf = new QFormLayout(ndBox);
        ndStyle = new QComboBox;
        ndStyle->addItems({QStringLiteral("Solid color"), QStringLiteral("RGB cycle"), QStringLiteral("Rainbow flow")});
        ndColor = new QPushButton;
        ndColor->setToolTip(QStringLiteral("Stripe color (Solid color style)"));
        ndIntensity = new QSlider(Qt::Horizontal);
        ndIntensity->setRange(0, 100);
        ndWidth = new QSlider(Qt::Horizontal);
        ndWidth->setRange(2, 48);
        ndWidth->setToolTip(QStringLiteral("How long each stripe is, and the gap after it: longer bars, longer gaps"));
        ndWidthLabel = new QLabel;
        ndWidthLabel->setMinimumWidth(44);
        ndFlow = new QSlider(Qt::Horizontal);
        ndFlow->setRange(12, 600);
        ndFlow->setToolTip(QStringLiteral("Rainbow flow: how far one whole rainbow stretches across the stripes"));
        ndFlowLabel = new QLabel;
        ndFlowLabel->setMinimumWidth(44);
        ndSpeed = new QSlider(Qt::Horizontal);
        ndSpeed->setRange(0, 200);
        ndSpeed->setToolTip(QStringLiteral("RGB cycle / Rainbow flow speed: slow drift to party mode"));
        nd2d = new QCheckBox(QStringLiteral("Show nodraw in the 2D views too"));
        auto *ndReset = new QPushButton(QStringLiteral("Classic yellow"));
        auto *colRow = new QHBoxLayout;
        colRow->addWidget(ndColor, 1);
        colRow->addWidget(ndReset);
        nf->addRow(QStringLiteral("Style"), ndStyle);
        nf->addRow(QStringLiteral("Color"), colRow);
        nf->addRow(QStringLiteral("Intensity"), ndIntensity);
        auto *wRow = new QHBoxLayout;
        wRow->addWidget(ndWidth, 1);
        wRow->addWidget(ndWidthLabel);
        nf->addRow(QStringLiteral("Stripe length"), wRow);
        auto *fRow = new QHBoxLayout;
        fRow->addWidget(ndFlow, 1);
        fRow->addWidget(ndFlowLabel);
        nf->addRow(QStringLiteral("Rainbow flow length"), fRow);
        nf->addRow(QStringLiteral("Speed"), ndSpeed);
        nf->addRow(nd2d);
        lookTab->addWidget(ndBox);

        // Budget
        auto *budBox = new QGroupBox(QStringLiteral("Budget limits (Towns & Cities pieces)"));
        auto *bf = new QFormLayout(budBox);
        auto bspin = [](int lo, int hi) { auto *b = new QSpinBox; b->setRange(lo, hi); b->setGroupSeparatorShown(true); return b; };
        budTris = bspin(100, 21845);
        budVerts = bspin(100, 1000000);
        budMats = bspin(1, 256);
        budPieces = bspin(1, 10000);
        budTris->setToolTip(QStringLiteral("Triangles of one material: STHC builds one Lua mesh per material,\n"
                                           "and a mesh holds 32,768 corners = 10,922 triangles"));
        budVerts->setToolTip(QStringLiteral("Not a hard limit: past this, the Triangles meter turns yellow.\n"
                                            "A lot can hold dozens of pieces, and every one is drawn."));
        budMats->setToolTip(QStringLiteral("Not a hard limit: each material is one more draw of the piece."));
        budPieces->setToolTip(QStringLiteral("Not a hard limit: each collision piece is one more convex hull for the physics."));
        bf->addRow(QStringLiteral("Triangles per material"), budTris);
        bf->addRow(QStringLiteral("Triangles: yellow above"), budVerts);
        bf->addRow(QStringLiteral("Materials: yellow above"), budMats);
        bf->addRow(QStringLiteral("Collision pieces: yellow above"), budPieces);
        advTab->addWidget(budBox);
        advTab->addStretch(1);

        // Garry's Mod
        auto *gmBox = new QGroupBox(QStringLiteral("Garry's Mod"));
        auto *gf = new QFormLayout(gmBox);
        SteamFind sf;
        sf.detect();
        gmodPath = new QLineEdit;
        gmodPath->setPlaceholderText(sf.gmodDir.isEmpty() ? QStringLiteral("Not found: choose the GarrysMod folder") : QStringLiteral("Found: ") + tildePath(sf.gmodDir));
        gmodPath->setToolTip(QStringLiteral("Bonk only uses this folder for two things:\n"
                                            "File → Copy to GMod Addons Folder (garrysmod/addons/<project>),\n"
                                            "and gmad / gmpublish when you publish from File → Manage Workshop."));
        auto *browse = new QPushButton(QStringLiteral("Browse…"));
        auto *gRow = new QHBoxLayout;
        gRow->addWidget(gmodPath, 1);
        gRow->addWidget(browse);
        gf->addRow(QStringLiteral("Garry's Mod folder"), gRow);
        proton = new QComboBox;
        proton->addItem(sf.protons.empty() ? QStringLiteral("Automatic (no Proton found)")
                                           : QStringLiteral("Automatic: %1").arg(sf.protons.front().name), QString());
        for (const auto &pr : sf.protons) proton->addItem(pr.name, pr.path);
        proton->setToolTip(QStringLiteral("Only for publishing: when Garry's Mod has no Linux gmad / gmpublish, Bonk runs\n"
                                          "the Windows ones through Proton. Automatic picks the newest stable Proton."));
        gf->addRow(QStringLiteral("Proton"), proton);
        exportAfter = new QCheckBox(QStringLiteral("Copy to the GMod addons folder after every Towns && Cities export"));
        gf->addRow(exportAfter);
        launchGmod = new QCheckBox(QStringLiteral("Start Garry's Mod after exporting, to test it right away"));
        launchGmod->setToolTip(QStringLiteral("Through Steam (steam://rungameid/4000). If it's already running, change map to load new models."));
        gf->addRow(launchGmod);
        openAfterPublish = new QCheckBox(QStringLiteral("Open the addon's Workshop page after publishing"));
        openAfterPublish->setToolTip(QStringLiteral("In Steam when it's running, otherwise in your browser."));
        gf->addRow(openAfterPublish);
        QObject::connect(launchGmod, &QCheckBox::toggled, this, [this](bool v) { if (!syncing) { p.launchGmod = v; changed(); } });
        QObject::connect(openAfterPublish, &QCheckBox::toggled, this, [this](bool v) { if (!syncing) { p.openAfterPublish = v; changed(); } });
        gmodTab->addWidget(gmBox);
        gmodTab->addStretch(1);
        QObject::connect(browse, &QPushButton::clicked, this, [this] {
            QString d = QFileDialog::getExistingDirectory(this, QStringLiteral("Garry's Mod folder (…/steamapps/common/GarrysMod)"),
                                                          gmodPath->text().isEmpty() ? QDir::homePath() : gmodPath->text());
            if (!d.isEmpty()) {
                gmodPath->setText(d);
                p.gmodPath = d;
                changed();
            }
        });
        QObject::connect(gmodPath, &QLineEdit::editingFinished, this, [this] { p.gmodPath = gmodPath->text().trimmed(); changed(); });
        QObject::connect(proton, &QComboBox::currentIndexChanged, this, [this] { if (!syncing) { p.protonPath = proton->currentData().toString(); changed(); } });
        QObject::connect(exportAfter, &QCheckBox::toggled, this, [this](bool v) { if (!syncing) { p.exportAfterCompile = v; changed(); } });

        // Grid
        if (!SteamFind::needsProton) gf->setRowVisible(proton, false); // Windows runs studiomdl directly
        auto *gridBox = new QGroupBox(QStringLiteral("Grid"));
        auto *gl = new QHBoxLayout(gridBox);
        grid = new QSlider(Qt::Horizontal);
        grid->setRange(0, 200);
        gridLabel = new QLabel;
        gridLabel->setMinimumWidth(48);
        gl->addWidget(new QLabel(QStringLiteral("Intensity")));
        gl->addWidget(grid, 1);
        gl->addWidget(gridLabel);
        lookTab->addWidget(gridBox);

        // Background
        auto *bgBox = new QGroupBox(QStringLiteral("Background color"));
        auto *bl = new QVBoxLayout(bgBox);
        auto *presetRow = new QHBoxLayout;
        for (const Preset &pr : kPresets) {
            auto *b = new QPushButton(QString::fromUtf8(pr.name));
            QColor c(pr.color);
            b->setIcon(swatch(c));
            QObject::connect(b, &QPushButton::clicked, this, [this, c] { setBg(c); });
            presetRow->addWidget(b);
        }
        bl->addLayout(presetRow);
        auto *customRow = new QHBoxLayout;
        wheel = new ColorWheel;
        brightness = new QSlider(Qt::Vertical);
        brightness->setRange(0, 1000);
        brightness->setToolTip(QStringLiteral("Brightness"));
        auto *side = new QVBoxLayout;
        preview = new QLabel;
        preview->setFixedSize(64, 40);
        hex = new QLineEdit;
        hex->setMaximumWidth(90);
        hex->setPlaceholderText(QStringLiteral("#rrggbb"));
        side->addWidget(new QLabel(QStringLiteral("Custom")));
        side->addWidget(preview);
        side->addWidget(hex);
        side->addStretch(1);
        customRow->addWidget(wheel, 1);
        customRow->addWidget(brightness);
        customRow->addLayout(side);
        bl->addLayout(customRow);
        lookTab->addWidget(bgBox);
        lookTab->addStretch(1);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults);
        outer->addWidget(buttons);
        {
            QSize want(0, 0);
            for (QWidget *w : pages) want = want.expandedTo(w->sizeHint());
            tabs->setMinimumWidth(want.width() + 30);
            want += QSize(60, 110);
            const QRect avail = QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->availableGeometry() : QRect(0, 0, 1366, 768);
            resize(std::min(want.width(), avail.width() - 40), std::min(want.height(), avail.height() - 60));
        }

        load(p);

        QObject::connect(nudge, &QCheckBox::toggled, this, [this](bool v) { p.nudge = v; changed(); });
        QObject::connect(swapAlt, &QCheckBox::toggled, this, [this](bool v) { p.swapAlt = v; changed(); });
        QObject::connect(shiftClone, &QCheckBox::toggled, this, [this](bool v) { p.shiftClone = v; changed(); });
        QObject::connect(pinCursor, &QCheckBox::toggled, this, [this](bool v) { p.pinCursor = v; changed(); });
        QObject::connect(selTouch, &QCheckBox::toggled, this, [this](bool v) { p.selInsideOnly = v; changed(); });
        QObject::connect(selWait, &QCheckBox::toggled, this, [this](bool v) { p.selBoxWait = v; changed(); });
        QObject::connect(axisLock, &QCheckBox::toggled, this, [this](bool v) { p.axisLock = v; changed(); });
        QObject::connect(askResize, &QCheckBox::toggled, this, [this](bool v) { p.askResize = v; changed(); });
        QObject::connect(budTris, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.budTris = v; changed(); } });
        QObject::connect(budVerts, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.budVerts = v; changed(); } });
        QObject::connect(budMats, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.budMats = v; changed(); } });
        QObject::connect(budPieces, &QSpinBox::valueChanged, this, [this](int v) { if (!syncing) { p.budPieces = v; changed(); } });
        QObject::connect(toolLayout, &QComboBox::currentIndexChanged, this, [this](int i) { if (!syncing) { p.toolLayout = i; changed(); } });
        QObject::connect(density, &QComboBox::currentIndexChanged, this, [this](int i) {
            if (syncing) return;
            p.density = i;
            showLow();
            changed();
        });
        QObject::connect(ndStyle, &QComboBox::currentIndexChanged, this, [this](int i) { if (!syncing) { p.ndStyle = i; showNd(); changed(); } });
        QObject::connect(ndIntensity, &QSlider::valueChanged, this, [this](int v) { if (!syncing) { p.ndIntensity = v; changed(); } });
        QObject::connect(ndWidth, &QSlider::valueChanged, this, [this](int v) {
            ndWidthLabel->setText(QStringLiteral("%1 px").arg(v));
            if (!syncing) { p.ndWidth = v; changed(); }
        });
        QObject::connect(ndFlow, &QSlider::valueChanged, this, [this](int v) {
            ndFlowLabel->setText(QStringLiteral("%1 px").arg(v));
            if (!syncing) { p.ndFlow = v; changed(); }
        });
        QObject::connect(lowPx, &QComboBox::currentIndexChanged, this, [this] {
            if (syncing) return;
            p.lowPx = lowPx->currentData().toInt();
            showLow();
            changed();
        });
        QObject::connect(tabs, &QTabWidget::currentChanged, this, [this](int i) { p.settingsTab = i; });
        QObject::connect(ndSpeed, &QSlider::valueChanged, this, [this](int v) { if (!syncing) { p.ndSpeed = v; changed(); } });
        QObject::connect(nd2d, &QCheckBox::toggled, this, [this](bool v) { if (!syncing) { p.nd2d = v; changed(); } });
        QObject::connect(ndColor, &QPushButton::clicked, this, [this] {
            QColor c = QColorDialog::getColor(p.ndColor, this, QStringLiteral("Nodraw color"));
            if (c.isValid()) {
                p.ndColor = c;
                showNd();
                changed();
            }
        });
        QObject::connect(ndReset, &QPushButton::clicked, this, [this] {
            Prefs d;
            p.ndStyle = d.ndStyle;
            p.ndColor = d.ndColor;
            p.ndIntensity = d.ndIntensity;
            p.ndWidth = d.ndWidth;
            p.ndFlow = d.ndFlow;
            p.ndSpeed = d.ndSpeed;
            load(p);
            changed();
        });
        QObject::connect(rotSnap, &QComboBox::currentIndexChanged, this, [this] { p.rotSnap = rotSnap->currentData().toInt(); changed(); });
        QObject::connect(toolColor, &QComboBox::currentIndexChanged, this, [this](int i) { p.greyTools = i == 1; changed(); });
        QObject::connect(rememberBisect, &QCheckBox::toggled, this, [this](bool v) { p.rememberBisect = v; changed(); });
        QObject::connect(applyOnClick, &QCheckBox::toggled, this, [this](bool v) { p.applyOnClick = v; changed(); });
        QObject::connect(startScreen, &QCheckBox::toggled, this, [this](bool v) { p.startScreen = v; changed(); });
        QObject::connect(grid, &QSlider::valueChanged, this, [this](int v) {
            p.gridIntensity = v;
            gridLabel->setText(QStringLiteral("%1%").arg(v));
            changed();
        });
        wheel->onChange = [this](QColor c) { setBg(c, false); };
        QObject::connect(brightness, &QSlider::valueChanged, this, [this](int v) {
            if (!syncing) wheel->setValue(v / 1000.0f);
        });
        QObject::connect(hex, &QLineEdit::editingFinished, this, [this] {
            QColor c(hex->text().trimmed());
            if (c.isValid()) setBg(c);
        });
        QObject::connect(buttons, &QDialogButtonBox::accepted, this, [this] { p.save(); accept(); });
        QObject::connect(buttons, &QDialogButtonBox::rejected, this, [this] { reject(); });
        QObject::connect(buttons->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this, [this] {
            Prefs d;
            d.bisectMode = p.bisectMode; // mode state, not a preference
            load(d);
            p = d;
            changed();
        });
    }

protected:
    void done(int r) override {
        if (r == QDialog::Rejected) { // Cancel / Esc / close: undo the live preview
            p = original;
            changed();
        }
        QDialog::done(r);
    }

private:
    Prefs &p;
    Prefs original;
    std::function<void()> changed;
    QTabWidget *tabs;
    QComboBox *toolLayout, *density, *ndStyle, *lowPx;
    QLabel *lowPreview, *ndWidthLabel, *ndFlowLabel;
    QPushButton *ndColor;
    QSlider *ndIntensity, *ndSpeed, *ndWidth, *ndFlow;
    QCheckBox *nd2d, *selTouch, *exportAfter, *selWait, *axisLock, *askResize, *launchGmod, *joinExact, *openAfterPublish, *advanced;
    QLineEdit *gmodPath;
    QComboBox *proton;
    QSpinBox *budTris, *budVerts, *budMats, *budPieces, *flyMin, *flyMax;
    QDoubleSpinBox *flyLerp;
    QCheckBox *nudge, *shiftClone, *pinCursor, *swapAlt, *rememberBisect, *applyOnClick, *startScreen;
    QComboBox *rotSnap, *toolColor;
    QSlider *grid, *brightness;
    QLabel *gridLabel, *preview;
    QLineEdit *hex;
    ColorWheel *wheel;
    bool syncing = false;

    static QIcon swatch(const QColor &c) {
        QPixmap px(16, 16);
        px.fill(c);
        QPainter q(&px);
        q.setPen(QColor(128, 128, 128));
        q.drawRect(0, 0, 15, 15);
        return QIcon(px);
    }

    /// The low-resolution choices: sizes that suit the font, and a preview of it.
    void showLow(int px = -1) {
        if (px < 0) px = p.lowPx;
        const bool low = density->currentIndex() == 1, pixel = !gPixelFamily.isEmpty();
        lowPx->setEnabled(low);
        const bool was = syncing;
        syncing = true;
        lowPx->clear();
        if (pixel) for (int px : {6, 12, 18}) lowPx->addItem(QStringLiteral("%1 px (×%2)").arg(px).arg(px / 6), px);
        else for (int px = 6; px <= 11; ++px) lowPx->addItem(QStringLiteral("%1 px").arg(px), px);
        int want = pixel ? std::clamp((px + 3) / 6 * 6, 6, 18) : std::clamp(px, 6, 11);
        lowPx->setCurrentIndex(std::max(0, lowPx->findData(want)));
        syncing = was;
        // the preview: actual size, then ×2
        QFont f = pixel && !gPixelFamily.isEmpty() ? QFont(gPixelFamily) : QFontDatabase::systemFont(QFontDatabase::GeneralFont);
        f.setPixelSize(lowPx->currentData().toInt());
        f.setStyleStrategy(QFont::StyleStrategy(QFont::NoAntialias | QFont::PreferMatch));
        f.setHintingPreference(pixel ? QFont::PreferNoHinting : QFont::PreferDefaultHinting);
        const QStringList lines = {QStringLiteral("File  Edit  View  Tools — Compile Model…"), QStringLiteral("Grid 16 · 1,503 brushes · Layers × Budget")};
        const QFontMetrics fm(f);
        int w = 0;
        for (const QString &l : lines) w = std::max(w, fm.horizontalAdvance(l));
        QImage one(w + 8, fm.height() * lines.size() + 6, QImage::Format_RGB32);
        one.fill(palette().color(QPalette::Base));
        {
            QPainter q(&one);
            q.setFont(f);
            q.setPen(palette().color(QPalette::Text));
            for (int i = 0; i < lines.size(); ++i) q.drawText(4, 3 + fm.ascent() + i * fm.height(), lines[i]);
        }
        const QImage two = one.scaled(one.size() * 2, Qt::IgnoreAspectRatio, Qt::FastTransformation);
        QImage both(two.width(), one.height() + two.height() + 6, QImage::Format_RGB32);
        both.fill(palette().color(QPalette::Window));
        {
            QPainter q(&both);
            q.drawImage(0, 0, one);
            q.drawImage(0, one.height() + 6, two);
        }
        lowPreview->setPixmap(QPixmap::fromImage(both));
        lowPreview->setEnabled(low);
        lowPreview->setVisible(low);
    }

    void load(const Prefs &v) {
        syncing = true;
        nudge->setChecked(v.nudge);
        swapAlt->setChecked(v.swapAlt);
        shiftClone->setChecked(v.shiftClone);
        pinCursor->setChecked(v.pinCursor);
        selTouch->setChecked(v.selInsideOnly);
        selWait->setChecked(v.selBoxWait);
        axisLock->setChecked(v.axisLock);
        askResize->setChecked(v.askResize);
        budTris->setValue(v.budTris);
        budVerts->setValue(v.budVerts);
        budMats->setValue(v.budMats);
        budPieces->setValue(v.budPieces);
        toolLayout->setCurrentIndex(std::clamp(v.toolLayout, 0, 2));
        density->setCurrentIndex(std::clamp(v.density, 0, 2));
        tabs->setCurrentIndex(std::clamp(v.settingsTab, 0, tabs->count() - 1));
        ndStyle->setCurrentIndex(std::clamp(v.ndStyle, 0, 2));
        ndIntensity->setValue(v.ndIntensity);
        ndWidth->setValue(std::clamp(v.ndWidth, 2, 48));
        ndWidthLabel->setText(QStringLiteral("%1 px").arg(ndWidth->value()));
        ndFlow->setValue(std::clamp(v.ndFlow, 12, 600));
        ndFlowLabel->setText(QStringLiteral("%1 px").arg(ndFlow->value()));

        ndSpeed->setValue(v.ndSpeed);
        nd2d->setChecked(v.nd2d);
        showNd();
        showLow(v.lowPx);
        int i = rotSnap->findData(v.rotSnap);
        rotSnap->setCurrentIndex(i < 0 ? 1 : i);
        toolColor->setCurrentIndex(v.greyTools ? 1 : 0);
        rememberBisect->setChecked(v.rememberBisect);
        applyOnClick->setChecked(v.applyOnClick);
        startScreen->setChecked(v.startScreen);
        gmodPath->setText(v.gmodPath);
        proton->setCurrentIndex(std::max(0, proton->findData(v.protonPath)));
        exportAfter->setChecked(v.exportAfterCompile);
        launchGmod->setChecked(v.launchGmod);
        openAfterPublish->setChecked(v.openAfterPublish);
        advanced->setChecked(v.advanced);
        flyMin->setValue(v.flyMin);
        flyMax->setValue(v.flyMax);
        flyLerp->setValue(v.flyLerp);
        selTouch->setVisible(v.advanced);
        axisLock->setVisible(v.advanced);
        joinExact->setChecked(v.joinExactOnly);
        grid->setValue(v.gridIntensity);
        gridLabel->setText(QStringLiteral("%1%").arg(v.gridIntensity));
        showBg(v.bg, true);
        syncing = false;
    }

    void showNd() {
        ndColor->setText(p.ndColor.name());
        ndColor->setIcon(swatch(p.ndColor));
        ndColor->setEnabled(p.ndStyle == 0);
        ndSpeed->setEnabled(p.ndStyle != 0);
    }

    void showBg(const QColor &c, bool moveWheel) {
        syncing = true;
        if (moveWheel) wheel->setColor(c);
        brightness->setValue(int(c.valueF() * 1000));
        preview->setStyleSheet(QStringLiteral("background:%1; border:1px solid palette(mid);").arg(c.name()));
        hex->setText(c.name());
        syncing = false;
    }

    void setBg(const QColor &c, bool moveWheel = true) {
        p.bg = c;
        showBg(c, moveWheel);
        changed();
    }
};

// ------------------------------------------------------------------ viewports

class MainWindow;

class Viewport : public QOpenGLWidget {
public:
    Viewport(int id, MainWindow *mw);

    int id;
    MainWindow *mw;
    QPoint center; // capture center (3D view only)
    /// Relative mouse motion while the cursor is held in place (mouselook,
    /// hold keys). Each move counts from the previous event, not from where
    /// the cursor should be: warping back is late on X11 and ignored on
    /// Wayland, and measuring from the home point then counted the same
    /// motion again and again (brushes flying off, rotations spinning).
    struct RelMouse {
        QPointF last;    // the previous event's position
        QPointF before;  // while a warp is on its way: where the cursor was
        bool valid = false, warpPending = false;
        int stale = 0;   // events since the warp that still came from before it
        void start(QPointF at) { last = at; valid = true; warpPending = false; stale = 0; }
        void reset() { valid = false; warpPending = false; stale = 0; }
    };
    RelMouse rel;
    /// The movement since the last event; puts the cursor back home when it
    /// strays (where the system allows it). After a warp, events can still
    /// arrive from before it landed: each is measured from whichever point it
    /// is nearer, the old position or home, so the warp itself is never
    /// counted as a movement (that read as the view snapping back).
    QPointF relDelta(QPointF pos, QPoint home) {
        if (!rel.valid) {
            rel.start(pos);
            return {};
        }
        QPointF d;
        if (rel.warpPending) {
            const QPointF fromOld = pos - rel.before, fromHome = pos - QPointF(home);
            if (QLineF({}, fromOld).length() < QLineF({}, fromHome).length() && rel.stale < 8) {
                d = fromOld; // still from before the warp
                rel.before = pos;
                ++rel.stale;
                rel.last = pos;
                if (strayed(pos, home)) QCursor::setPos(mapToGlobal(home)); // moving faster than the warp: pull it back now
                return d;
            }
            // the warp landed (or the system ignores warps: carry on from here)
            d = rel.stale < 8 ? fromHome : fromOld;
            rel.warpPending = false;
            rel.stale = 0;
        } else {
            d = pos - rel.last;
        }
        rel.last = pos;
        if (QLineF(pos, QPointF(home)).length() > 32.0) {
            QCursor::setPos(mapToGlobal(home));
            rel.warpPending = true;
            rel.before = pos;
            rel.stale = 0;
        }
        return d;
    }
    /// A fast move can outrun a warp that's still on its way: the cursor keeps
    /// going and leaves the view (and, on XWayland, a cursor outside the window
    /// can't be warped back at all). Past the leash, or anywhere near the
    /// view's edge, send it home again without waiting for the first warp.
    bool strayed(QPointF pos, QPoint home) const {
        const double leash = std::clamp(std::min(width(), height()) / 5.0, 48.0, 120.0);
        const QRectF inner = QRectF(rect()).adjusted(12, 12, -12, -12);
        return QLineF(pos, QPointF(home)).length() > leash || (inner.contains(QPointF(home)) && !inner.contains(pos));
    }

    struct Label { float x, y; int align; QString s; QColor c; };
    std::vector<Label> labels;
    QElapsedTimer gridFlash; // Alt+wheel: show the new grid size for a moment
    QElapsedTimer toolFlash; // mouse 4 / 5: the new tool's icon by the cursor
    QString toolFlashIcon;
    QPointF toolFlashAt;
    int wheelAcc = 0;
    int cursorKind = -1; // the decorated cursor in use (see MainWindow::decorateCursor)

    static void textCb(void *ctx, float x, float y, int align, const char *s, unsigned rgba) {
        auto *v = static_cast<Viewport *>(ctx);
        QColor c((rgba >> 24) & 0xff, (rgba >> 16) & 0xff, (rgba >> 8) & 0xff, rgba & 0xff);
        v->labels.push_back({x, y, align, QString::fromUtf8(s), c});
    }

protected:
    bool event(QEvent *e) override {
        // In the camera view, fly keys win over menu shortcuts (so Shift+S
        // flies backwards fast instead of switching to the selection tool).
        if (id == 0 && e->type() == QEvent::ShortcutOverride) {
            auto *k = static_cast<QKeyEvent *>(e);
            switch (k->key()) {
            case Qt::Key_W: case Qt::Key_A: case Qt::Key_S: case Qt::Key_D:
            case Qt::Key_Q: case Qt::Key_E: case Qt::Key_Z:
                // (Alt too: Alt+W flies at half speed instead of opening the Window menu)
                if (!(k->modifiers() & Qt::ControlModifier) && (k->key() != Qt::Key_Z || !(k->modifiers() & Qt::AltModifier))) {
                    e->accept();
                    return true;
                }
                break;
            default: break;
            }
        }
        return QOpenGLWidget::event(e);
    }
    void initializeGL() override { bonk_view_init(id, getProc); }
    void resizeGL(int w, int h) override { bonk_view_resize(id, float(w), float(h)); }
    void paintGL() override;
public:
    void paintOverlay(QPainter &p);
protected:
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void focusOutEvent(QFocusEvent *e) override;
    void enterEvent(QEnterEvent *e) override;
    void dragEnterEvent(QDragEnterEvent *e) override;
    void dragMoveEvent(QDragMoveEvent *e) override;
    void dropEvent(QDropEvent *e) override;
};

// ------------------------------------------------------------------ tool panel

/// Find a bundled asset: the icons/ folder next to the binary (installed
/// builds), else the source tree (cargo run).
QString toolIconPath(const QString &name) {
    QString installed = QCoreApplication::applicationDirPath() + QStringLiteral("/icons/tc/") + name + QStringLiteral(".svg");
    if (QFileInfo::exists(installed)) return installed;
#ifdef BONK_ASSET_DIR
    QString dev = QStringLiteral(BONK_ASSET_DIR) + QStringLiteral("/tools/tc/") + name + QStringLiteral(".svg");
    if (QFileInfo::exists(dev)) return dev;
#endif
    return QString();
}

/// Tool button: rounded fill in the accent color (or gray), a line-art icon,
/// and the key that selects it in the bottom-right corner. Wide buttons show
/// their name next to the icon when it fits. Everything scales with the size.
class ToolButton : public QAbstractButton {
public:
    QString iconName, badge, label;
    bool active = false;
    bool grey = false;
    bool small = false;           // a companion segment (no badge, icon only)
    ToolButton *corner = nullptr; // a segment inside this button (the Vertex tool's ↖)

    explicit ToolButton(QWidget *parent = nullptr) : QAbstractButton(parent) {
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::NoFocus);
    }

    /// Where the corner segment sits: the right end in a wide button, the top-right corner in a square one.
    void placeCorner() {
        if (!corner) return;
        const bool wide = width() > height() * 1.6;
        const int s = wide ? height() - 6 : std::max(14, height() * 2 / 5);
        corner->setGeometry(width() - s - 3, 3, s, s);
        corner->raise();
    }

protected:
    void resizeEvent(QResizeEvent *e) override { QAbstractButton::resizeEvent(e); placeCorner(); }
    void enterEvent(QEnterEvent *e) override { hovered = true; update(); QAbstractButton::enterEvent(e); }
    void leaveEvent(QEvent *e) override { hovered = false; update(); QAbstractButton::leaveEvent(e); }
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QRectF r = QRectF(rect()).adjusted(1, 1, -1, -1);
        // Towns & Cities' buttons: slate, a lighter slate under the mouse, amber when on
        const QColor fill = grey ? (active ? tc::Edge : tc::Disabled)
                            : active ? tc::Amber : (isDown() ? tc::Pressed : hovered ? tc::Hover : tc::Button);
        const QColor ink = active && !grey ? tc::AmberInk : tc::Text;
        p.setPen(active || grey ? Qt::NoPen : QPen(tc::Edge, 1));
        p.setBrush(fill);
        const qreal rad = std::max(4.0, height() * 0.16);
        p.drawRoundedRect(r, rad, rad);
        const bool wide = width() > height() * 1.6;
        if (small) {
            // a companion segment: just the icon, a hairline separating it from its button
            const qreal s2 = std::round(height() * 0.72);
            QString sp = toolIconPath(iconName);
            if (!sp.isEmpty())
                p.drawPixmap(QRectF((width() - s2) / 2, (height() - s2) / 2, s2, s2).toRect(), QIcon(sp).pixmap(QSize(int(s2), int(s2)), devicePixelRatioF()));
            return;
        }
        const qreal is = std::round(height() * 0.68);
        QRectF iconRect = wide ? QRectF(height() * 0.18, (height() - is) / 2 - 1, is, is) : QRectF((width() - is) / 2 - height() * 0.05, height() * 0.07, is, is);
        QString path = toolIconPath(iconName);
        QPixmap px = path.isEmpty() ? QPixmap() : QIcon(path).pixmap(QSize(int(is), int(is)), devicePixelRatioF());
        p.setOpacity(active ? 1.0 : 0.92);
        p.setPen(ink);
        if (!px.isNull()) {
            p.drawPixmap(iconRect, px, QRectF(px.rect()));
        } else if (!wide) {
            QFont f = uiPx(font(), 9);
            p.setFont(f);
            p.drawText(r.adjusted(2, 2, -2, -12), Qt::AlignCenter | Qt::TextWordWrap, label);
        }
        if (wide) {
            QFont f = uiPx(font(), std::clamp(int(height() * 0.29), 10, 13));
            f.setBold(active);
            p.setFont(f);
            QRectF tr(iconRect.right() + height() * 0.18, 0,
                      width() - iconRect.right() - height() * 0.18 - (badge.isEmpty() ? 6 : 18) - (corner ? corner->width() + 4 : 0), height());
            // a label that doesn't fit gets smaller, then shortened; it never disappears
            for (int px = f.pixelSize(); px > 8 && QFontMetrics(f).horizontalAdvance(label) > tr.width(); --px) f.setPixelSize(px - 1);
            p.setFont(f);
            p.drawText(tr, Qt::AlignVCenter | Qt::AlignLeft, QFontMetrics(f).elidedText(label, Qt::ElideRight, int(tr.width())));
        }
        p.setOpacity(1.0);
        QFont f = uiPx(font(), std::clamp(int(height() * 0.25), 8, 12));
        f.setBold(true);
        p.setFont(f);
        const qreal inset = corner && wide ? corner->width() + 4 : 0;
        QRectF kr(r.right() - 14 - inset, r.bottom() - 14, 12, 13);
        if (!active) {
            p.setPen(QColor(0, 0, 0, 130));
            p.drawText(kr.translated(1, 1), Qt::AlignRight | Qt::AlignBottom, badge);
        }
        p.setPen(ink);
        p.drawText(kr, Qt::AlignRight | Qt::AlignBottom, badge);
    }

private:
    bool hovered = false;
};

/// Centered section title with a full-width underline.
class SectionHeader : public QWidget {
public:
    explicit SectionHeader(const QString &t) : text(t) { setFixedHeight(gCompact ? lowOr(20, 15) : 24); }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setPen(palette().color(QPalette::WindowText));
        QFont f = uiPx(font(), gCompact ? 11 : 12);
        p.setFont(f);
        p.drawText(QRect(0, 0, width(), height() - 5), Qt::AlignHCenter | Qt::AlignBottom, text);
        p.setPen(QPen(palette().color(QPalette::WindowText), 1.5));
        p.drawLine(QPointF(0, height() - 1.5), QPointF(width(), height() - 1.5));
    }

private:
    QString text;
};

/// What a panel button does and how it is labeled.
struct ToolDef {
    const char *icon;
    const char *label;
    const char *name;    // tooltip
    int cmd;             // command to send, or -1 for Paint (its own handler)
    int tool;            // bonk_tool() value that lights it up, or -1
    const char *key;     // badge: the tool's key
};

const ToolDef kBrushTools[] = {
    {"select", "Select", "Selection tool", CMD_TOOL_SELECT, 0, "1"},
    {"block", "Block", "Block tool", CMD_TOOL_BLOCK, 1, "N"},
    {"vertex", "Vertex", "Vertex tool", CMD_TOOL_VERTEX, 2, "V"},
    {"bisect-split", "Bisect", "Bisect tool", CMD_TOOL_BISECT, 3, "B"},
};
const ToolDef kEntityTools[] = {
    {"mannequin", "Mannequin", "Scale mannequin (32 × 32 × 72, the player): click a surface to stand one on it", CMD_TOOL_MANNEQUIN, 4, ""},
    {"car", "Car", "Car (176 × 96 × 80, about Half-Life 2's jeep): click a surface to park one there.\nMeasurement buddies are never exported.", CMD_TOOL_CAR, 4, ""},
    {"grid", "Grid", "Towns & Cities grid, at true size around the model origin: 64-unit cells (walls run on\n"
                     "these lines) and 32-unit fine squares (the furniture footprint squares). The side views\n"
                     "show the floor and the ceiling 128 up. Click again to hide it.", CMD_TOGGLE_TC_GRID, -1, ""},
    {"walls", "Walls", "Reference walls, built like Towns & Cities walls in the top view:\n"
                       "drag to build (straight or at 45°), Shift+drag for a room,\n"
                       "right-drag or Ctrl+drag to delete, right-click a wall to remove it.\n"
                       "8 thick, 128 tall, like the game's. Never exported. Alt: off the T&C grid.", CMD_TOOL_WALL, 4, ""},
};
const ToolDef kModelTools[] = {
    {"origin", "Origin", "Origin tool: place the piece's middle on the floor. The green arrow is its front:\n"
                         "south (down in the top view) is the way it faces in Towns & Cities", CMD_TOOL_ORIGIN, 5, "O"},
    {"face", "Paint", "Paint: opens the Texture Picker; click faces to select, right-click to paint,\n"
                      "drag to move the texture. Press again to put the picker away", -1, 6, "P"},
};
/// Toggles: lit while on
const ToolDef kSelectionOptions[] = {
    {"ignore-groups", "Ignore Groups", "Ignore Groups: clicks pick single brushes instead of their whole group", CMD_IGNORE_GROUPS, -1, ""},
    {"box-touch", "Box: Touching", "Selection box", CMD_TOGGLE_BOX_TOUCH, -1, ""},
    {"axis-lock", "Axis Lock", "Lock movement to axis: G / Shift moves stay on the axis you move along most", CMD_TOGGLE_AXIS_LOCK, -1, ""},
};

/// Left-hand panel: Brush Manipulation, Entities and Model Tools sections.
/// Layouts: 0 icons (three per row, sized to the pane; short rows stretch),
/// 1 list (one labeled button per row), 2 compact list.
class ToolPanel : public QWidget {
public:
    struct Entry { ToolDef def; ToolButton *button; bool inRowOf3; };
    std::vector<Entry> entries;
    std::function<void(int)> layoutChosen; // right-click menu picked a layout

    ToolPanel(std::function<void(int)> onCommand, std::function<void()> onPaint, int layoutMode, QWidget *parent = nullptr)
        : QWidget(parent), onCommand(std::move(onCommand)), onPaint(std::move(onPaint)) {
        setMinimumWidth(gCompact ? lowOr(120, 104) : 140);
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
        setContextMenuPolicy(Qt::CustomContextMenu);
        QObject::connect(this, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
            QMenu m;
            const char *names[3] = {"Icons", "List", "Compact List"};
            for (int i = 0; i < 3; ++i) {
                QAction *a = m.addAction(QString::fromLatin1(names[i]), [this, i] {
                    setLayoutMode(i);
                    if (layoutChosen) layoutChosen(i);
                });
                a->setCheckable(true);
                a->setChecked(i == mode);
            }
            m.exec(mapToGlobal(pos));
        });
        setLayoutMode(layoutMode);
    }

    void setLayoutMode(int m) {
        mode = std::clamp(m, 0, 2);
        // rebuild the buttons
        if (QLayout *old = layout()) {
            QLayoutItem *it;
            while ((it = old->takeAt(0))) {
                if (it->layout()) {
                    QLayoutItem *c;
                    while ((c = it->layout()->takeAt(0))) {
                        delete c->widget();
                        delete c;
                    }
                }
                delete it->widget();
                delete it;
            }
            delete old;
        }
        entries.clear();
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(gCompact ? 6 : 10, gCompact ? 2 : 4, gCompact ? 6 : 10, gCompact ? 4 : 8);
        v->setSpacing(gCompact ? 3 : 6);
        auto section = [&](const char *title, const ToolDef *all, int count) {
            // tools hidden right now (collision editing, Simple mode) are left out
            std::vector<ToolDef> shown;
            for (int i = 0; i < count; ++i)
                if (!hidden.contains(QString::fromLatin1(all[i].icon))) shown.push_back(all[i]);
            const ToolDef *defs = shown.data();
            const int n = int(shown.size());
            if (n == 0) return;
            v->addWidget(new SectionHeader(QString::fromUtf8(title)));
            const int perRow = mode == 0 ? 3 : 1;
            for (int row = 0; row < n; row += perRow) {
                auto *h = new QHBoxLayout;
                h->setSpacing(4);
                int inRow = std::min(perRow, n - row);
                for (int k = 0; k < inRow; ++k) {
                    const ToolDef &d = defs[row + k];
                    auto *b = new ToolButton;
                    b->iconName = QString::fromLatin1(d.icon);
                    b->label = QString::fromUtf8(d.label);
                    b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                    int c = d.cmd;
                    auto oc = onCommand;
                    auto ot = onPaint;
                    if (c >= 0) QObject::connect(b, &QAbstractButton::clicked, this, [oc, c] { oc(c); });
                    else QObject::connect(b, &QAbstractButton::clicked, this, [ot] { ot(); });
                    entries.push_back({d, b, mode == 0 && inRow == 3});
                    h->addWidget(b);
                    if (d.cmd == CMD_TOOL_SELECT) {
                        // [ Select  1 |▭] : point and click on the left, box select on the right
                        selectBox = new ToolButton(b);
                        selectBox->small = true;
                        selectBox->iconName = QStringLiteral("box-instant");
                        QObject::connect(selectBox, &QAbstractButton::clicked, this, [oc] { oc(CMD_TOGGLE_SEL_BOX_MODE); });
                        b->corner = selectBox;
                        b->placeCorner();
                    }
                    if (d.cmd == CMD_TOOL_VERTEX && !hidden.contains(QStringLiteral("vertex-pick"))) {
                        // [ Vertex  3 |↖] : the segment turns on vertex select
                        vertexPick = new ToolButton(b);
                        vertexPick->small = true;
                        vertexPick->iconName = QStringLiteral("select");
                        vertexPick->setToolTip(QStringLiteral("Vertex select: click or box vertices on any brush (Ctrl adds),\n"
                                                              "then G moves them, R turns them and S scales them.\nClick again to turn it off."));
                        QObject::connect(vertexPick, &QAbstractButton::clicked, this, [oc] { oc(CMD_TOGGLE_VERTEX_PICK); });
                        b->corner = vertexPick;
                        b->placeCorner();
                    }
                }
                if (mode == 0 && inRow == 3) h->addStretch(1);
                v->addLayout(h);
            }
            v->addSpacing(gCompact ? 3 : 6);
        };
        vertexPick = nullptr;
        selectBox = nullptr;
        section("Brush Manipulation", kBrushTools, 4);
        // Block tool: what it makes (shown while the Block tool is active)
        shapeBox = new QWidget;
        {
            auto *sv = new QVBoxLayout(shapeBox);
            sv->setContentsMargins(0, 0, 0, 0);
            sv->setSpacing(gCompact ? 2 : 4);
            sv->addWidget(new SectionHeader(QStringLiteral("Shape")));
            shapeCombo = new QComboBox;
            for (const char *n : {"Block", "Cylinder", "Wedge", "Spike", "Orb", "Arch"}) shapeCombo->addItem(QString::fromLatin1(n));
            shapeCombo->setToolTip(QStringLiteral("What the Block tool makes. Round shapes stand along the depth of the view you draw in:\n"
                                                  "drawn in the top view a cylinder stands up, in the front or side view it lies down.\n"
                                                  "Right-drag (Quick Draw) makes one a single grid unit deep."));
            sv->addWidget(shapeCombo);
            auto *fr = new QHBoxLayout;
            facesLabel = new QLabel;
            facesSlider = new QSlider(Qt::Horizontal);
            facesSlider->setRange(2, 32);
            facesSlider->setToolTip(QStringLiteral("How many sides round shapes get (orbs use 4–16)"));
            fr->addWidget(facesLabel);
            fr->addWidget(facesSlider, 1);
            sv->addLayout(fr);
            archRow = new QWidget;
            auto *ar = new QHBoxLayout(archRow);
            ar->setContentsMargins(0, 0, 0, 0);
            ar->addWidget(new QLabel(QStringLiteral("Thickness")));
            archThick = new QSpinBox;
            archThick->setRange(1, 1024);
            archThick->setSuffix(QStringLiteral(" u"));
            archThick->setToolTip(QStringLiteral("How thick the arch's ring is, in units"));
            ar->addWidget(archThick, 1);
            sv->addWidget(archRow);
            QSettings st;
            archThick->setValue(std::clamp(st.value("tools/archThickness", 16).toInt(), 1, 1024));
            const int sh = std::clamp(st.value("tools/blockShape", 0).toInt(), 0, 5);
            const int fc = std::clamp(st.value("tools/blockFaces", 8).toInt(), 3, 32);
            shapeCombo->setCurrentIndex(sh);
            facesSlider->setValue(fc);
            auto apply = [this] {
                const int sh2 = shapeCombo->currentIndex(), fc2 = facesSlider->value();
                QSettings st2;
                st2.setValue("tools/blockShape", sh2);
                st2.setValue("tools/blockFaces", fc2);
                st2.setValue("tools/archThickness", archThick->value());
                bonk_set_arch_thickness(float(archThick->value()));
                const unsigned f = bonk_set_block_shape(sh2, fc2);
                int out[3] = {0, 0, 0};
                bonk_block_shape(out);
                facesLabel->setText(sh2 == 5 ? QStringLiteral("Segments %1").arg(out[2]) : QStringLiteral("Faces %1").arg(out[2]));
                facesLabel->setEnabled(sh2 == 1 || sh2 == 3 || sh2 == 4 || sh2 == 5);
                archRow->setVisible(sh2 == 5);
                facesSlider->setEnabled(facesLabel->isEnabled());
                if (repaint) repaint(f);
            };
            QObject::connect(shapeCombo, &QComboBox::currentIndexChanged, this, apply);
            QObject::connect(facesSlider, &QSlider::valueChanged, this, apply);
            QObject::connect(archThick, &QSpinBox::valueChanged, this, apply);
            apply();
        }
        v->addWidget(shapeBox);
        section("Measurement Buddies", kEntityTools, int(std::size(kEntityTools)));
        section("Model Tools", kModelTools, int(std::size(kModelTools)));
        section("Selection Options", kSelectionOptions, 3);
        v->addStretch(1);
        resizeButtons();
        if (lastSync) lastSync();
    }

    int layoutMode() const { return mode; }
    std::function<void(unsigned)> repaint; // after the shape changes
    /// Tools to leave out (by icon name, plus "vertex-pick"); rebuilds when it changes.
    QSet<QString> hidden;
    void setHidden(const QSet<QString> &h) {
        if (h == hidden) return;
        hidden = h;
        setLayoutMode(mode);
    }

    void sync(int tool, int bisectMode, bool grey) {
        lastSync = [this, tool, bisectMode, grey] { sync(tool, bisectMode, grey); };
        int opts[4] = {0, 1, 1, 0};
        bonk_selection_options(opts);
        if (shapeBox) shapeBox->setVisible(tool == 1);
        const int boxMode = bonk_sel_box_mode();
        if (selectBox) {
            selectBox->active = tool == 0 && boxMode != 0;
            selectBox->grey = grey;
            selectBox->iconName = QString::fromLatin1(boxMode == 2 ? "box-enter" : "box-instant");
            selectBox->setToolTip(boxMode == 0 ? QStringLiteral("Box select: every drag draws a selection box, even over brushes.\n"
                                                                  "Click again to switch between instant and select + Enter.")
                                  : boxMode == 1 ? QStringLiteral("Box select, instant: what the box touches is selected as you drag; the box\n"
                                                                  "stays up to adjust. Delete, G, S, R work on what it caught.\n"
                                                                  "Click: select + Enter mode. The Select half (or 1): point and click.")
                                                 : QStringLiteral("Box select + Enter: drag a box, adjust it (handles, S, G), Enter selects.\n"
                                                                  "Click: instant mode. The Select half (or 1): point and click."));
            selectBox->update();
        }
        if (vertexPick) {
            vertexPick->active = tool == 2 && bonk_vertex_pick();
            vertexPick->grey = grey;
            vertexPick->update();
        }
        for (Entry &e : entries) {
            ToolButton *b = e.button;
            const ToolDef &d = e.def;
            b->active = d.tool == tool;
            if (d.cmd == CMD_TOOL_MANNEQUIN || d.cmd == CMD_TOOL_CAR || d.cmd == CMD_TOOL_WALL)
                b->active = tool == 4 && bonk_place_kind() == (d.cmd == CMD_TOOL_WALL ? 2 : d.cmd == CMD_TOOL_CAR ? 1 : 0);
            if (d.cmd == CMD_TOGGLE_TC_GRID) b->active = bonk_show_tc_grid();
            if (d.cmd == CMD_TOOL_SELECT) b->active = tool == 0 && bonk_sel_box_mode() == 0;
            if (d.cmd == CMD_TOOL_VERTEX) b->active = tool == 2 && !bonk_vertex_pick();
            b->grey = grey;
            if (d.cmd == CMD_IGNORE_GROUPS || d.cmd == CMD_TOGGLE_BOX_TOUCH || d.cmd == CMD_TOGGLE_AXIS_LOCK) {
                QString tip = QString::fromUtf8(d.name);
                if (d.cmd == CMD_IGNORE_GROUPS) {
                    b->active = opts[0];
                    tip += QStringLiteral(" (I or Ctrl+W)");
                } else if (d.cmd == CMD_TOGGLE_BOX_TOUCH) {
                    b->active = opts[1];
                    b->iconName = QString::fromLatin1(opts[1] ? "box-touch" : "box-inside");
                    b->label = opts[1] ? QStringLiteral("Box: Touching") : QStringLiteral("Box: Inside");
                    tip = opts[1] ? QStringLiteral("Selection box takes everything it touches.\nClick: only what's fully inside")
                                  : QStringLiteral("Selection box takes only what's fully inside.\nClick: everything it touches");
                } else {
                    b->active = opts[2];
                    tip += QStringLiteral(".\nAlt while holding G / Shift flips it for that move");
                }
                b->badge.clear();
                b->setToolTip(tip);
                b->update();
                continue;
            }
            b->badge = QString::fromUtf8(d.key);
            // the tool's letter, and the number key that does the same
            static const char *digits[7] = {"1", "2", "3", "4", "", "5", "6"};
            QString keys = QString::fromUtf8(d.key);
            if (*d.key && d.tool >= 0 && d.tool < 7 && *digits[d.tool] && keys != QLatin1String(digits[d.tool]))
                keys += QStringLiteral(" or ") + QString::fromUtf8(digits[d.tool]);
            QString tip = keys.isEmpty() ? QString::fromUtf8(d.name) : QStringLiteral("%1 (%2)").arg(QString::fromUtf8(d.name), keys);
            if (d.cmd == CMD_TOOL_VERTEX) tip += QStringLiteral("\nPress again (or click again): vertex select on / off");
            if (d.cmd == CMD_TOOL_BISECT) {
                static const char *icons[3] = {"bisect-split", "bisect-delete", "bisect-delete-larger"};
                static const char *labels[3] = {"Bisect", "Bisect ✕", "Bisect ✕✕"};
                static const char *modes[3] = {"Split", "Split & Delete (smaller side)", "Split & Delete (larger side)"};
                const int m = std::clamp(bisectMode, 0, 2);
                b->iconName = QString::fromUtf8(icons[m]);
                b->label = QString::fromUtf8(labels[m]);
                tip += QStringLiteral("\nMode: %1. Click again (or press B / 4) for %2.\nF flips a pending cut.")
                           .arg(QString::fromUtf8(modes[m]), QString::fromUtf8(modes[(m + 1) % 3]));
            }
            b->setToolTip(tip + QStringLiteral("\n(Right-click the panel: Icons / List / Compact List)"));
            b->update();
        }
    }

protected:
    void resizeEvent(QResizeEvent *e) override {
        QWidget::resizeEvent(e);
        resizeButtons();
    }

private:
    std::function<void(int)> onCommand;
    std::function<void()> onPaint;
    std::function<void()> lastSync;
    int mode = 0;
    ToolButton *vertexPick = nullptr;
    ToolButton *selectBox = nullptr;
    QWidget *shapeBox = nullptr;
    QComboBox *shapeCombo = nullptr;
    QSlider *facesSlider = nullptr;
    QWidget *archRow = nullptr;
    QSpinBox *archThick = nullptr;
    QLabel *facesLabel = nullptr;

    /// Icons follow the pane's width (3 per row); lists have a fixed height.
    void resizeButtons() {
        const int margins = gCompact ? lowOr(12, 8) : 20;
        int sq;
        if (mode == 0) {
            const int lo = gCompact ? lowOr(26, 18) : 30, hi = gCompact ? lowOr(40, 30) : 56;
            sq = std::clamp((width() - margins - 8) / 3, lo, hi);
        } else {
            sq = mode == 1 ? (gCompact ? lowOr(34, 24) : 44) : (gCompact ? lowOr(24, 18) : 30);
        }
        for (Entry &e : entries) {
            e.button->setFixedHeight(sq);
            if (e.inRowOf3) e.button->setFixedWidth(sq);
            else {
                e.button->setMinimumWidth(sq);
                e.button->setMaximumWidth(QWIDGETSIZE_MAX);
            }
        }
    }
};

// ------------------------------------------------------------------ layers pane

/// Layers and the groups on them. Click a layer to make it active (new
/// brushes go there), double-click to select its contents; click a group to
/// select it, double-click to rename. Right-click for more. While a
/// collision layer is active, the visual model is ghosted: the slider sets
/// how visible it is.
class LayersPane : public QWidget {
public:
    QWidget *ghostRow = nullptr;
    QWidget *lookRowW = nullptr;
    bool simple = false; // Simple mode: no Visual ghost / Collision look rows

    std::function<void(unsigned)> changed;
    std::function<void()> toggleCollisionLook;
    std::function<void()> newCollision; // + Collision: ask Complex or Simplified

    explicit LayersPane(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumWidth(gCompact ? 170 : 200);
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(gCompact ? 4 : 8, 4, gCompact ? 4 : 8, gCompact ? 4 : 8);
        v->setSpacing(gCompact ? 3 : 6);
        tree = new QTreeWidget;
        tree->setColumnCount(2);
        tree->setHeaderLabels({QStringLiteral("Show"), QStringLiteral("Layer / group")});
        tree->header()->setStretchLastSection(true);
        // a fixed narrow column for the Show boxes: sizing it to its contents
        // walked every row of big imported models on each refresh
        tree->header()->setSectionResizeMode(0, QHeaderView::Fixed);
        tree->header()->resizeSection(0, fontMetrics().horizontalAdvance(QStringLiteral("Show")) + (gCompact ? 22 : 28));
        tree->setRootIsDecorated(true);
        tree->setTreePosition(1); // nesting shows in the name column, the Show boxes stay in a straight line
        tree->setIndentation(gCompact ? 12 : 16);
        tree->setContextMenuPolicy(Qt::CustomContextMenu);
        tree->setFocusPolicy(Qt::NoFocus);
        v->addWidget(tree, 1);

        ghostRow = new QWidget;
        auto *gr = new QHBoxLayout(ghostRow);
        gr->setContentsMargins(0, 0, 0, 0);
        auto *gl = new QLabel(QStringLiteral("Visual ghost"));
        gl->setToolTip(QStringLiteral("While you edit a collision layer, the visual model is see-through and can't be clicked.\n"
                                      "This sets how visible it is. Its Show box hides it completely."));
        ghost = new QSlider(Qt::Horizontal);
        ghost->setRange(0, 100);
        ghost->setValue(QSettings().value("layers/ghostOpacity", 25).toInt());
        ghost->setToolTip(gl->toolTip());
        gr->addWidget(gl);
        gr->addWidget(ghost, 1);
        v->addWidget(ghostRow);
        // View → Collision Look, by the ghost slider: orange glass or solid pieces in their own colors
        lookRowW = new QWidget;
        auto *lookRow = new QHBoxLayout(lookRowW);
        lookRow->setContentsMargins(0, 0, 0, 0);
        auto *ll = new QLabel(QStringLiteral("Collision look"));
        lookBtn = new QToolButton;
        lookBtn->setCheckable(true);
        lookBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        lookBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        lookBtn->setToolTip(QStringLiteral("Ghosted: collision is see-through orange glass.\n"
                                           "Solid: each collision piece is opaque in its own color, so you can tell them apart.\n"
                                           "Only changes how it looks (View → Collision Look)."));
        ll->setToolTip(lookBtn->toolTip());
        QObject::connect(lookBtn, &QToolButton::clicked, this, [this] { if (toggleCollisionLook) toggleCollisionLook(); });
        lookRow->addWidget(ll);
        lookRow->addWidget(lookBtn, 1);
        v->addWidget(lookRowW);
        bonk_set_ghost_opacity(ghost->value() / 100.0f);

        auto *addRow = new QHBoxLayout;
        auto *addVis = new QPushButton(QStringLiteral("+ Visual"));
        auto *addCol = new QPushButton(QStringLiteral("+ Collision"));
        addVis->setToolTip(QStringLiteral("Add a visual layer (becomes the active layer)"));
        addCol->setToolTip(QStringLiteral("Add a collision layer. If there's a visual model, it starts as a copy of it\n"
                                          "for you to simplify into the physics hull."));
        addRow->addWidget(addVis);
        addRow->addWidget(addCol);
        v->addLayout(addRow);
        auto *selRow = new QHBoxLayout;
        auto *moveBtn = new QPushButton(QStringLiteral("Move here"));
        auto *copyBtn = new QPushButton(QStringLiteral("Copy here"));
        moveBtn->setToolTip(QStringLiteral("Move the selection to the highlighted layer"));
        copyBtn->setToolTip(QStringLiteral("Copy the selection onto the highlighted layer"));
        selRow->addWidget(moveBtn);
        selRow->addWidget(copyBtn);
        v->addLayout(selRow);

        QObject::connect(ghost, &QSlider::valueChanged, this, [this](int val) {
            bonk_set_ghost_opacity(val / 100.0f);
            QSettings().setValue("layers/ghostOpacity", val);
            if (changed) changed(F_R3D | F_R2D);
        });
        // groups start folded; remember the ones you open
        // remember what you fold and unfold: layers, the Visual / Collision headings, groups
        QObject::connect(tree, &QTreeWidget::itemExpanded, this, [this](QTreeWidgetItem *it) {
            if (rebuilding) return;
            const int kind = it->data(1, Qt::UserRole + 3).toInt(), id = it->data(1, Qt::UserRole).toInt();
            if (kind == 2) openGroups.insert(id);
            else if (kind == 1) closedLayers.remove(id);
            else closedHeads.remove(it->data(0, Qt::UserRole + 5).toInt());
            // unfolded: the selected group inside may be showing now
            QTimer::singleShot(0, this, [this] { shownGroup = -1; syncSelection(); });
        });
        QObject::connect(tree, &QTreeWidget::itemCollapsed, this, [this](QTreeWidgetItem *it) {
            if (rebuilding) return;
            const int kind = it->data(1, Qt::UserRole + 3).toInt(), id = it->data(1, Qt::UserRole).toInt();
            if (kind == 2) openGroups.remove(id);
            else if (kind == 1) closedLayers.insert(id);
            else closedHeads.insert(it->data(0, Qt::UserRole + 5).toInt());
        });
        QObject::connect(addVis, &QPushButton::clicked, this, [this] { op(0, 0); });
        QObject::connect(addCol, &QPushButton::clicked, this, [this] { if (newCollision) newCollision(); else op(1, 0); });
        QObject::connect(moveBtn, &QPushButton::clicked, this, [this] { if (int id = currentLayer()) op(4, id); });
        QObject::connect(copyBtn, &QPushButton::clicked, this, [this] { if (int id = currentLayer()) op(5, id); });
        if (qEnvironmentVariableIsSet("BONK_DEBUG_LAYERS")) {
            QObject::connect(tree, &QTreeWidget::itemPressed, this, [](QTreeWidgetItem *it, int col) { fprintf(stderr, "pressed col %d %s\n", col, qPrintable(it->text(1))); });
            QObject::connect(tree, &QObject::destroyed, this, [] {});
        }
        QObject::connect(tree, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem *it, int col) {
            if (qEnvironmentVariableIsSet("BONK_DEBUG_LAYERS")) fprintf(stderr, "itemClicked col %d kind %d id %d\n", col, it->data(1, Qt::UserRole + 3).toInt(), it->data(1, Qt::UserRole).toInt());
            if (col != 1) return;
            int kind = it->data(1, Qt::UserRole + 3).toInt();
            int id = it->data(1, Qt::UserRole).toInt();
            if (kind == 1) {
                keepGroup = 0;
                op(3, id);
            } else if (kind == 2) {
                keepGroup = id; // stays highlighted after the tree is rebuilt
                gop(0, id);
            }
        });
        QObject::connect(tree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *it, int col) {
            if (col != 1) return;
            int kind = it->data(1, Qt::UserRole + 3).toInt();
            int id = it->data(1, Qt::UserRole).toInt();
            if (kind == 1) op(6, id);
            else if (kind == 2) renameGroup(id, it->data(1, Qt::UserRole + 1).toString());
        });
        QObject::connect(tree, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem *it, int col) {
            if (rebuilding || col != 0 || it->data(1, Qt::UserRole + 3).toInt() != 1) return;
            int id = it->data(1, Qt::UserRole).toInt();
            bool on = it->checkState(0) == Qt::Checked;
            if (on != it->data(0, Qt::UserRole).toBool()) op(7, id);
        });
        QObject::connect(tree, &QTreeWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
            QTreeWidgetItem *it = tree->itemAt(pos);
            int kind = it ? it->data(1, Qt::UserRole + 3).toInt() : 0;
            int id = it ? it->data(1, Qt::UserRole).toInt() : 0;
            QString name = it ? it->data(1, Qt::UserRole + 1).toString() : QString();
            QMenu m;
            // a Visual / Collision heading with one layer under it names that layer
            if (it && kind == 0 && it->childCount() == 1 && it->child(0)->data(1, Qt::UserRole + 3).toInt() == 1) {
                QTreeWidgetItem *only = it->child(0);
                const int lid = only->data(1, Qt::UserRole).toInt();
                const QString lname = only->data(1, Qt::UserRole + 1).toString();
                m.addAction(QStringLiteral("Set Layer Name…\tF2"), [this, lid, lname] { renameLayer(lid, lname); });
                m.addSeparator();
            }
            if (kind == 1) {
                m.addAction(QStringLiteral("Make Active"), [this, id] { op(3, id); });
                m.addAction(QStringLiteral("Set Layer Name…\tF2"), [this, id, name] { renameLayer(id, name); });
                m.addAction(QStringLiteral("Select Contents"), [this, id] { op(6, id); });
                QAction *own = m.addAction(QStringLiteral("Own Origin"), [this, id] { op(9, id); });
                own->setCheckable(true);
                own->setChecked(it->data(1, Qt::UserRole + 4).toBool());
                own->setToolTip(QStringLiteral("Give this layer its own origin (set it with the Origin tool while the layer is active)"));
                m.addSeparator();
                m.addAction(QStringLiteral("Move Selection Here"), [this, id] { op(4, id); });
                m.addAction(QStringLiteral("Copy Selection Here"), [this, id] { op(5, id); });
                m.addSeparator();
                int count = it->data(1, Qt::UserRole + 2).toInt();
                m.addAction(QStringLiteral("Delete Layer…"), [this, id, name, count] {
                    if (count > 0 && QMessageBox::question(this, QStringLiteral("Delete layer"),
                            QStringLiteral("Delete \"%1\" and the %2 item(s) on it?").arg(name).arg(count)) != QMessageBox::Yes)
                        return;
                    op(2, id);
                });
            } else if (kind == 2) {
                m.addAction(QStringLiteral("Select"), [this, id] { gop(0, id); });
                m.addAction(QStringLiteral("Duplicate"), [this, id] { gop(1, id); });
                m.addAction(QStringLiteral("Set Group Name…\tF2"), [this, id, name] { renameGroup(id, name); });
                m.addSeparator();
                m.addAction(QStringLiteral("Ungroup"), [this, id] { gop(2, id); });
                m.addAction(QStringLiteral("Delete Group and Its Brushes"), [this, id] { gop(3, id); });
            }
            m.addSeparator();
            m.addAction(QStringLiteral("Add Visual Layer"), [this] { op(0, 0); });
            m.addAction(QStringLiteral("Add Collision Layer…"), [this] { if (newCollision) newCollision(); else op(1, 0); });
            m.exec(tree->viewport()->mapToGlobal(pos));
        });
    }

    /// F2: name what's highlighted (a layer, a group, or the only layer under a heading).
    void renameCurrent() {
        QTreeWidgetItem *it = tree->currentItem();
        if (!it) return;
        int kind = it->data(1, Qt::UserRole + 3).toInt();
        if (kind == 0 && it->childCount() == 1) {
            it = it->child(0);
            kind = it->data(1, Qt::UserRole + 3).toInt();
        }
        const int id = it->data(1, Qt::UserRole).toInt();
        const QString name = it->data(1, Qt::UserRole + 1).toString();
        if (kind == 1) renameLayer(id, name);
        else if (kind == 2) renameGroup(id, name);
    }

    /// Developer aids: print the highlighted row and what's expanded; fold a layer like a click would.
    void debugCurrent() {
        QTreeWidgetItem *c = tree->currentItem();
        fprintf(stderr, "current: %s\n", c ? qPrintable(c->text(1).isEmpty() ? c->text(0) : c->text(1)) : "(none)");
        for (QTreeWidgetItemIterator it(tree); *it; ++it)
            if ((*it)->data(1, Qt::UserRole + 3).toInt() != 2) fprintf(stderr, "  %s %s\n", (*it)->isExpanded() ? "open  " : "folded", qPrintable((*it)->text(1).isEmpty() ? (*it)->text(0) : (*it)->text(1)));
    }
    void debugFold(int layerId) {
        auto it = layerRows.find(layerId);
        if (it != layerRows.end()) it->second->setExpanded(false);
    }

    /// A group picked in a view lights up here too (its parent groups open,
    /// but layers and headings you folded stay folded).
    void syncSelection() {
        const int g = bonk_selected_group();
        if (g == shownGroup) return;
        shownGroup = g;
        keepGroup = g;
        const QSignalBlocker block(tree);
        auto it = groupRows.find(g);
        if (g && it != groupRows.end()) {
            rebuilding = true; // expanding here isn't the user's choice: don't remember it as such…
            for (QTreeWidgetItem *p = it->second->parent(); p && p->data(1, Qt::UserRole + 3).toInt() == 2; p = p->parent()) {
                p->setExpanded(true);
                openGroups.insert(p->data(1, Qt::UserRole).toInt()); // …but keep them open on rebuilds
            }
            rebuilding = false;
            // highlighting a row inside something folded would unfold it: then the
            // folded row it's in lights up instead
            QTreeWidgetItem *target = it->second;
            for (QTreeWidgetItem *p = it->second->parent(); p; p = p->parent())
                if (!p->isExpanded()) target = p;
            if (!(target->flags() & Qt::ItemIsSelectable)) target = nullptr; // a folded heading
            tree->setCurrentItem(target);
            if (target) tree->scrollToItem(target);
        } else if (QTreeWidgetItem *cur = tree->currentItem(); cur && cur->data(1, Qt::UserRole + 3).toInt() == 2) {
            // the selection isn't a whole group any more: back to its layer
            QTreeWidgetItem *l = cur;
            while (l && l->data(1, Qt::UserRole + 3).toInt() == 2) l = l->parent();
            tree->setCurrentItem(l);
        }
    }

    void syncCollisionLook(bool solid) {
        lookBtn->setChecked(solid);
        lookBtn->setText(solid ? QStringLiteral("Solid") : QStringLiteral("Ghosted"));
        QString ic = toolIconPath(solid ? QStringLiteral("collision-solid") : QStringLiteral("collision-ghost"));
        lookBtn->setIcon(ic.isEmpty() ? QIcon() : QIcon(ic));
    }

    /// Developer aid: click a layer's Show box.
    void clickShow(int layerId) {
        for (QTreeWidgetItemIterator it(tree); *it; ++it)
            if ((*it)->data(1, Qt::UserRole + 3).toInt() == 1 && (*it)->data(1, Qt::UserRole).toInt() == layerId) {
                // a real click on the box, the way a mouse does it
                tree->scrollToItem(*it);
                const QRect r = tree->visualItemRect(*it);
                const int x = tree->header()->sectionPosition(0) + tree->header()->sectionSize(0) / 2;
                const QPoint p(std::min(x, 12), r.center().y());
                QMouseEvent press(QEvent::MouseButtonPress, p, tree->viewport()->mapToGlobal(p), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                QMouseEvent release(QEvent::MouseButtonRelease, p, tree->viewport()->mapToGlobal(p), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
                QApplication::sendEvent(tree->viewport(), &press);
                QApplication::sendEvent(tree->viewport(), &release);
                return;
            }
    }

    /// Developer aid: click the n-th group row's name, the way a mouse does.
    void clickGroup(int n) {
        int k = 0;
        for (QTreeWidgetItemIterator it(tree); *it; ++it)
            if ((*it)->data(1, Qt::UserRole + 3).toInt() == 2 && (*it)->parent() && (*it)->parent()->data(1, Qt::UserRole + 3).toInt() == 1 && k++ == n) {
                tree->scrollToItem(*it);
                const QRect r = tree->visualItemRect(*it);
                const QPoint p(tree->header()->sectionPosition(1) + tree->header()->sectionSize(1) / 2, r.center().y());
                QMouseEvent press(QEvent::MouseButtonPress, p, tree->viewport()->mapToGlobal(p), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                QMouseEvent release(QEvent::MouseButtonRelease, p, tree->viewport()->mapToGlobal(p), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
                QApplication::sendEvent(tree->viewport(), &press);
                QApplication::sendEvent(tree->viewport(), &release);
                fprintf(stderr, "clicked group row %d (%s)\n", n, qPrintable((*it)->text(1)));
                return;
            }
    }

    /// Rebuild the tree if the document's layers or groups changed.
    void refresh(bool force = false) {
        ghostRow->setVisible(bonk_editing_collision() && !simple);
        if (lookRowW) lookRowW->setVisible(!simple);
        unsigned long long rev = bonk_layers_rev();
        if (!force && rev == lastRev) return;
        lastRev = rev;
        const int keep = currentLayer();
        rebuilding = true;
        tree->setUpdatesEnabled(false);
        const QSignalBlocker block(tree);
        tree->clear();
        QFont groupFont = font();
        groupFont.setBold(true);
        QTreeWidgetItem *heads[2];
        const char *gnames[2] = {"Visual", "Collision"};
        for (int g = 0; g < 2; ++g) {
            heads[g] = new QTreeWidgetItem(tree);
            heads[g]->setText(0, QString::fromLatin1(gnames[g]));
            heads[g]->setFirstColumnSpanned(true);
            heads[g]->setFont(0, groupFont);
            heads[g]->setFlags(Qt::ItemIsEnabled);
            heads[g]->setData(0, Qt::UserRole + 5, g);
            if (g == 1) heads[g]->setForeground(0, QColor(255, 143, 41));
        }
        std::map<int, QTreeWidgetItem *> layerItems;
        QTreeWidgetItem *sel = nullptr;
        int n = bonk_layer_count();
        for (int i = 0; i < n; ++i) {
            int info[6] = {0};
            QString name = QString::fromUtf8(bonk_layer_info(i, info));
            auto *it = new QTreeWidgetItem(heads[info[1] ? 1 : 0]);
            it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
            it->setCheckState(0, info[2] ? Qt::Checked : Qt::Unchecked);
            it->setData(0, Qt::UserRole, bool(info[2]));
            it->setData(1, Qt::UserRole, info[0]);
            it->setData(1, Qt::UserRole + 1, name);
            it->setData(1, Qt::UserRole + 2, info[5]);
            it->setData(1, Qt::UserRole + 3, 1);
            it->setText(1, QStringLiteral("%1%2  (%3)").arg(info[4] ? QStringLiteral("● ") : QString(), name).arg(info[5]));
            it->setToolTip(1, info[4] ? QStringLiteral("Active layer: new brushes go here") : QStringLiteral("Click to make active, double-click to select its contents"));
            if (info[4]) {
                QFont bf = font();
                bf.setBold(true);
                it->setFont(1, bf);
            }
            layerItems[info[0]] = it;
            if (info[0] == keep || (!keep && info[4])) sel = it;
        }
        // groups under their layer (nested groups under their parent)
        int gn = bonk_group_count();
        struct G { int id, parent, layer, count; QString name; };
        std::vector<G> gs;
        for (int i = 0; i < gn; ++i) {
            int gi[4] = {0};
            QString nm = QString::fromUtf8(bonk_group_info(i, gi));
            gs.push_back({gi[0], gi[1], gi[2], gi[3], nm});
        }
        std::map<int, QTreeWidgetItem *> groupItems;
        std::function<void(int, QTreeWidgetItem *)> addChildren = [&](int parent, QTreeWidgetItem *under) {
            for (const G &g : gs) {
                if (g.parent != parent) continue;
                QTreeWidgetItem *host = under;
                if (!host) {
                    auto li = layerItems.find(g.layer);
                    if (li == layerItems.end()) continue;
                    host = li->second;
                }
                auto *gi = new QTreeWidgetItem(host);
                gi->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
                gi->setText(1, QStringLiteral("▣ %1  (%2)").arg(g.name).arg(g.count));
                gi->setData(1, Qt::UserRole, g.id);
                gi->setData(1, Qt::UserRole + 1, g.name);
                gi->setData(1, Qt::UserRole + 3, 2);
                gi->setToolTip(1, QStringLiteral("Group: click to select it, double-click to rename, right-click to duplicate or ungroup"));
                groupItems[g.id] = gi;
                addChildren(g.id, gi);
            }
        };
        addChildren(0, nullptr);
        for (int g = 0; g < 2; ++g) heads[g]->setExpanded(!closedHeads.contains(g));
        for (auto &li : layerItems) li.second->setExpanded(!closedLayers.contains(li.first));
        for (auto &gi : groupItems) gi.second->setExpanded(openGroups.contains(gi.first));
        groupRows = groupItems;
        layerRows = layerItems;
        // the selected group stays highlighted (not its layer): clicked here or picked in a view
        auto kg = keepGroup ? groupItems.find(keepGroup) : groupItems.end();
        if (kg != groupItems.end()) tree->setCurrentItem(kg->second);
        else if (sel) tree->setCurrentItem(sel);
        if (kg == groupItems.end()) keepGroup = 0;
        tree->setUpdatesEnabled(true);
        rebuilding = false;
    }

private:
    QTreeWidget *tree;
    QSlider *ghost;
    QToolButton *lookBtn;
    int keepGroup = 0, shownGroup = -1;
    QSet<int> closedLayers, closedHeads;
    std::map<int, QTreeWidgetItem *> groupRows, layerRows;
    unsigned long long lastRev = 0;
    bool rebuilding = false;
    QSet<int> openGroups;

    int currentLayer() const {
        QTreeWidgetItem *it = tree->currentItem();
        while (it && it->data(1, Qt::UserRole + 3).toInt() == 2) it = it->parent();
        return it && it->data(1, Qt::UserRole + 3).toInt() == 1 ? it->data(1, Qt::UserRole).toInt() : 0;
    }
    /// The tree is rebuilt after the click that caused the change has
    /// finished (rebuilding inside the item's own signal crashed).
    /// Everything that follows a click in the tree happens after the click's
    /// own handler has returned: refreshing the window rebuilds this tree,
    /// and deleting the item Qt is still in the middle of handling crashed.
    void emitChanged(unsigned f) {
        QTimer::singleShot(0, this, [this, f] {
            if (changed) changed(f);
            refresh(true);
        });
    }
    void op(int o, int id) { emitChanged(bonk_layer_op(o, id)); }
    void gop(int o, int id) { emitChanged(bonk_group_op(o, id)); }
    void renameLayer(int id, const QString &cur) {
        bool ok = false;
        QString n = QInputDialog::getText(this, QStringLiteral("Set layer name"), QStringLiteral("Name:"), QLineEdit::Normal, cur, &ok);
        if (ok && !n.trimmed().isEmpty()) {
            QByteArray b = n.trimmed().toUtf8();
            emitChanged(bonk_layer_rename(id, b.constData()));
        }
    }
    void renameGroup(int id, const QString &cur) {
        bool ok = false;
        QString n = QInputDialog::getText(this, QStringLiteral("Rename group"), QStringLiteral("Name (e.g. Door, Window):"), QLineEdit::Normal, cur, &ok);
        if (ok) {
            QByteArray b = n.toUtf8();
            emitChanged(bonk_group_rename(id, b.constData()));
        }
    }
};

// ------------------------------------------------------------------ paths

/// Clean a game path the way Source wants it: lowercase, forward slashes,
/// spaces become underscores, no doubled or trailing slashes. Characters that
/// can't appear in a game path become underscores and are reported in `bad`.
QString cleanGamePath(const QString &in, QString *bad = nullptr) {
    QString s = in.trimmed().toLower();
    s.replace(QLatin1Char('\\'), QLatin1Char('/'));
    QString out;
    for (QChar c : s) {
        if (c == QLatin1Char(' ')) {
            out += QLatin1Char('_');
        } else if ((c >= QLatin1Char('a') && c <= QLatin1Char('z')) || (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
                   c == QLatin1Char('_') || c == QLatin1Char('-') || c == QLatin1Char('/') || c == QLatin1Char('.')) {
            out += c;
        } else {
            if (bad && !bad->contains(c)) *bad += c;
            out += QLatin1Char('_');
        }
    }
    while (out.contains(QStringLiteral("//"))) out.replace(QStringLiteral("//"), QStringLiteral("/"));
    while (out.startsWith(QLatin1Char('/'))) out.remove(0, 1);
    while (out.endsWith(QLatin1Char('/'))) out.chop(1);
    return out;
}

/// A model path as typed by the user, without "models/" or ".mdl".
QString cleanModelPath(const QString &in, QString *bad = nullptr) {
    QString s = cleanGamePath(in, bad);
    if (s.startsWith(QStringLiteral("models/"))) s.remove(0, 7);
    if (s.endsWith(QStringLiteral(".mdl"))) s.chop(4);
    return s;
}

/// A project name usable as a folder and a path component.
QString cleanProjectName(const QString &in) {
    QString s = cleanGamePath(in);
    s.replace(QLatin1Char('/'), QLatin1Char('_'));
    s.replace(QLatin1Char('.'), QLatin1Char('_'));
    return s;
}

// ------------------------------------------------------------------ project file

/// A Bonk project: a folder with a .bonkpj file, assets/, Model Projects/
/// and the addon/ folder that gets uploaded to the Workshop.
struct Project {
    QString file; // absolute path of the .bonkpj; empty = no project open
    QString name;
    QString basePath = QString();                              // models/<base>/<model>.mdl
    QString texturePool = QString();                           // shared VTFs
    QString modelMaterials = QStringLiteral("materials/models/{model}"); // per-model VMTs

    bool isOpen() const { return !file.isEmpty(); }
    QString dir() const { return QFileInfo(file).absolutePath(); }
    QString texturesDir() const { return dir() + QStringLiteral("/assets/Textures"); }
    QString originalsDir() const { return dir() + QStringLiteral("/assets/Original Textures"); }
    QString modelsDir() const { return dir() + QStringLiteral("/Model Projects"); }
    QString addonOverride; // the Spawnlist Creator works on an addon folder directly
    QString addonDir() const { return addonOverride.isEmpty() ? dir() + QStringLiteral("/addon/") + name : addonOverride; }
    QString buildDir() const { return dir() + QStringLiteral("/.build"); }
    QString materialsFor(const QString &modelPath) const {
        QString p = modelMaterials;
        p.replace(QStringLiteral("{model}"), modelPath.isEmpty() ? QStringLiteral("<model path>") : modelPath);
        return p;
    }
    /// Default model path for a new model file called `stem`.
    QString defaultModelPath(const QString &stem) const {
        QString s = cleanModelPath(stem);
        return basePath.isEmpty() ? s : basePath + QLatin1Char('/') + s;
    }

    static QString quoted(const QString &k, const QString &v) {
        QString e = v;
        e.replace(QLatin1Char('"'), QLatin1Char('\''));
        return QStringLiteral("\t\"%1\" \"%2\"\n").arg(k, e);
    }

    bool save(QString *err) const {
        QFile f(file);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
            if (err) *err = QStringLiteral("Can't write %1: %2").arg(file, f.errorString());
            return false;
        }
        QString o = QStringLiteral("// Bonk! Model Prop-inator! project\n\"BonkProject\"\n{\n");
        o += quoted(QStringLiteral("version"), QStringLiteral("1"));
        o += quoted(QStringLiteral("name"), name);
        o += quoted(QStringLiteral("base_path"), basePath);
        o += quoted(QStringLiteral("texture_pool"), texturePool);
        o += quoted(QStringLiteral("model_materials"), modelMaterials);
        o += QStringLiteral("}\n");
        f.write(o.toUtf8());
        return true;
    }

    bool load(const QString &path, QString *err) {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            if (err) *err = QStringLiteral("Can't read %1: %2").arg(path, f.errorString());
            return false;
        }
        const QString text = QString::fromUtf8(f.readAll());
        if (!text.contains(QStringLiteral("\"BonkProject\""))) {
            if (err) *err = QStringLiteral("%1 isn't a Bonk! project file.").arg(QFileInfo(path).fileName());
            return false;
        }
        Project p;
        p.file = QFileInfo(path).absoluteFilePath();
        p.name = QFileInfo(path).completeBaseName();
        static const QRegularExpression kv(QStringLiteral("\"([^\"]*)\"\\s+\"([^\"]*)\""));
        auto it = kv.globalMatch(text);
        while (it.hasNext()) {
            auto m = it.next();
            const QString k = m.captured(1), v = m.captured(2);
            if (k == QStringLiteral("name") && !v.isEmpty()) p.name = v;
            else if (k == QStringLiteral("base_path")) p.basePath = v;
            else if (k == QStringLiteral("texture_pool")) p.texturePool = v;
            else if (k == QStringLiteral("model_materials") && !v.isEmpty()) p.modelMaterials = v;
        }
        if (p.texturePool.isEmpty()) p.texturePool = QStringLiteral("materials/") + p.name;
        *this = p;
        return true;
    }

    /// Create the folder layout (existing folders are left alone).
    bool createFolders(QString *err) const {
        QDir d;
        for (const QString &sub : {texturesDir(), originalsDir(), modelsDir(), addonDir() + QStringLiteral("/models"),
                                   addonDir() + QStringLiteral("/materials"), buildDir()}) {
            if (!d.mkpath(sub)) {
                if (err) *err = QStringLiteral("Couldn't create %1").arg(sub);
                return false;
            }
        }
        return true;
    }
};

/// Find the project a model file belongs to: a .bonkpj in its folder or up to
/// three folders above it.
QString findProjectFor(const QString &modelFile) {
    QDir d = QFileInfo(modelFile).absoluteDir();
    for (int up = 0; up < 4; ++up) {
        const QStringList pj = d.entryList({QStringLiteral("*.bonkpj")}, QDir::Files);
        if (!pj.isEmpty()) return d.absoluteFilePath(pj.first());
        if (!d.cdUp()) break;
    }
    return QString();
}


QStringList recentProjects() {
    QStringList out;
    for (const QString &p : QSettings().value("projects/recent").toStringList())
        if (QFileInfo::exists(p)) out << p;
    return out;
}

void addRecentProject(const QString &path) {
    QStringList r = QSettings().value("projects/recent").toStringList();
    r.removeAll(path);
    r.prepend(path);
    while (r.size() > 8) r.removeLast();
    QSettings().setValue("projects/recent", r);
}

/// Recently opened or saved models (missing files dropped), newest first.
QStringList recentModels() {
    QStringList out;
    for (const QString &p : QSettings().value("models/recent").toStringList())
        if (QFileInfo::exists(p)) out << p;
    return out;
}

void addRecentModel(const QString &path) {
    QStringList r = QSettings().value("models/recent").toStringList();
    r.removeAll(path);
    r.prepend(path);
    while (r.size() > 10) r.removeLast();
    QSettings().setValue("models/recent", r);
}

/// "house_1 (housepack)": the model and the project it belongs to.
QString modelLabel(const QString &path) {
    const QString pj = findProjectFor(path);
    QString name;
    if (!pj.isEmpty()) {
        Project p;
        QString e;
        name = p.load(pj, &e) ? p.name : QFileInfo(pj).completeBaseName();
    }
    return QStringLiteral("%1 (%2)").arg(QFileInfo(path).completeBaseName(), name.isEmpty() ? QStringLiteral("no project") : name);
}

QString defaultProjectsDir() {
    QString d = QSettings().value("projects/location").toString();
    return d.isEmpty() ? QDir::homePath() + QStringLiteral("/Bonk Projects") : d;
}

QLabel *hintLabel(const QString &html) {
    auto *l = new QLabel(html);
    l->setWordWrap(true);
    l->setFont(uiScaled(l->font(), 0.9));
    QPalette pal = l->palette();
    pal.setColor(QPalette::WindowText, pal.color(QPalette::PlaceholderText));
    l->setPalette(pal);
    return l;
}

// ------------------------------------------------------------------ new project dialog

/// New Project (or, with an existing project, Project Settings): name,
/// location and the game paths, with a live preview of the folders.
class ProjectDialog : public QDialog {
public:
    Project result;

    ProjectDialog(QWidget *parent, const Project *existing = nullptr) : QDialog(parent), editing(existing != nullptr) {
        setWindowTitle(editing ? QStringLiteral("Project Settings") : QStringLiteral("New Project"));
        auto *v = new QVBoxLayout(this);
        auto *form = new QFormLayout;
        name = new QLineEdit;
        name->setPlaceholderText(QStringLiteral("Name of your project, e.g. My Model, My Pack"));
        location = new QLineEdit(defaultProjectsDir());
        auto *browse = new QPushButton(QStringLiteral("Browse…"));
        auto *locRow = new QHBoxLayout;
        locRow->addWidget(location, 1);
        locRow->addWidget(browse);
        base = new QLineEdit;
        pool = new QLineEdit;
        mats = new QLineEdit(QStringLiteral("materials/models/{model}"));
        base->setToolTip(QStringLiteral("New models go to models/<base path>/<model name>.mdl.\n"
                                        "Each model can change its own path in Model Properties."));
        pool->setToolTip(QStringLiteral("Shared textures: every model's VMTs point at the VTFs in here."));
        mats->setToolTip(QStringLiteral("Where each model's VMTs go. {model} is the model's path."));
        form->addRow(QStringLiteral("Project name"), name);
        form->addRow(QStringLiteral("Location"), locRow);
        form->addRow(QStringLiteral("Model base path"), base);
        form->addRow(QStringLiteral("Shared texture pool"), pool);
        form->addRow(QStringLiteral("Model materials"), mats);
        v->addLayout(form);
        preview = new QLabel;
        preview->setTextFormat(Qt::PlainText);
        QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        preview->setFont(mono);
        preview->setFrameShape(QFrame::StyledPanel);
        preview->setMargin(8);
        preview->setTextInteractionFlags(Qt::TextSelectableByMouse);
        preview->setMinimumHeight(QFontMetrics(mono).lineSpacing() * 9 + 20);
        preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->addWidget(preview);
        warn = new QLabel;
        warn->setWordWrap(true);
        warn->setStyleSheet(QStringLiteral("color:#e0823d"));
        v->addWidget(warn);
        v->addWidget(hintLabel(QStringLiteral("Drop PNG or JPG files into <b>assets/Textures</b> (subfolders become groups). "
                                              "The <b>addon</b> folder is what gets uploaded to the Workshop; the hidden "
                                              "<b>.build</b> folder is scratch space for the compiler.")));
        buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        buttons->button(QDialogButtonBox::Ok)->setText(editing ? QStringLiteral("Save") : QStringLiteral("Create Project"));
        v->addWidget(buttons);

        if (editing) {
            result = *existing;
            name->setText(existing->name);
            name->setEnabled(false);
            location->setText(QFileInfo(existing->dir()).absolutePath());
            location->setEnabled(false);
            browse->setEnabled(false);
            base->setText(existing->basePath);
            pool->setText(existing->texturePool);
            mats->setText(existing->modelMaterials);
            baseEdited = poolEdited = true;
        }

        QObject::connect(name, &QLineEdit::textChanged, this, [this] {
            QString n = cleanProjectName(name->text());
            if (!baseEdited) base->setText(n);
            if (!poolEdited) pool->setText(n.isEmpty() ? QString() : QStringLiteral("materials/") + n);
            update_();
        });
        QObject::connect(base, &QLineEdit::textEdited, this, [this] { baseEdited = true; update_(); });
        QObject::connect(pool, &QLineEdit::textEdited, this, [this] { poolEdited = true; update_(); });
        QObject::connect(mats, &QLineEdit::textEdited, this, [this] { update_(); });
        QObject::connect(location, &QLineEdit::textChanged, this, [this] { update_(); });
        QObject::connect(browse, &QPushButton::clicked, this, [this] {
            QDir().mkpath(location->text());
            QString d = QFileDialog::getExistingDirectory(this, QStringLiteral("Where should the project folder go?"), location->text());
            if (!d.isEmpty()) location->setText(d);
        });
        QObject::connect(buttons, &QDialogButtonBox::accepted, this, [this] { finish(); });
        QObject::connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        update_();
        resize(560, sizeHint().height());
    }

private:
    bool editing;
    bool baseEdited = false, poolEdited = false;
    QLineEdit *name, *location, *base, *pool, *mats;
    QLabel *preview, *warn;
    QDialogButtonBox *buttons;

    Project gather() const {
        Project p = editing ? result : Project();
        if (!editing) {
            p.name = cleanProjectName(name->text());
            QString dir = QDir(location->text().trimmed()).absoluteFilePath(p.name);
            p.file = dir + QLatin1Char('/') + p.name + QStringLiteral(".bonkpj");
        }
        p.basePath = cleanModelPath(base->text());
        p.texturePool = cleanGamePath(pool->text());
        QString m = mats->text().trimmed();
        m.replace(QStringLiteral("{model}"), QStringLiteral("__model__"));
        m = cleanGamePath(m);
        m.replace(QStringLiteral("__model__"), QStringLiteral("{model}"));
        if (!m.contains(QStringLiteral("{model}"))) m += QStringLiteral("/{model}");
        p.modelMaterials = m;
        return p;
    }

    void update_() {
        Project p = gather();
        QString issues;
        if (p.name.isEmpty()) issues += QStringLiteral("Give the project a name. ");
        if (!editing && !p.name.isEmpty() && QFileInfo::exists(p.dir()) && !QDir(p.dir()).isEmpty())
            issues += QStringLiteral("%1 already exists and isn't empty. ").arg(tildePath(p.dir()));
        if (!p.texturePool.startsWith(QStringLiteral("materials/")))
            issues += QStringLiteral("The texture pool should start with materials/. ");
        if (!p.modelMaterials.startsWith(QStringLiteral("materials/")))
            issues += QStringLiteral("Model materials should start with materials/. ");
        if (name->text().trimmed() != p.name && !name->text().trimmed().isEmpty() && !editing)
            issues += QStringLiteral("The folder will be called \"%1\" (lowercase, no spaces). ").arg(p.name);
        warn->setText(issues.trimmed());
        warn->setVisible(!issues.isEmpty());
        buttons->button(QDialogButtonBox::Ok)->setEnabled(!p.name.isEmpty() && (editing || !QFileInfo::exists(p.file)));

        const QString n = p.name.isEmpty() ? QStringLiteral("<name>") : p.name;
        const QString ex = p.defaultModelPath(QStringLiteral("house_1"));
        QString t;
        t += tildePath(p.name.isEmpty() ? location->text() + QStringLiteral("/<name>") : p.dir()) + QStringLiteral("/\n");
        t += QStringLiteral("├── %1.bonkpj\n").arg(n);
        t += QStringLiteral("├── assets/Textures/         your PNG / JPG files\n");
        t += QStringLiteral("├── Model Projects/          .bpmdl models\n");
        t += QStringLiteral("├── .build/                  compiler scratch (hidden)\n");
        t += QStringLiteral("└── addon/%1/\n").arg(n);
        t += QStringLiteral("    ├── models/%1.mdl\n").arg(ex);
        t += QStringLiteral("    ├── %1/   shared VTFs\n").arg(p.texturePool);
        t += QStringLiteral("    └── %1/   VMTs").arg(p.materialsFor(ex));
        preview->setText(t);
    }

    void finish() {
        Project p = gather();
        QString err;
        if (!editing) {
            QDir().mkpath(p.dir());
            QSettings().setValue("projects/location", QFileInfo(p.dir()).absolutePath());
        }
        if (!p.createFolders(&err) || !p.save(&err)) {
            QMessageBox::critical(this, windowTitle(), err);
            return;
        }
        result = p;
        accept();
    }
};

// ------------------------------------------------------------------ start screen

/// Shown when Bonk starts without a file: New Project, Open Project, recents.
class StartScreen : public QDialog {
public:
    enum Choice { None, NewProject, OpenProject, OpenRecent, OpenModel };
    Choice choice = None;
    QString recentPath;

    explicit StartScreen(QWidget *parent) : QDialog(parent) {
        setWindowTitle(QString::fromUtf8(kAppName));
        auto *h = new QHBoxLayout(this);
        h->setContentsMargins(24, 24, 24, 18);
        h->setSpacing(24);

        auto *left = new QVBoxLayout;
        auto *logo = new QLabel;
        QIcon ic = QApplication::windowIcon();
        if (!ic.isNull()) logo->setPixmap(ic.pixmap(QSize(112, 112), devicePixelRatioF()));
        logo->setAlignment(Qt::AlignHCenter);
        left->addWidget(logo);
        auto *title = new QLabel(QStringLiteral("<span style='font-size:17pt; font-weight:bold'>Bonk!</span><br>"
                                                "<span style='font-size:11pt'>Model Prop-Inator!</span><br>"
                                                "<span style='font-size:11pt; font-weight:bold'>T&amp;C Edition</span>"));
        title->setAlignment(Qt::AlignHCenter);
        left->addWidget(title);
        auto *ver = hintLabel(QStringLiteral("version %1").arg(QStringLiteral(BONK_VERSION)));
        ver->setAlignment(Qt::AlignHCenter);
        left->addWidget(ver);
        left->addSpacing(14);
        auto *newBtn = new QPushButton(QStringLiteral("New Project…"));
        auto *openBtn = new QPushButton(QStringLiteral("Open Project…"));
        auto *skipBtn = new QPushButton(QStringLiteral("Just Start Modeling"));
        newBtn->setDefault(true);
        for (QPushButton *b : {newBtn, openBtn, skipBtn}) {
            b->setMinimumHeight(34);
            left->addWidget(b);
        }
        skipBtn->setToolTip(QStringLiteral("Model without a project. You can create or open one later from the File menu."));
        left->addStretch(1);
        showAgain = new QCheckBox(QStringLiteral("Show at startup"));
        showAgain->setChecked(QSettings().value("ui/startScreen", true).toBool());
        left->addWidget(showAgain);
        h->addLayout(left);

        auto *right = new QVBoxLayout;
        tabs = new QTabWidget;
        right->addWidget(tabs, 1);
        list = new QListWidget;
        list->setMinimumWidth(330);
        list->setTextElideMode(Qt::ElideMiddle);
        list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        list->setSpacing(2);
        list->setIconSize(QSize(28, 28));
        const QStringList rec = recentProjects();
        for (const QString &p : rec) {
            Project pj;
            QString e;
            QString nm = pj.load(p, &e) ? pj.name : QFileInfo(p).completeBaseName();
            int models = QDir(QFileInfo(p).absolutePath() + QStringLiteral("/Model Projects"))
                             .entryList({QStringLiteral("*.bpmdl")}, QDir::Files).size();
            auto *it = new QListWidgetItem(QStringLiteral("%1\n%2 · %3 model%4").arg(nm, tildePath(QFileInfo(p).absolutePath()))
                                               .arg(models).arg(models == 1 ? QString() : QStringLiteral("s")));
            it->setData(Qt::UserRole, p);
            it->setIcon(QApplication::style()->standardIcon(QStyle::SP_DirIcon));
            list->addItem(it);
        }
        if (rec.isEmpty()) {
            auto *it = new QListWidgetItem(QStringLiteral("No projects yet.\nStart one with New Project."));
            it->setFlags(Qt::NoItemFlags);
            list->addItem(it);
        } else {
            list->setCurrentRow(0);
        }
        tabs->addTab(list, QStringLiteral("Recent projects"));
        models = new QListWidget;
        models->setTextElideMode(Qt::ElideMiddle);
        models->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        models->setSpacing(2);
        models->setIconSize(QSize(28, 28));
        const QStringList mrec = recentModels();
        for (const QString &m : mrec) {
            auto *it = new QListWidgetItem(QStringLiteral("%1\n%2 · %3").arg(modelLabel(m), tildePath(QFileInfo(m).absolutePath()),
                                                                          QLocale().toString(QFileInfo(m).lastModified(), QLocale::ShortFormat)));
            it->setData(Qt::UserRole, m);
            it->setIcon(QApplication::style()->standardIcon(QStyle::SP_FileIcon));
            models->addItem(it);
        }
        if (mrec.isEmpty()) {
            auto *it = new QListWidgetItem(QStringLiteral("No models yet.\nModels you open or save show up here."));
            it->setFlags(Qt::NoItemFlags);
            models->addItem(it);
        } else {
            models->setCurrentRow(0);
        }
        tabs->addTab(models, QStringLiteral("Recent models"));
        tabs->setCurrentIndex(std::clamp(QSettings().value("ui/startTab", 0).toInt(), 0, 1));
        auto *openRecent = new QPushButton(QStringLiteral("Open"));
        auto syncOpen = [this, openRecent, rec, mrec] { openRecent->setEnabled(tabs->currentIndex() == 0 ? !rec.isEmpty() : !mrec.isEmpty()); };
        syncOpen();
        QObject::connect(tabs, &QTabWidget::currentChanged, this, [syncOpen](int i) {
            QSettings().setValue("ui/startTab", i);
            syncOpen();
        });
        auto *row = new QHBoxLayout;
        row->addStretch(1);
        row->addWidget(openRecent);
        right->addLayout(row);
        h->addLayout(right, 1);

        auto pick = [this](Choice c) {
            choice = c;
            QSettings().setValue("ui/startScreen", showAgain->isChecked());
            accept();
        };
        QObject::connect(newBtn, &QPushButton::clicked, this, [pick] { pick(NewProject); });
        QObject::connect(openBtn, &QPushButton::clicked, this, [pick] { pick(OpenProject); });
        QObject::connect(skipBtn, &QPushButton::clicked, this, [pick] { pick(None); });
        auto openSel = [this, pick] {
            const bool m = tabs->currentIndex() == 1;
            QListWidgetItem *it = (m ? models : list)->currentItem();
            if (!it || it->data(Qt::UserRole).toString().isEmpty()) return;
            recentPath = it->data(Qt::UserRole).toString();
            pick(m ? OpenModel : OpenRecent);
        };
        QObject::connect(openRecent, &QPushButton::clicked, this, openSel);
        QObject::connect(list, &QListWidget::itemDoubleClicked, this, openSel);
        QObject::connect(models, &QListWidget::itemDoubleClicked, this, openSel);
        resize(640, 400);
    }

    void done(int r) override {
        QSettings().setValue("ui/startScreen", showAgain->isChecked());
        QDialog::done(r);
    }

private:
    QTabWidget *tabs;
    QListWidget *list, *models;
    QCheckBox *showAgain;
};

// ------------------------------------------------------------------ model properties

/// The model's game path, stored in the .bpmdl itself.
/// The model's Towns & Cities piece settings, as Rust keeps them (k=v;k=v, percent-encoded).
struct PieceSettings {
    QString name, id, cat = QStringLiteral("misc"), room, tip, place = QStringLiteral("floor"), prop = QStringLiteral("wood");
    bool top = false, squares = true, cities = false, grid = false;
    int order = 0;

    static PieceSettings current() {
        PieceSettings p;
        for (const QString &item : QString::fromUtf8(bonk_tc_piece()).split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
            const QString k = item.section(QLatin1Char('='), 0, 0);
            const QString v = QUrl::fromPercentEncoding(item.section(QLatin1Char('='), 1).toUtf8());
            if (k == QStringLiteral("name")) p.name = v;
            else if (k == QStringLiteral("id")) p.id = v;
            else if (k == QStringLiteral("cat")) p.cat = v;
            else if (k == QStringLiteral("room")) p.room = v;
            else if (k == QStringLiteral("cities")) p.cities = v == QStringLiteral("1");
            else if (k == QStringLiteral("tip")) p.tip = v;
            else if (k == QStringLiteral("place")) p.place = v;
            else if (k == QStringLiteral("prop")) p.prop = v;
            else if (k == QStringLiteral("top")) p.top = v == QStringLiteral("1");
            else if (k == QStringLiteral("squares")) p.squares = v == QStringLiteral("1");
            else if (k == QStringLiteral("grid")) p.grid = v == QStringLiteral("1");
            else if (k == QStringLiteral("order")) p.order = v.toInt();
        }
        return p;
    }
    void apply() const {
        QStringList kv;
        auto add = [&](const char *k, const QString &v) {
            kv << QString::fromLatin1(k) + QLatin1Char('=') + QString::fromLatin1(QUrl::toPercentEncoding(v));
        };
        add("name", name);
        add("id", id);
        add("cat", cat);
        add("cities", cities ? QStringLiteral("1") : QStringLiteral("0"));
        add("room", room);
        add("tip", tip);
        add("place", place);
        add("top", top ? QStringLiteral("1") : QStringLiteral("0"));
        add("squares", squares ? QStringLiteral("1") : QStringLiteral("0"));
        add("grid", grid ? QStringLiteral("1") : QStringLiteral("0"));
        add("prop", prop);
        add("order", QString::number(order));
        const QByteArray b = kv.join(QLatin1Char(';')).toUtf8();
        bonk_set_tc_piece(b.constData());
    }
};

/// Lower-case letters, digits and _ (as Rust's sthc::slug).
QString tcSlug(const QString &in) {
    QString o;
    for (QChar c : in.trimmed().toLower()) {
        if ((c >= QLatin1Char('a') && c <= QLatin1Char('z')) || (c >= QLatin1Char('0') && c <= QLatin1Char('9'))) o += c;
        else if (!o.endsWith(QLatin1Char('_'))) o += QLatin1Char('_');
    }
    while (o.startsWith(QLatin1Char('_'))) o.remove(0, 1);
    while (o.endsWith(QLatin1Char('_'))) o.chop(1);
    return o;
}

/// "id\tname" pairs of one kind from bonk_tc_choices ("cat", "prop", "finish").
QList<QPair<QString, QString>> tcChoices(const QString &kind) {
    QList<QPair<QString, QString>> o;
    for (const QString &l : QString::fromUtf8(bonk_tc_choices()).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
        const QStringList f = l.split(QLatin1Char('\t'));
        if (f.value(0) == kind) o << qMakePair(f.value(1), f.value(2, f.value(1)));
    }
    return o;
}

/// A colour as Towns & Cities draws it with a finish: the tint over that
/// material's look (grain, weave, shine), in a cream sticker border.
QPixmap finishSwatch(const QColor &c, const QString &fin, QSize sz, qreal dpr = 1.0, int border = 3) {
    QPixmap pm(sz * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF r(border / 2.0, border / 2.0, sz.width() - border, sz.height() - border);
    const qreal rad = std::min(6.0, sz.height() / 5.0);
    QPainterPath clip;
    clip.addRoundedRect(r, rad, rad);
    p.save();
    p.setClipPath(clip);
    const qreal w = r.width(), h = r.height();
    auto lin = [&](qreal ang, std::initializer_list<std::pair<qreal, QColor>> stops) {
        const qreal a = qDegreesToRadians(ang), cx = r.center().x(), cy = r.center().y();
        const qreal len = std::abs(w * std::sin(a)) + std::abs(h * std::cos(a));
        QLinearGradient g(cx - std::sin(a) * len / 2, cy + std::cos(a) * len / 2, cx + std::sin(a) * len / 2, cy - std::cos(a) * len / 2);
        for (const auto &s : stops) g.setColorAt(s.first, s.second);
        p.fillRect(r, g);
    };
    auto checker = [&](int cell) {
        for (int y = 0; y * cell < h + cell; ++y)
            for (int x = 0; x * cell < w + cell; ++x)
                p.fillRect(QRectF(r.left() + x * cell, r.top() + y * cell, cell, cell), (x + y) % 2 ? QColor(0x99, 0x99, 0x99) : QColor(0xdd, 0xdd, 0xdd));
    };
    auto stripes = [&](qreal ang, qreal step, qreal thick, const QColor &col) {
        p.save();
        p.translate(r.center());
        p.rotate(ang);
        const qreal d = std::hypot(w, h);
        for (qreal x = -d; x < d; x += step) p.fillRect(QRectF(x, -d, thick, 2 * d), col);
        p.restore();
    };
    const QColor clear(0, 0, 0, 0);
    if (fin == QStringLiteral("glass") || fin == QStringLiteral("clearglass")) {
        checker(std::max(4, int(h / 6)));
        QColor t = c;
        t.setAlphaF(fin == QStringLiteral("glass") ? 0.7 : 0.25);
        p.fillRect(r, t);
        lin(125, {{0.30, clear}, {0.38, QColor(255, 255, 255, fin == QStringLiteral("glass") ? 120 : 150)}, {0.46, clear}});
    } else if (fin == QStringLiteral("mirror")) {
        lin(135, {{0, QColor(255, 255, 255)}, {0.3, QColor(0xc9, 0xd3, 0xdc)}, {0.55, QColor(0x7d, 0x8a, 0x96)}, {0.8, QColor(0xe6, 0xed, 0xf2)}, {1, QColor(0x9a, 0xa6, 0xb2)}});
        QColor t = c;
        t.setAlphaF(0.25);
        p.fillRect(r, t);
    } else if (fin == QStringLiteral("plant")) {
        p.fillRect(r, QColor(0x2a, 0x3a, 0x20));
        p.save();
        p.translate(r.center());
        p.rotate(30);
        const qreal lh = h * 0.8, lw = lh * 0.42;
        QPainterPath leaf;
        leaf.moveTo(0, -lh / 2);
        leaf.quadTo(lw, 0, 0, lh / 2);
        leaf.quadTo(-lw, 0, 0, -lh / 2);
        p.fillPath(leaf, c);
        p.setPen(QPen(c.darker(140), 1.2));
        p.drawLine(QPointF(0, -lh / 2 + 2), QPointF(0, lh / 2 - 2));
        p.restore();
    } else {
        p.fillRect(r, c);
        if (fin == QStringLiteral("metal")) {
            lin(115, {{0, QColor(0, 0, 0, 85)}, {0.28, QColor(255, 255, 255, 100)}, {0.34, clear}, {0.6, QColor(0, 0, 0, 50)}, {0.78, QColor(255, 255, 255, 68)}, {1, QColor(0, 0, 0, 68)}});
        } else if (fin == QStringLiteral("wood")) {
            p.fillRect(r, QColor(0xc9, 0x8a, 0x4a, 100));
            stripes(10, 11, 2, QColor(0x5a, 0x3a, 0x1a, 60));
            stripes(10, 11, 1, QColor(255, 255, 255, 24));
        } else if (fin == QStringLiteral("walnut")) {
            p.fillRect(r, QColor(0x3a, 0x20, 0x10, 100));
            stripes(7, 10, 3, QColor(0x2a, 0x14, 0x08, 70));
        } else if (fin == QStringLiteral("fabric")) {
            stripes(45, 3, 1, QColor(0, 0, 0, 34));
            stripes(-45, 3, 1, QColor(255, 255, 255, 17));
        } else if (fin == QStringLiteral("leather")) {
            QRadialGradient g(r.left() + w * 0.3, r.top() + h * 0.25, std::max(w, h) * 0.45);
            g.setColorAt(0, QColor(255, 255, 255, 68));
            g.setColorAt(1, clear);
            p.fillRect(r, g);
            for (qreal y = r.top() + 2; y < r.bottom(); y += 5)
                for (qreal x = r.left() + 2; x < r.right(); x += 5) p.fillRect(QRectF(x, y, 1.2, 1.2), QColor(0, 0, 0, 40));
        } else if (fin == QStringLiteral("ceramic")) {
            QRadialGradient g(r.left() + w * 0.28, r.top() + h * 0.22, std::max(w, h) * 0.4);
            g.setColorAt(0, QColor(255, 255, 255, 204));
            g.setColorAt(0.2, QColor(255, 255, 255, 204));
            g.setColorAt(0.4, QColor(255, 255, 255, 50));
            g.setColorAt(1, clear);
            p.fillRect(r, g);
            lin(180, {{0.6, clear}, {1, QColor(0, 0, 0, 34)}});
        } else { // paint: satin
            lin(160, {{0, QColor(255, 255, 255, 34)}, {0.4, clear}, {1, QColor(0, 0, 0, 34)}});
        }
    }
    p.restore();
    p.setPen(QPen(QColor(0xf4, 0xf1, 0xea), border));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r, rad, rad);
    return pm;
}

/// Double-click a colour: the finish it's drawn with in Towns & Cities, as
/// cards that show the colour with each finish, plus its colour and whether
/// the finish is just this model's. Colours get no VTF or VMT.
class ColorFinishDialog : public QDialog {
public:
    QColor colour, original;
    QString finish;
    bool selectFaces = false;

    ColorFinishDialog(QWidget *parent, const QColor &c, const QString &fin, bool modelOnly, int faces)
        : QDialog(parent), colour(c), original(c), finish(fin.isEmpty() ? QStringLiteral("paint") : fin) {
        setWindowTitle(QStringLiteral("Color %1").arg(c.name().mid(1)));
        setObjectName(QStringLiteral("colorFinish"));
        setStyleSheet(QStringLiteral(
            "QToolButton#finCard{border:2px solid transparent;border-radius:8px;padding:6px 4px 4px 4px;background:transparent;color:%1}"
            "QToolButton#finCard:hover{background:%2}"
            "QToolButton#finCard:checked{border-color:%3;background:%4}"
            "QPushButton#seg{border:1px solid %5;padding:6px 14px;background:%6;color:%1;border-radius:0}"
            "QPushButton#seg:checked{background:%3;color:%7;border-color:%3;font-weight:bold}"
            "QPushButton#seg[first=\"true\"]{border-top-left-radius:5px;border-bottom-left-radius:5px}"
            "QPushButton#seg[first=\"false\"]{border-top-right-radius:5px;border-bottom-right-radius:5px;border-left:none}")
                          .arg(tc::Text.name(), tc::Button.name(), tc::Amber.name(), tc::Hover.name(), tc::Edge.name(), tc::Panel.name(),
                               tc::AmberInk.name()));
        auto *v = new QVBoxLayout(this);
        v->setSpacing(10);

        // --- the colour: a big swatch, its hex (type one), Change color…
        auto *top = new QHBoxLayout;
        top->setSpacing(12);
        big = new QLabel;
        big->setFixedSize(68, 68);
        top->addWidget(big);
        auto *tv = new QVBoxLayout;
        tv->setSpacing(6);
        auto *row = new QHBoxLayout;
        hex = new QLineEdit(c.name().toUpper());
        hex->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("#?[0-9A-Fa-f]{0,6}")), hex));
        hex->setToolTip(QStringLiteral("Type a color as #RRGGBB"));
        row->addWidget(hex, 1);
        auto *change = new QPushButton(QStringLiteral("Change color…"));
        row->addWidget(change);
        tv->addLayout(row);
        auto *used = hintLabel(faces > 0 ? QStringLiteral("Used on %1 face%2 of this model · <a href=\"sel\" style=\"color:%3\">select them</a>")
                                                .arg(faces).arg(faces == 1 ? QString() : QStringLiteral("s"), tc::Mint.name())
                                          : QStringLiteral("Not used in this model yet"));
        used->setTextFormat(Qt::RichText);
        QObject::connect(used, &QLabel::linkActivated, this, [this] { selectFaces = true; reject(); });
        tv->addWidget(used);
        top->addLayout(tv, 1);
        v->addLayout(top);

        // --- the finish cards
        v->addWidget(hintLabel(QStringLiteral("Finish: how Towns & Cities draws this color")));
        auto *grid = new QGridLayout;
        grid->setSpacing(6);
        group = new QButtonGroup(this);
        group->setExclusive(true);
        static const QHash<QString, QString> shortName{{QStringLiteral("paint"), QStringLiteral("Paint")}, {QStringLiteral("wood"), QStringLiteral("Oak")},
                                                       {QStringLiteral("walnut"), QStringLiteral("Walnut")}, {QStringLiteral("clearglass"), QStringLiteral("Clear glass")}};
        int i = 0;
        for (const auto &f : tcChoices(QStringLiteral("finish"))) {
            auto *b = new QToolButton;
            b->setObjectName(QStringLiteral("finCard"));
            b->setCheckable(true);
            b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
            b->setText(shortName.value(f.first, f.second));
            b->setToolTip(f.second);
            b->setProperty("finish", f.first);
            b->setIconSize(QSize(112, 54));
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            b->setChecked(f.first == finish);
            group->addButton(b);
            cards << b;
            grid->addWidget(b, i / 4, i % 4);
            ++i;
        }
        QObject::connect(group, &QButtonGroup::buttonClicked, this, [this](QAbstractButton *b) {
            finish = b->property("finish").toString();
            refresh();
        });
        v->addLayout(grid);

        // --- every model, or only this one
        auto *ap = new QHBoxLayout;
        ap->setSpacing(0);
        ap->addWidget(hintLabel(QStringLiteral("Applies to")));
        ap->addSpacing(10);
        every = new QPushButton(QStringLiteral("Every model"));
        only = new QPushButton(QStringLiteral("Only this model"));
        for (QPushButton *b : {every, only}) {
            b->setObjectName(QStringLiteral("seg"));
            b->setCheckable(true);
            b->setAutoDefault(false);
            ap->addWidget(b);
        }
        every->setProperty("first", true);
        only->setProperty("first", false);
        auto *seg = new QButtonGroup(this);
        seg->addButton(every);
        seg->addButton(only);
        (modelOnly ? only : every)->setChecked(true);
        ap->addStretch(1);
        v->addLayout(ap);
        note = hintLabel(QString());
        v->addWidget(note);
        QObject::connect(seg, &QButtonGroup::buttonClicked, this, [this] { refresh(); });

        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        QObject::connect(bb, &QDialogButtonBox::accepted, this, &QDialog::accept);
        QObject::connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
        v->addWidget(bb);

        QObject::connect(change, &QPushButton::clicked, this, [this] {
            const QColor n = QColorDialog::getColor(colour, this, QStringLiteral("Change color"));
            if (!n.isValid()) return;
            colour = n;
            hex->setText(n.name().toUpper());
            refresh();
        });
        QObject::connect(hex, &QLineEdit::textEdited, this, [this](const QString &t) {
            QString s = t.trimmed();
            if (!s.startsWith(QLatin1Char('#'))) s.prepend(QLatin1Char('#'));
            if (s.size() == 7 && QColor::isValidColorName(s)) {
                colour = QColor(s);
                refresh();
            }
        });
        setMinimumWidth(520);
        refresh();
    }
    bool modelOnly() const { return only->isChecked(); }

private:
    QLabel *big = nullptr, *note = nullptr;
    QLineEdit *hex = nullptr;
    QButtonGroup *group = nullptr;
    QList<QToolButton *> cards;
    QPushButton *every = nullptr, *only = nullptr;

    void refresh() {
        const qreal dpr = devicePixelRatioF();
        big->setPixmap(finishSwatch(colour, finish, big->size(), dpr, 3));
        for (QToolButton *b : cards) b->setIcon(QIcon(finishSwatch(colour, b->property("finish").toString(), b->iconSize(), dpr, 3)));
        setWindowTitle(QStringLiteral("Color %1").arg(colour.name().mid(1)));
        QString t;
        if (colour.rgb() != original.rgb()) t = QStringLiteral("The new color goes on this model's faces that use %1. ").arg(original.name().mid(1));
        t += only->isChecked() ? QStringLiteral("This finish is kept with this model only. ") : QStringLiteral("Every model using this color gets this finish. ");
        t += QStringLiteral("No VTF or VMT: Towns & Cities tints its own material.");
        note->setText(t);
    }
};

/// File → Piece Properties: how the model shows up in Towns & Cities' Furnish.
/// Laid out for people, not file paths: a live catalogue card on the left,
/// the choices that matter on the right, the ids and files under Advanced.
class ModelPropertiesDialog : public QDialog {
public:
    ModelPropertiesDialog(QWidget *parent, const Project &project, const QString &fileStem, const QImage &icon = QImage())
        : QDialog(parent), pj(project), stem(fileStem) {
        setWindowTitle(QStringLiteral("Piece Properties"));
        const PieceSettings cur = PieceSettings::current();
        float sz[3] = {0, 0, 0};
        hasSize = bonk_tc_size(sz) == 0;
        size = QVector3D(sz[0], sz[1], sz[2]);

        auto *outer = new QVBoxLayout(this);
        auto *cols = new QHBoxLayout;
        cols->setSpacing(18);
        outer->addLayout(cols);

        // --- left: the catalogue card, as Furnish will show it
        auto *card = new QFrame;
        card->setObjectName(QStringLiteral("pieceCard"));
        card->setFrameShape(QFrame::StyledPanel);
        card->setFixedWidth(196);
        auto *cv = new QVBoxLayout(card);
        cv->setContentsMargins(12, 12, 12, 12);
        cv->setSpacing(6);
        cardTitle = hintLabel(QStringLiteral("In the Furnish catalogue"));
        cardTitle->setAlignment(Qt::AlignHCenter);
        cv->addWidget(cardTitle);
        auto *iconLbl = new QLabel;
        iconLbl->setFixedSize(160, 160);
        iconLbl->setAlignment(Qt::AlignCenter);
        iconLbl->setStyleSheet(QStringLiteral("background: rgba(127,127,127,0.12); border-radius: 8px;"));
        if (!icon.isNull()) iconLbl->setPixmap(QPixmap::fromImage(icon).scaled(144, 144, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        else {
            iconLbl->setText(QStringLiteral("Draw something\nto see its icon"));
            iconLbl->setEnabled(false);
        }
        cv->addWidget(iconLbl, 0, Qt::AlignHCenter);
        cardName = new QLabel;
        cardName->setAlignment(Qt::AlignHCenter);
        cardName->setWordWrap(true);
        QFont bf = cardName->font();
        bf.setBold(true);
        bf.setPointSizeF(bf.pointSizeF() * 1.15);
        cardName->setFont(bf);
        cv->addWidget(cardName);
        cardName->setTextFormat(Qt::RichText);
        cardWhere = hintLabel(QString());
        cardWhere->setTextFormat(Qt::RichText);
        cardWhere->setAlignment(Qt::AlignHCenter);
        cardWhere->setWordWrap(true);
        cv->addWidget(cardWhere);
        cardTip = new QLabel;
        cardTip->setTextFormat(Qt::RichText);
        cardTip->setWordWrap(true);
        cardTip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        cv->addWidget(cardTip);
        cv->addStretch(1);
        cols->addWidget(card);

        // --- right: the choices
        auto *right = new QVBoxLayout;
        right->setSpacing(6);
        cols->addLayout(right, 1);
        auto heading = [&](const QString &t) {
            auto *l = new QLabel(t);
            QFont f = l->font();
            f.setBold(true);
            l->setFont(f);
            l->setContentsMargins(0, 8, 0, 0);
            right->addWidget(l);
        };

        heading(QStringLiteral("What is it called?"));
        name = new QLineEdit(cur.name);
        name->setPlaceholderText(prettyStem());
        name->setClearButtonEnabled(true);
        right->addWidget(name);

        heading(QStringLiteral("Where is it listed?"));
        auto *tabRow = new QHBoxLayout;
        tabRow->setSpacing(14);
        tabFurnish = new QRadioButton(QStringLiteral("Furnish (furniture for homes)"));
        tabCities = new QRadioButton(QStringLiteral("Build → Cities (buildings, shops, city pieces)"));
        (cur.cities ? tabCities : tabFurnish)->setChecked(true);
        tabRow->addWidget(tabFurnish);
        tabRow->addWidget(tabCities);
        tabRow->addStretch(1);
        right->addLayout(tabRow);
        auto *roomRow = new QHBoxLayout;
        roomRow->setSpacing(6);
        cat = new QComboBox;
        roomRow->addWidget(cat);
        roomName = new QLineEdit(cur.room);
        roomName->setPlaceholderText(QStringLiteral("Name of the new room, like \"Office Towers\""));
        roomName->setClearButtonEnabled(true);
        roomName->setMaxLength(64);
        roomRow->addWidget(roomName, 1);
        right->addLayout(roomRow);
        fillRooms(cur.room.isEmpty() ? cur.cat : QStringLiteral("__new__"));

        heading(QStringLiteral("Where does it go?"));
        auto *placeRow = new QHBoxLayout;
        placeRow->setSpacing(6);
        placeGroup = new QButtonGroup(this);
        const struct { const char *key, *label; } kPlaces[] = {
            {"floor", "On the floor"}, {"surface", "On a table\nor shelf"}, {"wall", "Against\na wall"}, {"hang", "Hung on\na wall"}};
        for (const auto &pl : kPlaces) {
            auto *b = new QToolButton;
            b->setCheckable(true);
            b->setText(QString::fromUtf8(pl.label));
            b->setIcon(QIcon(placeIcon(QString::fromLatin1(pl.key))));
            b->setIconSize(QSize(56, 40));
            b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            b->setMinimumHeight(92);
            b->setProperty("place", QString::fromLatin1(pl.key));
            placeGroup->addButton(b);
            placeRow->addWidget(b);
            if (cur.place == QString::fromLatin1(pl.key)) b->setChecked(true);
        }
        if (!placeGroup->checkedButton()) placeGroup->buttons().first()->setChecked(true);
        right->addLayout(placeRow);
        placeNote = hintLabel(QString());
        placeNote->setWordWrap(true);
        right->addWidget(placeNote);
        top = new QCheckBox(QStringLiteral("Other pieces can sit on top of it (like a table or a shelf)"));
        top->setChecked(cur.top);
        right->addWidget(top);
        squares = new QCheckBox(QStringLiteral("Snap to the furniture grid"));
        squares->setChecked(cur.squares);
        right->addWidget(squares);
        lotGrid = new QCheckBox(QStringLiteral("Line up with the lot grid (buildings and other big pieces)"));
        lotGrid->setToolTip(QStringLiteral("The origin lands on the game's 64-unit grid, so anything on a 64 line here is on a grid line in the game.\n"
                                           "Off: Towns & Cities centres the piece's outer edges on its furniture grid instead."));
        lotGrid->setChecked(cur.grid);
        right->addWidget(lotGrid);
        squaresNote = hintLabel(QString());
        squaresNote->setContentsMargins(24, 0, 0, 0);
        squaresNote->setWordWrap(true);
        right->addWidget(squaresNote);

        heading(QStringLiteral("What is it made of?"));
        auto *propRow = new QHBoxLayout;
        prop = new QComboBox;
        const QList<QPair<QString, QString>> kProps = {
            {QStringLiteral("wood"), QStringLiteral("Wood")}, {QStringLiteral("metal"), QStringLiteral("Metal")},
            {QStringLiteral("plastic"), QStringLiteral("Plastic")}, {QStringLiteral("ceramic"), QStringLiteral("Ceramic or porcelain")},
            {QStringLiteral("glass"), QStringLiteral("Glass")}, {QStringLiteral("carpet"), QStringLiteral("Fabric or carpet (soft)")},
            {QStringLiteral("concrete"), QStringLiteral("Stone or concrete")}, {QStringLiteral("rubber"), QStringLiteral("Rubber")}};
        for (const auto &pr : kProps) prop->addItem(pr.second, pr.first);
        if (prop->findData(cur.prop) < 0) prop->addItem(cur.prop, cur.prop);
        prop->setCurrentIndex(std::max(0, prop->findData(cur.prop)));
        propRow->addWidget(prop);
        propRow->addWidget(hintLabel(QStringLiteral("for footsteps, bumps and bullet holes")), 1);
        right->addLayout(propRow);

        heading(QStringLiteral("Tooltip"));
        tip = new QPlainTextEdit(cur.tip);
        tip->setPlaceholderText(QStringLiteral("Optional: a sentence players see when they hover it in the catalogue, "
                                               "like \"A sturdy oak bed with a carved headboard.\""));
        tip->setFixedHeight(fontMetrics().lineSpacing() * 3 + 14);
        right->addWidget(tip);

        // --- Advanced: ids, order, files
        auto *advBtn = new QToolButton;
        advBtn->setText(QStringLiteral("Advanced: save id, catalogue order, files"));
        advBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        advBtn->setArrowType(Qt::RightArrow);
        advBtn->setCheckable(true);
        advBtn->setAutoRaise(true);
        right->addSpacing(6);
        right->addWidget(advBtn, 0, Qt::AlignLeft);
        adv = new QWidget;
        auto *av = new QFormLayout(adv);
        av->setContentsMargins(18, 0, 0, 0);
        id = new QLineEdit(cur.id);
        id->setPlaceholderText(tcSlug(fileStem));
        av->addRow(QStringLiteral("Save id"), id);
        idNote = hintLabel(QString());
        idNote->setWordWrap(true);
        av->addRow(QString(), idNote);
        order = new QSpinBox;
        order->setRange(0, 9999);
        order->setSpecialValueText(QStringLiteral("Automatic"));
        order->setValue(cur.order);
        order->setToolTip(QStringLiteral("Lower numbers come first in the room's list. Automatic puts it after the built-in pieces."));
        av->addRow(QStringLiteral("Catalogue order"), order);
        files = new QLabel;
        files->setTextFormat(Qt::RichText);
        files->setTextInteractionFlags(Qt::TextSelectableByMouse);
        files->setWordWrap(true);
        av->addRow(QStringLiteral("Files"), files);
        adv->setVisible(false);
        right->addWidget(adv);
        right->addStretch(1);
        QObject::connect(advBtn, &QToolButton::toggled, this, [this, advBtn](bool on) {
            advBtn->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
            adv->setVisible(on);
            QTimer::singleShot(0, this, [this] { resize(std::max(width(), 720), std::max(height(), sizeHint().height())); });
        });

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
        outer->addWidget(hintLabel(QStringLiteral("Saved with this model. Press F9 (File → Export to Towns & Cities) to put it in the game.")));
        outer->addWidget(buttons);

        for (QLineEdit *e : {name, id}) QObject::connect(e, &QLineEdit::textChanged, this, [this] { update_(); });
        QObject::connect(cat, &QComboBox::currentIndexChanged, this, [this] { update_(); });
        QObject::connect(roomName, &QLineEdit::textChanged, this, [this] { update_(); });
        QObject::connect(tabCities, &QRadioButton::toggled, this, [this](bool on) {
            fillRooms(QString());
            lotGrid->setChecked(on); // city pieces are built on the lot grid
            update_();
        });
        QObject::connect(lotGrid, &QCheckBox::toggled, this, [this] { update_(); });
        QObject::connect(placeGroup, &QButtonGroup::buttonToggled, this, [this] { update_(); });
        QObject::connect(squares, &QCheckBox::toggled, this, [this] { update_(); });
        QObject::connect(tip, &QPlainTextEdit::textChanged, this, [this] { update_(); });
        QObject::connect(buttons, &QDialogButtonBox::accepted, this, [this] {
            PieceSettings p;
            p.name = name->text().trimmed();
            p.id = tcSlug(id->text());
            p.cities = tabCities->isChecked();
            p.cat = cat->currentData().toString();
            if (p.cat == QStringLiteral("__new__")) {
                p.room = roomName->text().trimmed();
                p.cat = tcSlug(p.room);
                if (p.room.isEmpty()) p.cat = p.cities ? QStringLiteral("skyscrapers") : QStringLiteral("misc");
            }
            p.place = placeKey();
            p.top = top->isChecked();
            p.squares = squares->isChecked();
            p.grid = lotGrid->isChecked() && p.place == QStringLiteral("floor");
            p.prop = prop->currentData().toString();
            p.tip = tip->toPlainText().trimmed();
            p.order = order->value();
            p.apply();
            accept();
        });
        QObject::connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        update_();
        setMinimumWidth(720);
        resize(720, sizeHint().height());
    }

private:
    Project pj;
    QString stem;
    bool hasSize = false;
    QVector3D size;
    QLineEdit *name, *id;
    QComboBox *cat, *prop;
    QRadioButton *tabFurnish, *tabCities;
    QLabel *cardTitle;
    QLineEdit *roomName;
    QButtonGroup *placeGroup;
    QCheckBox *top, *squares, *lotGrid;
    QPlainTextEdit *tip;
    QSpinBox *order;
    QWidget *adv;
    QLabel *cardName, *cardWhere, *cardTip, *placeNote, *squaresNote, *idNote, *files;

    /// The rooms of Furnish or the categories of Build → Cities, then "New room…"
    void fillRooms(const QString &want) {
        const bool cities = tabCities->isChecked();
        const QSignalBlocker b(cat);
        cat->clear();
        for (const auto &c : tcChoices(cities ? QStringLiteral("city") : QStringLiteral("cat"))) cat->addItem(c.second, c.first);
        cat->insertSeparator(cat->count());
        cat->addItem(cities ? QStringLiteral("New category…") : QStringLiteral("New room…"), QStringLiteral("__new__"));
        const int at = cat->findData(want);
        cat->setCurrentIndex(at >= 0 ? at : 0);
    }

    QString roomShown() const {
        if (cat->currentData().toString() != QStringLiteral("__new__")) return cat->currentText();
        const QString r = roomName->text().trimmed();
        return r.isEmpty() ? QStringLiteral("(name the new room)") : r;
    }

    QString placeKey() const {
        QAbstractButton *b = placeGroup->checkedButton();
        return b ? b->property("place").toString() : QStringLiteral("floor");
    }

    QString prettyStem() const {
        QString n = stem;
        n.replace(QLatin1Char('_'), QLatin1Char(' '));
        if (!n.isEmpty()) n[0] = n[0].toUpper();
        return n;
    }

    /// A little picture of each placement: the piece (filled) and what holds it.
    QPixmap placeIcon(const QString &k) const {
        const qreal dpr = devicePixelRatioF();
        QPixmap pm(QSize(56, 40) * dpr);
        pm.setDevicePixelRatio(dpr);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        const QColor ink = palette().color(QPalette::WindowText);
        QColor fill = tc::Mint;
        p.setPen(QPen(ink, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(4, 36), QPointF(52, 36)); // the floor
        if (k == QStringLiteral("wall") || k == QStringLiteral("hang")) p.drawLine(QPointF(10, 4), QPointF(10, 36));
        QRectF piece;
        if (k == QStringLiteral("floor")) piece = QRectF(18, 16, 22, 20);
        else if (k == QStringLiteral("wall")) piece = QRectF(11, 14, 20, 22);
        else if (k == QStringLiteral("hang")) piece = QRectF(11, 8, 12, 14);
        else {
            p.drawLine(QPointF(14, 24), QPointF(44, 24)); // a table
            p.drawLine(QPointF(18, 24), QPointF(18, 36));
            p.drawLine(QPointF(40, 24), QPointF(40, 36));
            piece = QRectF(23, 13, 12, 11);
        }
        p.setBrush(fill);
        p.drawRoundedRect(piece, 2, 2);
        return pm;
    }

    void update_() {
        const QString k = placeKey();
        const bool snaps = k == QStringLiteral("floor") || k == QStringLiteral("wall");
        // the catalogue card
        const QString shownName = name->text().trimmed().isEmpty() ? prettyStem() : name->text().trimmed();
        cardName->setText(shownName.toHtmlEscaped());
        roomName->setVisible(cat->currentData().toString() == QStringLiteral("__new__"));
        cardTitle->setText(tabCities->isChecked() ? QStringLiteral("In Build → Cities") : QStringLiteral("In the Furnish catalogue"));
        QString where = tabCities->isChecked() ? QStringLiteral("Build Mode → Cities → %1").arg(roomShown())
                                               : QStringLiteral("Build Mode → Furnish → Towns & Cities → %1").arg(roomShown());
        cardWhere->setText(where.toHtmlEscaped());
        const QString t = tip->toPlainText().trimmed();
        cardTip->setText(t.isEmpty() ? QStringLiteral("<i>No tooltip</i>") : t.toHtmlEscaped());
        cardTip->setEnabled(!t.isEmpty());

        // placement
        if (k == QStringLiteral("floor")) placeNote->setText(QStringLiteral("Stands on the floor, like a bed or a sofa. Its front faces south (down in the top view), where the green arrow points."));
        else if (k == QStringLiteral("surface")) placeNote->setText(QStringLiteral("Sits on tables, counters and shelves, like a lamp or a vase."));
        else if (k == QStringLiteral("wall")) placeNote->setText(QStringLiteral("Stands on the floor with its back (north, up in the top view) flush against a wall, like a dresser."));
        else placeNote->setText(QStringLiteral("Hangs on a wall at any height, like a picture or a clock. Its back (north) goes on the wall."));
        squares->setVisible(snaps);
        lotGrid->setVisible(k == QStringLiteral("floor"));
        const bool onGrid = k == QStringLiteral("floor") && lotGrid->isChecked();
        squares->setEnabled(!onGrid);
        top->setEnabled(k != QStringLiteral("hang"));
        if (onGrid) squaresNote->setText(QStringLiteral("Its origin goes on the game's 64-unit grid and it turns in 90° steps: keep the origin on a 64 line "
                                                        "in Bonk and what's on the grid here is on the grid there."));
        else if (!snaps) squaresNote->setText(QStringLiteral("Small pieces move freely, in 4-unit steps."));
        else if (!squares->isChecked()) squaresNote->setText(QStringLiteral("Moves freely, in 4-unit steps, and turns in 45° steps."));
        else if (!hasSize) squaresNote->setText(QStringLiteral("Takes whole 32-unit squares and turns in 90° steps, like the built-in furniture."));
        else {
            auto sq = [](float a) { return std::max(1, int(std::ceil(a / 32.0f - 0.05f))); };
            const int w = sq(size.y()), d = sq(size.x());
            squaresNote->setText(QStringLiteral("Takes %1 × %2 squares (%3 × %4 units) and turns in 90° steps, like the built-in furniture.")
                                     .arg(w).arg(d).arg(w * 32).arg(d * 32));
        }

        // advanced
        const QString part = tcSlug(id->text()).isEmpty() ? tcSlug(stem) : tcSlug(id->text());
        const QString full = QString::fromUtf8(bonk_tc_piece_id(pj.name.toUtf8().constData(), part.toUtf8().constData()));
        idNote->setText(QStringLiteral("Saved lots remember the piece as <b>%1</b>. Change it only before anyone has used the piece; "
                                       "empty takes the model's file name.").arg(full.toHtmlEscaped()));
        QString pool = pj.isOpen() ? pj.texturePool : QStringLiteral("materials/<project>");
        if (pool.startsWith(QStringLiteral("materials/"))) pool.remove(0, 10);
        const QString folder = QStringLiteral("lua/st_homeconstruct/zz_bonk_%1/").arg(tcSlug(pj.name));
        auto row = [](const QString &v) { return QStringLiteral("<tt>%1</tt><br>").arg(v.toHtmlEscaped()); };
        files->setText(row(folder + QStringLiteral("sh_") + full + QStringLiteral(".lua")) +
                       row(QStringLiteral("materials/%1/pieces/%2/").arg(pool, full)) +
                       row(QStringLiteral("materials/st_homeconstruct/ui/tools/living_%1.png").arg(full)));
    }
};

// ------------------------------------------------------------------ material properties

/// What goes into a texture's VMT. Saved next to the image as <name>.bonkmat
/// (so it travels with the file), or inside a model as an override.
#include "../masks.inc"

struct MatProps {
    QString shader = QStringLiteral("VertexLitGeneric");
    QString surfaceprop;          // empty = engine default
    int transparency = 0;         // 0 none, 1 alpha test, 2 translucent
    double alphaRef = 0.5;
    bool nocull = false;
    bool selfillum = false;
    bool envmap = false;
    double envTint = 0.25;
    int envMask = 0;              // 0 none, 1 base texture alpha, 2 normal map alpha
    bool phong = false;
    double phongBoost = 1.0;
    double phongExp = 20.0;
    QString bumpmap;              // material key of a project texture
    bool isNormalMap = false;     // this texture *is* a normal map (converted as one)
    QString preset;               // "", "monitor", "sign", "glass"
    QString extra;                // free VMT lines
    // more texture slots (material keys of project textures)
    QString detail;               // $detail
    double detailScale = 4.0;     // $detailscale
    double detailBlend = 0.5;     // $detailblendfactor
    int detailMode = 0;           // $detailblendmode
    QString envMaskTex;           // $envmapmask
    QColor envColor = QColor(255, 255, 255); // reflection tint ($envmaptint = colour × strength)
    double envContrast = 0.0;     // $envmapcontrast: 0 as is, 1 only bright things reflect
    double envSaturation = 1.0;   // $envmapsaturation: 0 grey reflections, 1 full colour
    int envAuto = 0;              // the mask Bonk makes from the texture: 0 no, 1 bright parts shine, 2 dark parts
    double envAutoContrast = 1.5; // how hard that mask separates shiny from dull
    QString selfillumMask;        // $selfillummask
    QString phongExpTex;          // $phongexponenttexture
    bool phongMasked = false;     // a shine mask (made in Bonk) goes in the base texture's alpha
    // moving materials
    bool scroll = false;          // TextureScroll proxy
    double scrollRate = 0.25;     // texture widths per second
    double scrollAngle = 0.0;     // degrees
    int pulse = 0;                // Sine proxy: 0 off, 1 brightness ($color2 / $color), 2 alpha ($alpha)
    double pulseMin = 0.4, pulseMax = 1.0, pulsePeriod = 1.0;
    int frames = 1;               // an animation strip: frames stacked top to bottom (AnimatedTexture)
    double fps = 10.0;
    QString custom;               // the whole VMT, edited by hand (used as is when set)
    QString finish;               // colours: the Towns & Cities material the colour tints (paint, metal, wood…; "" = paint)
    // a Towns & Cities texture used straight from that addon: the game paths of
    // its texture and normal map (from the library entry, never saved)
    QString gameTex, gameBump;

    bool isDefault() const { return serialize() == MatProps().serialize(); }

    /// One line, for model overrides: k=v;k=v (values percent-encoded).
    QString serialize() const {
        QStringList kv;
        auto add = [&](const char *k, const QString &v) {
            kv << QString::fromLatin1(k) + QLatin1Char('=') + QString::fromLatin1(QUrl::toPercentEncoding(v));
        };
        add("shader", shader);
        add("surfaceprop", surfaceprop);
        add("transparency", QString::number(transparency));
        add("alpharef", QString::number(alphaRef));
        add("nocull", QString::number(nocull));
        add("selfillum", QString::number(selfillum));
        add("envmap", QString::number(envmap));
        add("envtint", QString::number(envTint));
        add("envmask", QString::number(envMask));
        add("phong", QString::number(phong));
        add("phongboost", QString::number(phongBoost));
        add("phongexp", QString::number(phongExp));
        add("bumpmap", bumpmap);
        add("normalmap", QString::number(isNormalMap));
        add("preset", preset);
        add("extra", extra);
        add("detail", detail);
        add("detailscale", QString::number(detailScale));
        add("detailblend", QString::number(detailBlend));
        add("detailmode", QString::number(detailMode));
        add("envmasktex", envMaskTex);
        add("envcolor", envColor.name());
        add("envcontrast", QString::number(envContrast));
        add("envsat", QString::number(envSaturation));
        add("envauto", QString::number(envAuto));
        add("envautok", QString::number(envAutoContrast));
        add("selfillummask", selfillumMask);
        add("phongexptex", phongExpTex);
        add("phongmask", QString::number(phongMasked));
        add("scroll", QString::number(scroll));
        add("scrollrate", QString::number(scrollRate));
        add("scrollangle", QString::number(scrollAngle));
        add("pulse", QString::number(pulse));
        add("pulsemin", QString::number(pulseMin));
        add("pulsemax", QString::number(pulseMax));
        add("pulseperiod", QString::number(pulsePeriod));
        add("frames", QString::number(frames));
        add("fps", QString::number(fps));
        add("custom", custom);
        add("finish", finish);
        return kv.join(QLatin1Char(';'));
    }

    static MatProps parse(const QString &line) {
        MatProps p;
        for (const QString &item : line.split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
            const QString k = item.section(QLatin1Char('='), 0, 0).trimmed();
            const QString v = QUrl::fromPercentEncoding(item.section(QLatin1Char('='), 1).toLatin1());
            if (k == QStringLiteral("shader")) p.shader = v;
            else if (k == QStringLiteral("surfaceprop")) p.surfaceprop = v;
            else if (k == QStringLiteral("transparency")) p.transparency = v.toInt();
            else if (k == QStringLiteral("alpharef")) p.alphaRef = v.toDouble();
            else if (k == QStringLiteral("nocull")) p.nocull = v.toInt();
            else if (k == QStringLiteral("selfillum")) p.selfillum = v.toInt();
            else if (k == QStringLiteral("envmap")) p.envmap = v.toInt();
            else if (k == QStringLiteral("envtint")) p.envTint = v.toDouble();
            else if (k == QStringLiteral("envmask")) p.envMask = v.toInt();
            else if (k == QStringLiteral("phong")) p.phong = v.toInt();
            else if (k == QStringLiteral("phongboost")) p.phongBoost = v.toDouble();
            else if (k == QStringLiteral("phongexp")) p.phongExp = v.toDouble();
            else if (k == QStringLiteral("bumpmap")) p.bumpmap = v;
            else if (k == QStringLiteral("normalmap")) p.isNormalMap = v.toInt();
            else if (k == QStringLiteral("preset")) p.preset = v;
            else if (k == QStringLiteral("extra")) p.extra = v;
            else if (k == QStringLiteral("detail")) p.detail = v;
            else if (k == QStringLiteral("detailscale")) p.detailScale = v.toDouble();
            else if (k == QStringLiteral("detailblend")) p.detailBlend = v.toDouble();
            else if (k == QStringLiteral("detailmode")) p.detailMode = v.toInt();
            else if (k == QStringLiteral("envmasktex")) p.envMaskTex = v;
            else if (k == QStringLiteral("envcolor")) p.envColor = QColor(v);
            else if (k == QStringLiteral("envcontrast")) p.envContrast = v.toDouble();
            else if (k == QStringLiteral("envsat")) p.envSaturation = v.toDouble();
            else if (k == QStringLiteral("envauto")) p.envAuto = v.toInt();
            else if (k == QStringLiteral("envautok")) p.envAutoContrast = v.toDouble();
            else if (k == QStringLiteral("selfillummask")) p.selfillumMask = v;
            else if (k == QStringLiteral("phongexptex")) p.phongExpTex = v;
            else if (k == QStringLiteral("phongmask")) p.phongMasked = v.toInt();
            else if (k == QStringLiteral("scroll")) p.scroll = v.toInt();
            else if (k == QStringLiteral("scrollrate")) p.scrollRate = v.toDouble();
            else if (k == QStringLiteral("scrollangle")) p.scrollAngle = v.toDouble();
            else if (k == QStringLiteral("pulse")) p.pulse = v.toInt();
            else if (k == QStringLiteral("pulsemin")) p.pulseMin = v.toDouble();
            else if (k == QStringLiteral("pulsemax")) p.pulseMax = v.toDouble();
            else if (k == QStringLiteral("pulseperiod")) p.pulsePeriod = v.toDouble();
            else if (k == QStringLiteral("frames")) p.frames = std::max(1, v.toInt());
            else if (k == QStringLiteral("fps")) p.fps = v.toDouble();
            else if (k == QStringLiteral("custom")) p.custom = v;
            else if (k == QStringLiteral("finish")) p.finish = v;
        }
        return p;
    }

    /// The sidecar file for an image: same name, .bonkmat
    static QString sidecarFor(const QString &imageFile) {
        QFileInfo fi(imageFile);
        return fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName() + QStringLiteral(".bonkmat");
    }

    bool saveSidecar(const QString &imageFile) const {
        const QString path = sidecarFor(imageFile);
        if (isDefault()) return !QFileInfo::exists(path) || QFile::remove(path);
        QFile f(path);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) return false;
        QString o = QStringLiteral("// Bonk! material properties for %1\n\"BonkMaterial\"\n{\n").arg(QFileInfo(imageFile).fileName());
        for (const QString &item : serialize().split(QLatin1Char(';'))) {
            const QString k = item.section(QLatin1Char('='), 0, 0);
            const QString v = item.section(QLatin1Char('='), 1); // stays percent-encoded: no quotes or newlines
            o += QStringLiteral("\t\"%1\" \"%2\"\n").arg(k, v);
        }
        o += QStringLiteral("}\n");
        f.write(o.toUtf8());
        return true;
    }

    static MatProps loadSidecar(const QString &imageFile) {
        QFile f(sidecarFor(imageFile));
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return MatProps();
        static const QRegularExpression kv(QStringLiteral("\"([^\"]*)\"\\s+\"([^\"]*)\""));
        QStringList items;
        auto it = kv.globalMatch(QString::fromUtf8(f.readAll()));
        while (it.hasNext()) {
            auto m = it.next();
            items << m.captured(1) + QLatin1Char('=') + m.captured(2);
        }
        return parse(items.join(QLatin1Char(';')));
    }

    static QString num(double v) { return QString::number(v, 'g', 4); }

    /// The VMT text for material `key`, its VTFs living in `pool`
    /// (e.g. "materials/housepack").
    /// Every project texture this material uses besides its own image.
    QStringList extraTextures() const {
        QStringList k;
        for (const QString &t : {bumpmap, detail, envMaskTex, selfillumMask, phongExpTex})
            if (!t.isEmpty()) k << t;
        return k;
    }

    QString vmt(const QString &key, const QString &pool) const {
        if (!custom.trimmed().isEmpty()) return custom.endsWith(QLatin1Char('\n')) ? custom : custom + QLatin1Char('\n');
        return generatedVmt(key, pool);
    }

    QString generatedVmt(const QString &key, const QString &pool) const {
        QString vtfDir = pool;
        if (vtfDir.startsWith(QStringLiteral("materials/"))) vtfDir.remove(0, 10);
        auto tex = [&](const QString &k) { return vtfDir.isEmpty() ? k : vtfDir + QLatin1Char('/') + k; };
        QString sh = shader;
        QStringList lines;
        auto line = [&](const QString &k, const QString &v) { lines << QStringLiteral("\t\"%1\" \"%2\"").arg(k, v); };
        if (preset == QStringLiteral("monitor")) {
            sh = QStringLiteral("UnlitGeneric");
            line(QStringLiteral("$basetexture"), QStringLiteral("_rt_Camera"));
            line(QStringLiteral("$model"), QStringLiteral("1"));
        } else {
            line(QStringLiteral("$basetexture"), gameTex.isEmpty() ? tex(key) : gameTex);
        }
        if (!surfaceprop.isEmpty()) line(QStringLiteral("$surfaceprop"), surfaceprop);
        if (!bumpmap.isEmpty()) line(QStringLiteral("$bumpmap"), tex(bumpmap));
        else if (!gameBump.isEmpty()) line(QStringLiteral("$bumpmap"), gameBump);
        if (transparency == 1) {
            line(QStringLiteral("$alphatest"), QStringLiteral("1"));
            line(QStringLiteral("$alphatestreference"), num(alphaRef));
        } else if (transparency == 2) {
            line(QStringLiteral("$translucent"), QStringLiteral("1"));
        }
        if (nocull) line(QStringLiteral("$nocull"), QStringLiteral("1"));
        if (selfillum && sh != QStringLiteral("UnlitGeneric")) line(QStringLiteral("$selfillum"), QStringLiteral("1"));
        if (envmap) {
            line(QStringLiteral("$envmap"), QStringLiteral("env_cubemap"));
            if (envColor.rgb() == qRgb(255, 255, 255)) line(QStringLiteral("$envmaptint"), QStringLiteral("[%1 %1 %1]").arg(num(envTint)));
            else line(QStringLiteral("$envmaptint"), QStringLiteral("[%1 %2 %3]").arg(num(envColor.redF() * envTint), num(envColor.greenF() * envTint), num(envColor.blueF() * envTint)));
            if (envContrast > 0.0) line(QStringLiteral("$envmapcontrast"), num(envContrast));
            if (envSaturation < 1.0) line(QStringLiteral("$envmapsaturation"), num(envSaturation));
            if (envMask == 1) line(QStringLiteral("$basealphaenvmapmask"), QStringLiteral("1"));
            else if (envMask == 2 && !bumpmap.isEmpty()) line(QStringLiteral("$normalmapalphaenvmapmask"), QStringLiteral("1"));
        }
        if (phong && sh == QStringLiteral("VertexLitGeneric")) {
            line(QStringLiteral("$phong"), QStringLiteral("1"));
            line(QStringLiteral("$phongboost"), num(phongBoost));
            if (!phongExpTex.isEmpty()) line(QStringLiteral("$phongexponenttexture"), tex(phongExpTex));
            else line(QStringLiteral("$phongexponent"), num(phongExp));
            line(QStringLiteral("$phongfresnelranges"), QStringLiteral("[0.2 0.6 1]"));
            // the shine mask, in the base texture's alpha (only when nothing else uses that alpha)
            if (phongMasked && transparency == 0 && envMask != 1 && !(selfillum && selfillumMask.isEmpty())) line(QStringLiteral("$basemapalphaphongmask"), QStringLiteral("1"));
        }
        if (envmap && envMask == 3 && !envMaskTex.isEmpty()) line(QStringLiteral("$envmapmask"), tex(envMaskTex));
        if (selfillum && !selfillumMask.isEmpty() && sh == QStringLiteral("VertexLitGeneric")) line(QStringLiteral("$selfillummask"), tex(selfillumMask));
        if (!detail.isEmpty()) {
            line(QStringLiteral("$detail"), tex(detail));
            line(QStringLiteral("$detailscale"), num(detailScale));
            line(QStringLiteral("$detailblendfactor"), num(detailBlend));
            if (detailMode) line(QStringLiteral("$detailblendmode"), QString::number(detailMode));
        }
        if (frames > 1) line(QStringLiteral("$frame"), QStringLiteral("0"));
        for (const QString &x : extra.split(QLatin1Char('\n'), Qt::SkipEmptyParts))
            if (!x.trimmed().isEmpty()) lines << QLatin1Char('\t') + x.trimmed();
        // moving materials: proxies
        QStringList px;
        auto block = [&](const QString &name, const QList<QPair<QString, QString>> &kv) {
            px << QStringLiteral("\t\t\"%1\"\n\t\t{").arg(name);
            for (const auto &p : kv) px << QStringLiteral("\t\t\t\"%1\" \"%2\"").arg(p.first, p.second);
            px << QStringLiteral("\t\t}");
        };
        if (scroll)
            block(QStringLiteral("TextureScroll"), {{QStringLiteral("texturescrollvar"), QStringLiteral("$basetexturetransform")},
                                                    {QStringLiteral("texturescrollrate"), num(scrollRate)},
                                                    {QStringLiteral("texturescrollangle"), num(scrollAngle)}});
        if (pulse)
            block(QStringLiteral("Sine"), {{QStringLiteral("sinemin"), num(pulseMin)},
                                           {QStringLiteral("sinemax"), num(pulseMax)},
                                           {QStringLiteral("sineperiod"), num(pulsePeriod)},
                                           {QStringLiteral("resultVar"), pulse == 2 ? QStringLiteral("$alpha")
                                                                         : sh == QStringLiteral("VertexLitGeneric") ? QStringLiteral("$color2") : QStringLiteral("$color")}});
        if (frames > 1)
            block(QStringLiteral("AnimatedTexture"), {{QStringLiteral("animatedtexturevar"), QStringLiteral("$basetexture")},
                                                      {QStringLiteral("animatedtextureframenumvar"), QStringLiteral("$frame")},
                                                      {QStringLiteral("animatedtextureframerate"), num(fps)}});
        if (!px.isEmpty()) lines << QStringLiteral("\t\"Proxies\"\n\t{\n%1\n\t}").arg(px.join(QLatin1Char('\n')));
        return QStringLiteral("\"%1\"\n{\n%2\n}\n").arg(sh, lines.join(QLatin1Char('\n')));
    }
};

const char *kSurfaceProps[] = {
    "", "brick", "concrete", "concrete_block", "rock", "gravel", "dirt", "grass", "mud", "sand", "snow", "ice",
    "wood", "wood_plank", "wood_panel", "wood_solid", "wood_crate", "wood_box", "wood_furniture",
    "metal", "solidmetal", "metalpanel", "metal_box", "metalvent", "metalgrate", "metal_barrel", "chainlink",
    "glass", "glassbottle", "tile", "porcelain", "plaster", "ceiling_tile", "carpet", "cardboard", "paper",
    "plastic", "plastic_box", "plastic_barrel", "rubber", "rubbertire", "computer", "pottery", "flesh",
    "alienflesh", "watermelon", "default",
};

/// Reflections, made easy: switch them on, pick a look, and Bonk writes the VMT
/// ($envmap env_cubemap, tint, contrast, saturation) and, if asked, makes the
/// reflection mask from the texture itself (bright or dark parts shine), which
/// compiles to a VTF and downloads to players with the piece.
QSize resizeTarget(QSize s);

class ReflectionsDialog : public QDialog {
public:
    MatProps props;
    QString maskFile; // the mask Bonk wrote (empty if none)

    ReflectionsDialog(QWidget *parent, const QString &key, const QString &imageFile, const MatProps &p, std::function<QString(const QString &)> fileFor)
        : QDialog(parent), props(p), key(key), imageFile(imageFile), fileFor(std::move(fileFor)) {
        setWindowTitle(QStringLiteral("Reflections: %1").arg(key));
        base = QImage(imageFile).convertToFormat(QImage::Format_ARGB32);
        auto *root = new QHBoxLayout(this);
        root->setSpacing(18);

        // --- left: how it'll look, and the mask
        auto *left = new QVBoxLayout;
        look = new QLabel;
        look->setFixedSize(200, 200);
        look->setToolTip(QStringLiteral("A rough preview: the texture with a sky and room reflected in it.\nIn game it reflects the map's nearest cubemap."));
        left->addWidget(look);
        auto *ml = new QHBoxLayout;
        maskView = new QLabel;
        maskView->setFixedSize(64, 64);
        maskView->setToolTip(QStringLiteral("The reflection mask: white shines, black stays dull"));
        ml->addWidget(maskView);
        ml->addWidget(hintLabel(QStringLiteral("Mask: white parts reflect, black parts don't.")), 1);
        left->addLayout(ml);
        left->addStretch(1);
        root->addLayout(left);

        // --- right: the switch, the looks, the sliders
        auto *v = new QVBoxLayout;
        v->setSpacing(8);
        on = new QCheckBox(QStringLiteral("Make it reflective"));
        QFont bf = on->font();
        bf.setBold(true);
        on->setFont(bf);
        on->setChecked(p.envmap);
        v->addWidget(on);
        v->addWidget(hintLabel(QStringLiteral("Reflects the map around it (its nearest cubemap). Pick a look, then fine-tune.")));
        auto *looks = new QHBoxLayout;
        looks->setSpacing(6);
        struct Look { const char *name, *tip; double s, c, sat; int where; };
        static const Look kLooks[] = {
            {"Satin", "Soft sheen: painted wood, plastic", 0.15, 0.3, 0.6, -1},
            {"Glossy", "Lacquer, glazed tile, a polished table", 0.35, 0.2, 0.8, -1},
            {"Polished", "Polished stone, a car's paint", 0.6, 0.1, 1.0, -1},
            {"Chrome", "Mirror-bright metal, everywhere", 1.0, 0.0, 1.0, 0},
            {"Wet", "Bright highlights only, like water", 0.5, 0.6, 1.0, -1},
        };
        for (const Look &l : kLooks) {
            auto *b = new QPushButton(QString::fromLatin1(l.name));
            b->setToolTip(QString::fromLatin1(l.tip));
            b->setAutoDefault(false);
            looks->addWidget(b);
            QObject::connect(b, &QPushButton::clicked, this, [this, l] {
                on->setChecked(true);
                strength->setValue(int(std::lround(l.s * 100)));
                contrast->setValue(int(std::lround(l.c * 100)));
                saturation->setValue(int(std::lround(l.sat * 100)));
                if (l.where >= 0) where->setCurrentIndex(l.where);
                refresh();
            });
        }
        v->addLayout(looks);
        auto *form = new QFormLayout;
        form_ = form;
        form->setLabelAlignment(Qt::AlignRight);
        auto slider = [&](int val, const QString &tip, QLabel **lab) {
            auto *row = new QHBoxLayout;
            auto *s = new QSlider(Qt::Horizontal);
            s->setRange(0, 100);
            s->setValue(val);
            s->setToolTip(tip);
            *lab = new QLabel;
            (*lab)->setMinimumWidth(40);
            row->addWidget(s, 1);
            row->addWidget(*lab);
            return std::make_pair(s, row);
        };
        auto [st, stRow] = slider(int(std::lround(p.envTint * 100)), QStringLiteral("How strongly it reflects ($envmaptint)"), &strengthLabel);
        strength = st;
        form->addRow(QStringLiteral("Intensity"), stRow);
        auto [ct, ctRow] = slider(int(std::lround(p.envContrast * 100)), QStringLiteral("Higher: only bright things (lights, windows) show in it ($envmapcontrast)"), &contrastLabel);
        contrast = ct;
        form->addRow(QStringLiteral("Highlights only"), ctRow);
        auto [sa, saRow] = slider(int(std::lround(p.envSaturation * 100)), QStringLiteral("Lower: grey reflections, higher: the map's own colors ($envmapsaturation)"), &satLabel);
        saturation = sa;
        form->addRow(QStringLiteral("Color in reflections"), saRow);
        tint = new QPushButton;
        tint->setAutoDefault(false);
        tint->setToolTip(QStringLiteral("Tint the reflections: white leaves them as they are, gold makes brass, and so on"));
        tintColor = p.envColor.isValid() ? p.envColor : QColor(Qt::white);
        form->addRow(QStringLiteral("Tint"), tint);
        where = new QComboBox;
        where->addItem(QStringLiteral("Everywhere"));
        where->addItem(QStringLiteral("Bright parts of the texture (Bonk makes the mask)"));
        where->addItem(QStringLiteral("Dark parts of the texture (Bonk makes the mask)"));
        where->addItem(QStringLiteral("The texture's alpha"));
        where->addItem(QStringLiteral("The normal map's alpha"));
        where->addItem(QStringLiteral("A mask texture I made"));
        if (p.bumpmap.isEmpty()) qobject_cast<QStandardItemModel *>(where->model())->item(4)->setEnabled(false);
        int w = 0;
        if (p.envMask == 1) w = 3;
        else if (p.envMask == 2) w = 4;
        else if (p.envMask == 3) w = p.envAuto == 1 ? 1 : p.envAuto == 2 ? 2 : 5;
        where->setCurrentIndex(w);
        form->addRow(QStringLiteral("Where it shines"), where);
        auto [mk, mkRow] = slider(int(std::lround((p.envAutoContrast - 0.5) / 3.5 * 100)), QStringLiteral("How sharply the mask splits shiny from dull"), &maskLabel);
        maskK = mk;
        maskRowW = new QWidget;
        maskRowW->setLayout(mkRow);
        form->addRow(QStringLiteral("Mask contrast"), maskRowW);
        maskTex = new QComboBox;
        maskTex->setEditable(false);
        form->addRow(QStringLiteral("Mask texture"), maskTex);
        v->addLayout(form);
        v->addWidget(hintLabel(QStringLiteral("Set writes it all: the VMT lines, and the mask (saved next to the texture as <b>%1_envmask</b>, "
                                              "made into a VTF when you compile and sent to every player who joins).")
                                   .arg(QFileInfo(imageFile).completeBaseName())));
        v->addStretch(1);
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        bb->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Set"));
        QObject::connect(bb, &QDialogButtonBox::accepted, this, [this] { set(); });
        QObject::connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
        v->addWidget(bb);
        root->addLayout(v, 1);

        for (QSlider *s : {strength, contrast, saturation, maskK}) QObject::connect(s, &QSlider::valueChanged, this, [this] { refresh(); });
        QObject::connect(on, &QCheckBox::toggled, this, [this] { refresh(); });
        QObject::connect(where, &QComboBox::currentIndexChanged, this, [this] { refresh(); });
        QObject::connect(maskTex, &QComboBox::currentIndexChanged, this, [this] { refresh(); });
        QObject::connect(tint, &QPushButton::clicked, this, [this] {
            const QColor c = QColorDialog::getColor(tintColor, this, QStringLiteral("Reflection tint"));
            if (c.isValid()) tintColor = c;
            refresh();
        });
        setMinimumWidth(720);
        refresh();
    }

    /// Fill the mask texture choices (the project's textures, not this one or its own mask).
    void setMaskChoices(const QStringList &keys) {
        maskTex->blockSignals(true);
        maskTex->clear();
        maskTex->addItem(QStringLiteral("(pick one)"), QString());
        for (const QString &k : keys)
            if (k != key && !k.startsWith(QStringLiteral("colors/"))) maskTex->addItem(k, k);
        int i = maskTex->findData(props.envAuto ? QString() : props.envMaskTex);
        maskTex->setCurrentIndex(std::max(0, i));
        maskTex->blockSignals(false);
        refresh();
    }

    /// The mask Bonk makes: the texture's brightness (mode 1) or darkness (2), contrast `k`.
    static QImage autoMask(const QImage &src, int mode, double k) {
        if (src.isNull()) return QImage();
        QSize sz = resizeTarget(src.size());
        if (std::max(sz.width(), sz.height()) > 1024) sz.scale(1024, 1024, Qt::KeepAspectRatio);
        const QImage s = src.scaled(sz, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
        QImage m(sz, QImage::Format_RGB32);
        for (int y = 0; y < sz.height(); ++y) {
            const QRgb *in = reinterpret_cast<const QRgb *>(s.constScanLine(y));
            QRgb *out = reinterpret_cast<QRgb *>(m.scanLine(y));
            for (int x = 0; x < sz.width(); ++x) {
                double l = (0.299 * qRed(in[x]) + 0.587 * qGreen(in[x]) + 0.114 * qBlue(in[x])) / 255.0;
                if (mode == 2) l = 1.0 - l;
                const int g = int(std::lround(std::clamp((l - 0.5) * k + 0.5, 0.0, 1.0) * 255));
                out[x] = qRgb(g, g, g);
            }
        }
        return m;
    }

private:
    QString key, imageFile;
    std::function<QString(const QString &)> fileFor;
    QImage base;
    QLabel *look, *maskView, *strengthLabel, *contrastLabel, *satLabel, *maskLabel;
    QCheckBox *on;
    QSlider *strength, *contrast, *saturation, *maskK;
    QPushButton *tint;
    QColor tintColor;
    QComboBox *where, *maskTex;
    QWidget *maskRowW;
    QFormLayout *form_;

    double maskContrast() const { return 0.5 + maskK->value() / 100.0 * 3.5; }

    /// The mask as it stands, for the preview (white = shines).
    QImage currentMask(QSize sz) const {
        QImage m;
        switch (where->currentIndex()) {
        case 1: case 2: m = autoMask(base, where->currentIndex(), maskContrast()); break;
        case 3: if (!base.isNull()) {
                QImage a(base.size(), QImage::Format_RGB32);
                for (int y = 0; y < base.height(); ++y)
                    for (int x = 0; x < base.width(); ++x) { const int g = qAlpha(base.pixel(x, y)); a.setPixel(x, y, qRgb(g, g, g)); }
                m = a;
            } break;
        case 5: if (fileFor && !maskTex->currentData().toString().isEmpty()) m = QImage(fileFor(maskTex->currentData().toString())); break;
        default: break;
        }
        if (m.isNull()) {
            m = QImage(sz, QImage::Format_RGB32);
            m.fill(Qt::white);
        }
        return m.scaled(sz, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_RGB32);
    }

    /// A made-up surrounding to reflect: sky, a bright window, a room below.
    static QColor envAt(double u, double v) {
        double r, g, b;
        if (v < 0.45) { const double t = v / 0.45; r = 0.55 + 0.35 * t; g = 0.72 + 0.2 * t; b = 0.95; }
        else { const double t = (v - 0.45) / 0.55; r = 0.45 - 0.3 * t; g = 0.38 - 0.26 * t; b = 0.32 - 0.22 * t; }
        const double streak = std::exp(-std::pow((u + v * 0.6 - 0.55) / 0.07, 2.0)) + 0.6 * std::exp(-std::pow((u + v * 0.6 - 0.85) / 0.04, 2.0));
        r += streak; g += streak; b += streak;
        return QColor::fromRgbF(float(std::min(r, 1.0)), float(std::min(g, 1.0)), float(std::min(b, 1.0)));
    }

    void refresh() {
        const bool en = on->isChecked();
        for (QWidget *w : std::initializer_list<QWidget *>{strength, contrast, saturation, tint, where, maskK, maskTex}) w->setEnabled(en);
        strengthLabel->setText(QStringLiteral("%1%").arg(strength->value()));
        contrastLabel->setText(QStringLiteral("%1%").arg(contrast->value()));
        satLabel->setText(QStringLiteral("%1%").arg(saturation->value()));
        maskLabel->setText(QString::number(maskContrast(), 'f', 1));
        const int wi = where->currentIndex();
        form_->setRowVisible(maskRowW, wi == 1 || wi == 2);
        form_->setRowVisible(maskTex, wi == 5);
        tint->setText(tintColor.name().toUpper());
        tint->setStyleSheet(QStringLiteral("QPushButton{background:%1;color:%2}").arg(tintColor.name(), tintColor.lightness() > 140 ? QStringLiteral("#2a1d04") : QStringLiteral("#eef4f6")));

        // the preview
        const QSize sz(200, 200);
        QImage b = base.isNull() ? QImage(sz, QImage::Format_ARGB32) : base.scaled(sz, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
        if (base.isNull()) b.fill(QColor(90, 90, 90));
        const QImage m = currentMask(sz);
        if (en) {
            const double s = strength->value() / 100.0, c = contrast->value() / 100.0, sat = saturation->value() / 100.0;
            for (int y = 0; y < sz.height(); ++y) {
                QRgb *row = reinterpret_cast<QRgb *>(b.scanLine(y));
                const QRgb *mr = reinterpret_cast<const QRgb *>(m.constScanLine(y));
                for (int x = 0; x < sz.width(); ++x) {
                    const QColor e = envAt(double(x) / sz.width(), double(y) / sz.height());
                    double er = e.redF(), eg = e.greenF(), eb = e.blueF();
                    if (c > 0) { er = (1 - c) * er + c * er * er; eg = (1 - c) * eg + c * eg * eg; eb = (1 - c) * eb + c * eb * eb; }
                    const double grey = 0.3 * er + 0.59 * eg + 0.11 * eb;
                    er = grey + (er - grey) * sat; eg = grey + (eg - grey) * sat; eb = grey + (eb - grey) * sat;
                    const double k = s * qRed(mr[x]) / 255.0;
                    const int R = std::min(255, int(qRed(row[x]) + 255 * er * k * tintColor.redF()));
                    const int G = std::min(255, int(qGreen(row[x]) + 255 * eg * k * tintColor.greenF()));
                    const int B = std::min(255, int(qBlue(row[x]) + 255 * eb * k * tintColor.blueF()));
                    row[x] = qRgba(R, G, B, 255);
                }
            }
        }
        look->setPixmap(QPixmap::fromImage(b));
        maskView->setPixmap(QPixmap::fromImage(m.scaled(maskView->size())));
    }

    void set() {
        MatProps &p = props;
        p.envmap = on->isChecked();
        p.envTint = strength->value() / 100.0;
        p.envContrast = contrast->value() / 100.0;
        p.envSaturation = saturation->value() / 100.0;
        p.envColor = tintColor;
        p.envAutoContrast = maskContrast();
        const int wi = where->currentIndex();
        p.envAuto = 0;
        if (wi == 0) p.envMask = 0;
        else if (wi == 3) p.envMask = 1;
        else if (wi == 4) p.envMask = 2;
        else if (wi == 5) {
            p.envMask = 3;
            p.envMaskTex = maskTex->currentData().toString();
            if (p.envMaskTex.isEmpty() && p.envmap) {
                QMessageBox::information(this, windowTitle(), QStringLiteral("Pick the mask texture first, or let Bonk make one from the texture."));
                return;
            }
        } else {
            // Bonk makes the mask, next to the texture
            p.envMask = 3;
            p.envAuto = wi;
            if (p.envmap) {
                const QFileInfo fi(imageFile);
                const QString file = fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName() + QStringLiteral("_envmask.png");
                const QImage m = autoMask(base, wi, maskContrast());
                if (m.isNull() || !m.save(file)) {
                    QMessageBox::warning(this, windowTitle(), QStringLiteral("Couldn't save the mask %1").arg(QFileInfo(file).fileName()));
                    return;
                }
                maskFile = file;
                p.envMaskTex = key + QStringLiteral("_envmask");
            }
        }
        accept();
    }
};

/// Double-click a swatch: edit what goes into the texture's VMT.
class MaterialDialog : public QDialog {
public:
    std::function<QString(const QString &)> fileFor;   // a project texture's image file
    std::function<void(const QString &)> maskWritten; // Reflections… wrote a mask
    /// One of Towns & Cities' own textures: the VMT names the game's files
    void setLink(const QString &tex, const QString &bump) {
        gameTex = tex;
        gameBump = bump;
        if (reflBtn_) reflBtn_->hide(); // its mask would be a new texture: copy the texture into the project for that
        changed();
    }
    MaterialDialog(QWidget *parent, const QString &key, const QString &imageFile, const QString &pool,
                   const QStringList &projectKeys, bool canOverride)
        : QDialog(parent), key(key), imageFile(imageFile), pool(pool), projectKeys_(projectKeys) {
        setWindowTitle(QStringLiteral("Material Properties: %1").arg(key));
        const QString ov = QString::fromUtf8(bonk_mat_override(key.toUtf8().constData()));
        MatProps p = ov.isEmpty() ? MatProps::loadSidecar(imageFile) : MatProps::parse(ov);
        framesInImage = std::max(1, MatProps::loadSidecar(imageFile).frames); // a property of the image itself
        reflExtra = p;

        auto texCombo = [&] {
            auto *c = new QComboBox;
            c->addItem(QStringLiteral("(none)"), QString());
            for (const QString &k : projectKeys)
                if (k != key) c->addItem(k, k);
            return c;
        };
        auto dspin = [](double lo, double hi, double step) {
            auto *s = new QDoubleSpinBox;
            s->setRange(lo, hi);
            s->setSingleStep(step);
            s->setDecimals(step < 0.1 ? 2 : 1);
            return s;
        };

        auto *root = new QHBoxLayout(this);
        auto *left = new QVBoxLayout;
        auto *tabs = new QTabWidget;

        // --- Basics
        auto *basics = new QWidget;
        auto *form = new QFormLayout(basics);
        preset = new QComboBox;
        preset->addItem(QStringLiteral("None"), QString());
        preset->addItem(QStringLiteral("Monitor screen (shows a camera: _rt_Camera)"), QStringLiteral("monitor"));
        preset->addItem(QStringLiteral("Unlit sign (fullbright)"), QStringLiteral("sign"));
        preset->addItem(QStringLiteral("Glass (translucent, shiny)"), QStringLiteral("glass"));
        shader = new QComboBox;
        shader->addItem(QStringLiteral("VertexLitGeneric (lit, the usual for models)"), QStringLiteral("VertexLitGeneric"));
        shader->addItem(QStringLiteral("UnlitGeneric (fullbright)"), QStringLiteral("UnlitGeneric"));
        shader->addItem(QStringLiteral("MonitorScreen (screens: bright, like a display)"), QStringLiteral("MonitorScreen"));
        surf = new QComboBox;
        surf->setEditable(true);
        for (const char *s : kSurfaceProps) surf->addItem(QString::fromLatin1(s));
        surf->setItemText(0, QString());
        surf->lineEdit()->setPlaceholderText(QStringLiteral("default"));
        surf->setToolTip(QStringLiteral("$surfaceprop: impact sounds, bullet decals, footsteps and physics feel"));
        transp = new QComboBox;
        transp->addItems({QStringLiteral("None"), QStringLiteral("Alpha test (cut-out: fences, leaves)"), QStringLiteral("Translucent (glass, smoke)")});
        alphaRef = dspin(0.0, 1.0, 0.05);
        nocull = new QCheckBox(QStringLiteral("Double-sided ($nocull)"));
        selfillum = new QCheckBox(QStringLiteral("Glows ($selfillum, uses the image's alpha)"));
        selfillumMask = texCombo();
        selfillumMask->setToolTip(QStringLiteral("$selfillummask: a separate image whose brightness says where it glows"));
        form->addRow(QStringLiteral("Preset"), preset);
        form->addRow(QStringLiteral("Shader"), shader);
        form->addRow(QStringLiteral("Surface type"), surf);
        form->addRow(QStringLiteral("Transparency"), transp);
        form->addRow(QStringLiteral("Alpha test cut-off"), alphaRef);
        form->addRow(nocull);
        form->addRow(selfillum);
        form->addRow(QStringLiteral("Glow mask"), selfillumMask);
        tabs->addTab(basics, QStringLiteral("Basics"));

        // --- Maps
        auto *maps = new QWidget;
        auto *mf = new QFormLayout(maps);
        bump = texCombo();
        isNormal = new QCheckBox(QStringLiteral("This texture is a normal map (convert it as one)"));
        envmap = new QCheckBox(QStringLiteral("Reflections ($envmap env_cubemap)"));
        envTint = dspin(0.0, 1.0, 0.05);
        envMask = new QComboBox;
        envMask->addItems({QStringLiteral("Whole surface"), QStringLiteral("Base texture alpha"), QStringLiteral("Normal map alpha"), QStringLiteral("Mask texture")});
        envMaskTex = texCombo();
        envMaskTex->setToolTip(QStringLiteral("$envmapmask: bright where it should reflect"));
        phong = new QCheckBox(QStringLiteral("Shine ($phong)"));
        boost = dspin(0.0, 50.0, 0.5);
        exponent = dspin(1.0, 200.0, 1.0);
        phongExpTex = texCombo();
        phongExpTex->setToolTip(QStringLiteral("$phongexponenttexture: how sharp the shine is, per pixel (replaces Shine sharpness)"));
        detail = texCombo();
        detail->setToolTip(QStringLiteral("$detail: a small texture tiled over this one for close-up grain"));
        detailScale = dspin(0.01, 64.0, 0.5);
        detailBlend = dspin(0.0, 1.0, 0.05);
        detailMode = new QComboBox;
        detailMode->addItems({QStringLiteral("0: darken / lighten (default)"), QStringLiteral("1: add"), QStringLiteral("2: translucent detail"),
                              QStringLiteral("3: blend by base alpha"), QStringLiteral("4: multiply by detail alpha")});
        // masks made in Bonk: which parts reflect, glow or shine
        {
            auto *mb = new QGroupBox(QStringLiteral("Masks: which parts reflect, glow or shine"));
            auto *mg = new QGridLayout(mb);
            for (int k = 0; k < 3; ++k) {
                maskThumb[k] = new QLabel;
                maskThumb[k]->setFixedSize(40, 40);
                maskThumb[k]->setFrameShape(QFrame::StyledPanel);
                maskThumb[k]->setAlignment(Qt::AlignCenter);
                maskInfo[k] = new QLabel;
                auto *edit = new QPushButton(QStringLiteral("Edit Mask…"));
                edit->setAutoDefault(false);
                edit->setToolTip(QStringLiteral("Paint or select (by color, marquee, lasso, magic wand) where the %1 shows").arg(masks::kindName(k).toLower()));
                maskClear[k] = new QPushButton(QStringLiteral("Clear"));
                maskClear[k]->setAutoDefault(false);
                mg->addWidget(new QLabel(QStringLiteral("<b>%1</b>").arg(masks::kindName(k))), k, 0);
                mg->addWidget(maskThumb[k], k, 1);
                mg->addWidget(maskInfo[k], k, 2);
                mg->addWidget(edit, k, 3);
                mg->addWidget(maskClear[k], k, 4);
                mg->setColumnStretch(2, 1);
                QObject::connect(edit, &QPushButton::clicked, this, [this, k] { editMasks(k); });
                QObject::connect(maskClear[k], &QPushButton::clicked, this, [this, k] {
                    setMask(k, QImage());
                    changed();
                });
            }
            mf->addRow(mb);
        }
        mf->addRow(QStringLiteral("Normal map"), bump);
        mf->addRow(isNormal);
        auto *envRow = new QHBoxLayout;
        envRow->addWidget(envmap, 1);
        auto *reflBtn = new QPushButton(QStringLiteral("Reflections…"));
        reflBtn_ = reflBtn;
        reflBtn->setToolTip(QStringLiteral("The easy way: pick a look, set the intensity, and Bonk makes the mask and the VMT lines"));
        reflBtn->setAutoDefault(false);
        envRow->addWidget(reflBtn);
        mf->addRow(envRow);
        QObject::connect(reflBtn, &QPushButton::clicked, this, [this] {
            ReflectionsDialog r(this, this->key, this->imageFile, gather(), fileFor);
            r.setMaskChoices(projectKeys_);
            if (r.exec() != QDialog::Accepted) return;
            if (!r.maskFile.isEmpty() && maskWritten) maskWritten(r.maskFile);
            const MatProps p = r.props;
            reflExtra = p;
            load(p);
            changed();
        });
        mf->addRow(QStringLiteral("Reflection strength"), envTint);
        mf->addRow(QStringLiteral("Reflection mask"), envMask);
        mf->addRow(QStringLiteral("Mask texture"), envMaskTex);
        mf->addRow(phong);
        mf->addRow(QStringLiteral("Shine boost"), boost);
        mf->addRow(QStringLiteral("Shine sharpness"), exponent);
        mf->addRow(QStringLiteral("Sharpness map"), phongExpTex);
        mf->addRow(QStringLiteral("Detail texture"), detail);
        mf->addRow(QStringLiteral("Detail scale"), detailScale);
        mf->addRow(QStringLiteral("Detail strength"), detailBlend);
        mf->addRow(QStringLiteral("Detail blend"), detailMode);
        tabs->addTab(maps, QStringLiteral("Maps"));

        // --- Animation
        auto *anim = new QWidget;
        auto *af = new QFormLayout(anim);
        framesLabel = new QLabel;
        framesLabel->setWordWrap(true);
        fps = dspin(0.1, 120.0, 1.0);
        fps->setToolTip(QStringLiteral("Frames per second (AnimatedTexture)"));
        scroll = new QCheckBox(QStringLiteral("Scroll ($basetexturetransform via TextureScroll)"));
        scrollRate = dspin(-20.0, 20.0, 0.05);
        scrollRate->setToolTip(QStringLiteral("Texture widths per second"));
        scrollAngle = dspin(-360.0, 360.0, 15.0);
        scrollAngle->setToolTip(QStringLiteral("Direction in degrees: 0 moves right, 90 up"));
        pulse = new QComboBox;
        pulse->addItems({QStringLiteral("Off"), QStringLiteral("Brightness"), QStringLiteral("Transparency (needs Translucent)")});
        pulse->setToolTip(QStringLiteral("Sine proxy: the value swings between Low and High"));
        pulseMin = dspin(0.0, 4.0, 0.05);
        pulseMax = dspin(0.0, 4.0, 0.05);
        pulsePeriod = dspin(0.05, 60.0, 0.1);
        pulsePeriod->setSuffix(QStringLiteral(" s"));
        af->addRow(framesLabel);
        af->addRow(QStringLiteral("Frame rate"), fps);
        af->addRow(scroll);
        af->addRow(QStringLiteral("Scroll speed"), scrollRate);
        af->addRow(QStringLiteral("Scroll direction"), scrollAngle);
        af->addRow(QStringLiteral("Pulse"), pulse);
        af->addRow(QStringLiteral("Low"), pulseMin);
        af->addRow(QStringLiteral("High"), pulseMax);
        af->addRow(QStringLiteral("Period"), pulsePeriod);
        af->addRow(hintLabel(QStringLiteral("Scrolling, pulsing and frames play in the 3D view, as in game.")));
        tabs->addTab(anim, QStringLiteral("Animation"));

        // --- Extra
        auto *ex = new QWidget;
        auto *exl = new QVBoxLayout(ex);
        extra = new QPlainTextEdit;
        extra->setPlaceholderText(QStringLiteral("\"$detailtint\" \"[1 0.9 0.8]\"   (any extra VMT lines)"));
        exl->addWidget(new QLabel(QStringLiteral("Extra lines, added inside the material:")));
        exl->addWidget(extra, 1);
        tabs->addTab(ex, QStringLiteral("Extra"));

        left->addWidget(tabs, 1);
        warn = new QLabel;
        warn->setWordWrap(true);
        warn->setStyleSheet(QStringLiteral("color:#e0823d"));
        left->addWidget(warn);
        overrideBox = new QCheckBox(QStringLiteral("Override for this model only"));
        overrideBox->setToolTip(QStringLiteral("Off: saved with the texture (assets/Textures/…/%1.bonkmat), shared by every model.\n"
                                               "On: saved in this model's .bpmdl; other models keep the shared settings.").arg(QFileInfo(imageFile).completeBaseName()));
        overrideBox->setChecked(!ov.isEmpty());
        overrideBox->setEnabled(canOverride);
        left->addWidget(overrideBox);
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults);
        left->addWidget(buttons);
        root->addLayout(left, 3);

        // --- the VMT, live and editable
        auto *right = new QVBoxLayout;
        auto *rh = new QHBoxLayout;
        rh->addWidget(new QLabel(QStringLiteral("<b>VMT</b> (edit it directly if you like)")), 1);
        backBtn = new QPushButton(QStringLiteral("Back to Generated"));
        backBtn->setToolTip(QStringLiteral("Forget your hand edits and write the VMT from the settings on the left again"));
        rh->addWidget(backBtn);
        right->addLayout(rh);
        customNote = new QLabel(QStringLiteral("Hand-edited: this text is written as is; the settings on the left no longer change it."));
        customNote->setWordWrap(true);
        customNote->setStyleSheet(QStringLiteral("color:#e0823d"));
        right->addWidget(customNote);
        preview = new QPlainTextEdit;
        preview->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
        preview->setMinimumWidth(340);
        preview->setLineWrapMode(QPlainTextEdit::NoWrap);
        preview->setTabStopDistance(QFontMetricsF(preview->font()).horizontalAdvance(QLatin1Char(' ')) * 4);
        right->addWidget(preview, 1);
        right->addWidget(hintLabel(QStringLiteral("Written into each model's materials folder at compile time. "
                                                  "A VMT you've edited in the addon folder by hand is never overwritten.")));
        root->addLayout(right, 2);

        load(p);
        for (QComboBox *c : {preset, shader, transp, envMask, bump, detail, detailMode, envMaskTex, selfillumMask, phongExpTex, pulse})
            QObject::connect(c, &QComboBox::currentIndexChanged, this, [this] { changed(); });
        QObject::connect(surf, &QComboBox::currentTextChanged, this, [this] { changed(); });
        for (QCheckBox *c : {nocull, selfillum, envmap, phong, isNormal, scroll})
            QObject::connect(c, &QCheckBox::toggled, this, [this] { changed(); });
        for (QDoubleSpinBox *s : {alphaRef, envTint, boost, exponent, detailScale, detailBlend, fps, scrollRate, scrollAngle, pulseMin, pulseMax, pulsePeriod})
            QObject::connect(s, &QDoubleSpinBox::valueChanged, this, [this] { changed(); });
        QObject::connect(extra, &QPlainTextEdit::textChanged, this, [this] { changed(); });
        QObject::connect(preview, &QPlainTextEdit::textChanged, this, [this] {
            if (loading) return;
            custom = preview->toPlainText(); // typed into the VMT: it's yours now
            customNote->show();
            backBtn->setEnabled(true);
        });
        QObject::connect(backBtn, &QPushButton::clicked, this, [this] {
            custom.clear();
            changed();
        });
        QObject::connect(preset, &QComboBox::currentIndexChanged, this, [this] { applyPreset(); });
        QObject::connect(buttons, &QDialogButtonBox::accepted, this, [this] { save(); });
        QObject::connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        QObject::connect(buttons->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this, [this] { custom.clear(); reflExtra = MatProps(); load(MatProps()); });
        resize(920, 600);
    }


public:
    /// Developer aid (screenshots): open the mask editor, act on it, grab it,
    /// apply, grab this dialog, and save as OK would. Actions, |-separated:
    /// tab:K  pick:X,Y[,add|cut]  rect:X,Y,W,H[,add|cut]  ellipse:X,Y,W,H[,add|cut]
    /// brush:X1,Y1,X2,Y2  eraser:X1,Y1,X2,Y2  undo
    void devMasks(const QString &actions, const QString &shot) {
        const QImage tex(imageFile);
        masks::Editor ed(this, key, tex, maskNow, 0);
        auto mode = [](const QString &w) { return w == QStringLiteral("add") ? masks::Add : w == QStringLiteral("cut") ? masks::Cut : masks::Replace; };
        for (const QString &a : actions.split(QLatin1Char('|'), Qt::SkipEmptyParts)) {
            const QString cmd = a.section(QLatin1Char(':'), 0, 0);
            const QStringList v = a.section(QLatin1Char(':'), 1).split(QLatin1Char(','));
            auto n = [&](int i) { return v.value(i).toDouble(); };
            if (cmd == QStringLiteral("tab")) ed.devTab(v.value(0).toInt());
            else if (cmd == QStringLiteral("pick")) ed.devPick(QPoint(int(n(0)), int(n(1))), mode(v.value(2)));
            else if (cmd == QStringLiteral("rect")) ed.devShape(masks::Rect, QRectF(n(0), n(1), n(2), n(3)), mode(v.value(4)));
            else if (cmd == QStringLiteral("ellipse")) ed.devShape(masks::Ellipse, QRectF(n(0), n(1), n(2), n(3)), mode(v.value(4)));
            else if (cmd == QStringLiteral("brush")) ed.devStroke(masks::Brush, QPointF(n(0), n(1)), QPointF(n(2), n(3)));
            else if (cmd == QStringLiteral("eraser")) ed.devStroke(masks::Eraser, QPointF(n(0), n(1)), QPointF(n(2), n(3)));
            else if (cmd == QStringLiteral("undo")) ed.devUndo();
        }
        ed.devTab(0);
        ed.show();
        for (int i = 0; i < 5; ++i) QApplication::processEvents();
        ed.grab().save(shot + QStringLiteral(".maskeditor.png"));
        ed.devApply();
        for (int k = 0; k < 3; ++k)
            if (ed.touched[k]) setMask(k, ed.result[k]);
        changed();
        findChild<QTabWidget *>()->setCurrentIndex(1);
        show();
        for (int i = 0; i < 5; ++i) QApplication::processEvents();
        grab().save(shot + QStringLiteral(".maps.png"));
        save();
    }
private:
    QString key, imageFile, pool, custom;
    QString gameTex, gameBump;
    QPushButton *reflBtn_ = nullptr;
    QStringList projectKeys_;
    MatProps reflExtra; // the Reflections… settings that have no widget here
    int framesInImage = 1;
    QComboBox *preset, *shader, *surf, *transp, *bump, *envMask, *envMaskTex, *selfillumMask, *phongExpTex, *detail, *detailMode, *pulse;
    QDoubleSpinBox *alphaRef, *envTint, *boost, *exponent, *detailScale, *detailBlend, *fps, *scrollRate, *scrollAngle, *pulseMin, *pulseMax, *pulsePeriod;
    QCheckBox *nocull, *selfillum, *envmap, *phong, *isNormal, *overrideBox, *scroll;
    QPlainTextEdit *extra, *preview;
    QLabel *warn, *framesLabel, *customNote;
    QPushButton *backBtn;
    bool loading = false;
    // masks: what's on disk, and what Edit Mask… changed (written on OK)
    QLabel *maskThumb[3], *maskInfo[3];
    QPushButton *maskClear[3];
    QImage maskNow[3];
    bool maskEdited[3] = {false, false, false};
    bool shineMasked = false;

    void showMask(int k) {
        const QImage &m = maskNow[k];
        maskThumb[k]->setPixmap(m.isNull() ? QPixmap() : QPixmap::fromImage(m.scaled(38, 38, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)));
        maskThumb[k]->setText(m.isNull() ? QStringLiteral("none") : QString());
        static const char *on[] = {"reflects where it's white", "glows where it's white", "shines where it's white"};
        static const char *off[] = {"no mask: the whole surface reflects", "no mask: the image's alpha decides", "no mask: the whole surface shines"};
        maskInfo[k]->setText(QString::fromLatin1(m.isNull() ? off[k] : on[k]) + (maskEdited[k] ? QStringLiteral(" · not saved yet") : QString()));
        maskClear[k]->setEnabled(!m.isNull());
    }

    /// A mask changed (null = removed): the settings that use it follow.
    void setMask(int k, const QImage &m) {
        maskNow[k] = m;
        maskEdited[k] = true;
        const QString mk = masks::keyFor(key, k);
        loading = true;
        if (k == masks::Reflect) {
            if (!m.isNull()) {
                envmap->setChecked(true);
                envMask->setCurrentIndex(3);
                pick(envMaskTex, mk);
            } else if (envMaskTex->currentData().toString() == mk) {
                envMask->setCurrentIndex(0);
                pick(envMaskTex, QString());
            }
        } else if (k == masks::Glow) {
            if (!m.isNull()) {
                selfillum->setChecked(true);
                pick(selfillumMask, mk);
            } else if (selfillumMask->currentData().toString() == mk) {
                pick(selfillumMask, QString());
            }
        } else {
            shineMasked = !m.isNull();
            if (shineMasked) phong->setChecked(true);
        }
        loading = false;
        showMask(k);
    }

    void editMasks(int start) {
        const QImage tex(imageFile);
        if (tex.isNull()) {
            QMessageBox::warning(this, windowTitle(), QStringLiteral("Couldn't read %1").arg(imageFile));
            return;
        }
        masks::Editor ed(this, key, tex, maskNow, start);
        if (ed.exec() != QDialog::Accepted) return;
        for (int k = 0; k < 3; ++k)
            if (ed.touched[k]) setMask(k, ed.result[k]);
        changed();
    }

    /// Write the edited masks next to the texture. False (with a message) on failure.
    bool writeMasks() {
        for (int k = 0; k < 3; ++k) {
            if (!maskEdited[k]) continue;
            if (!masks::save(imageFile, k, maskNow[k])) {
                QMessageBox::warning(this, windowTitle(), QStringLiteral("Couldn't save %1").arg(masks::fileFor(imageFile, k)));
                return false;
            }
            maskEdited[k] = false;
        }
        return true;
    }

    static void pick(QComboBox *c, const QString &k) {
        int i = c->findData(k);
        if (i < 0 && !k.isEmpty()) {
            c->addItem(k, k);
            i = c->count() - 1;
        }
        c->setCurrentIndex(i < 0 ? 0 : i);
    }

    MatProps gather() const {
        MatProps p;
        p.preset = preset->currentData().toString();
        p.shader = shader->currentData().toString();
        p.surfaceprop = surf->currentText().trimmed().toLower();
        p.transparency = transp->currentIndex();
        p.alphaRef = alphaRef->value();
        p.nocull = nocull->isChecked();
        p.selfillum = selfillum->isChecked();
        p.selfillumMask = selfillumMask->currentData().toString();
        p.bumpmap = bump->currentData().toString();
        p.isNormalMap = isNormal->isChecked();
        p.envmap = envmap->isChecked();
        p.envTint = envTint->value();
        p.envMask = envMask->currentIndex();
        p.envMaskTex = envMaskTex->currentData().toString();
        p.envColor = reflExtra.envColor;
        p.envContrast = reflExtra.envContrast;
        p.envSaturation = reflExtra.envSaturation;
        p.envAuto = p.envMask == 3 && p.envMaskTex == key + QStringLiteral("_envmask") ? reflExtra.envAuto : 0;
        p.envAutoContrast = reflExtra.envAutoContrast;
        p.phong = phong->isChecked();
        p.phongBoost = boost->value();
        p.phongExp = exponent->value();
        p.phongExpTex = phongExpTex->currentData().toString();
        p.phongMasked = shineMasked && !maskNow[masks::Shine].isNull();
        p.detail = detail->currentData().toString();
        p.detailScale = detailScale->value();
        p.detailBlend = detailBlend->value();
        p.detailMode = detailMode->currentIndex();
        p.frames = framesInImage;
        p.fps = fps->value();
        p.scroll = scroll->isChecked();
        p.scrollRate = scrollRate->value();
        p.scrollAngle = scrollAngle->value();
        p.pulse = pulse->currentIndex();
        p.pulseMin = pulseMin->value();
        p.pulseMax = pulseMax->value();
        p.pulsePeriod = pulsePeriod->value();
        p.extra = extra->toPlainText();
        p.custom = custom;
        return p;
    }

    void load(const MatProps &p) {
        loading = true;
        custom = p.custom;
        preset->setCurrentIndex(std::max(0, preset->findData(p.preset)));
        shader->setCurrentIndex(std::max(0, shader->findData(p.shader)));
        surf->setCurrentText(p.surfaceprop);
        transp->setCurrentIndex(std::clamp(p.transparency, 0, 2));
        alphaRef->setValue(p.alphaRef);
        nocull->setChecked(p.nocull);
        selfillum->setChecked(p.selfillum);
        pick(selfillumMask, p.selfillumMask);
        pick(bump, p.bumpmap);
        isNormal->setChecked(p.isNormalMap);
        envmap->setChecked(p.envmap);
        envTint->setValue(p.envTint);
        envMask->setCurrentIndex(std::clamp(p.envMask, 0, 3));
        pick(envMaskTex, p.envMaskTex);
        phong->setChecked(p.phong);
        boost->setValue(p.phongBoost);
        exponent->setValue(p.phongExp);
        pick(phongExpTex, p.phongExpTex);
        shineMasked = p.phongMasked;
        {
            QImage onDisk[3];
            masks::load(imageFile, onDisk);
            for (int k = 0; k < 3; ++k) {
                if (!maskEdited[k]) maskNow[k] = onDisk[k];
                showMask(k);
            }
        }
        pick(detail, p.detail);
        detailScale->setValue(p.detailScale);
        detailBlend->setValue(p.detailBlend);
        detailMode->setCurrentIndex(std::clamp(p.detailMode, 0, 4));
        fps->setValue(p.fps);
        scroll->setChecked(p.scroll);
        scrollRate->setValue(p.scrollRate);
        scrollAngle->setValue(p.scrollAngle);
        pulse->setCurrentIndex(std::clamp(p.pulse, 0, 2));
        pulseMin->setValue(p.pulseMin);
        pulseMax->setValue(p.pulseMax);
        pulsePeriod->setValue(p.pulsePeriod);
        extra->setPlainText(p.extra);
        loading = false;
        changed();
    }

    void applyPreset() {
        if (loading) return;
        const QString pr = preset->currentData().toString();
        loading = true;
        if (pr == QStringLiteral("monitor") || pr == QStringLiteral("sign")) {
            shader->setCurrentIndex(shader->findData(QStringLiteral("UnlitGeneric")));
        } else if (pr == QStringLiteral("glass")) {
            shader->setCurrentIndex(shader->findData(QStringLiteral("VertexLitGeneric")));
            transp->setCurrentIndex(2);
            envmap->setChecked(true);
            envTint->setValue(0.4);
            surf->setCurrentText(QStringLiteral("glass"));
        }
        loading = false;
        changed();
    }

    void changed() {
        if (loading) return;
        MatProps p = gather();
        alphaRef->setEnabled(p.transparency == 1);
        envTint->setEnabled(p.envmap);
        envMask->setEnabled(p.envmap);
        envMaskTex->setEnabled(p.envmap && p.envMask == 3);
        boost->setEnabled(p.phong);
        exponent->setEnabled(p.phong && p.phongExpTex.isEmpty());
        phongExpTex->setEnabled(p.phong);
        selfillumMask->setEnabled(p.selfillum);
        for (QWidget *w : std::initializer_list<QWidget *>{detailScale, detailBlend, detailMode}) w->setEnabled(!p.detail.isEmpty());
        for (QWidget *w : std::initializer_list<QWidget *>{scrollRate, scrollAngle}) w->setEnabled(p.scroll);
        for (QWidget *w : std::initializer_list<QWidget *>{pulseMin, pulseMax, pulsePeriod}) w->setEnabled(p.pulse != 0);
        fps->setEnabled(framesInImage > 1);
        framesLabel->setText(framesInImage > 1
                                 ? QStringLiteral("<b>%1 frames</b> (an animation imported with Import Animation). They play with AnimatedTexture.").arg(framesInImage)
                                 : QStringLiteral("A still image. To animate frames, use <b>Import Animation…</b> in the Texture Picker."));
        {
            loading = true; // showing the VMT isn't an edit
            const int pos = preview->textCursor().position();
            MatProps shown = p;
            shown.gameTex = gameTex;
            shown.gameBump = gameBump;
            const QString text = shown.vmt(key, pool);
            if (preview->toPlainText() != text) preview->setPlainText(text);
            if (preview->hasFocus()) {
                QTextCursor c = preview->textCursor();
                c.setPosition(std::min(pos, int(text.size())));
                preview->setTextCursor(c);
            }
            loading = false;
        }
        customNote->setVisible(!custom.isEmpty());
        backBtn->setEnabled(!custom.isEmpty());
        QString w;
        if (p.phong && p.bumpmap.isEmpty()) w = QStringLiteral("Shine ($phong) generally needs a normal map in Source; pick one, or it may not show.");
        else if (p.envMask == 2 && p.envmap && p.bumpmap.isEmpty()) w = QStringLiteral("The normal-map reflection mask needs a normal map.");
        else if (p.envMask == 3 && p.envmap && p.envMaskTex.isEmpty()) w = QStringLiteral("Pick a mask texture for the reflections.");
        else if (p.selfillum && p.shader != QStringLiteral("VertexLitGeneric")) w = QStringLiteral("This shader is already fullbright, so Glows does nothing.");
        else if (p.pulse == 2 && p.transparency != 2) w = QStringLiteral("Pulsing transparency needs Transparency: Translucent.");
        else if (!maskNow[masks::Shine].isNull() && !p.phong) w = QStringLiteral("There's a shine mask, but Shine ($phong) is off.");
        else if (!maskNow[masks::Shine].isNull() && (p.transparency != 0 || p.envMask == 1 || (p.selfillum && p.selfillumMask.isEmpty())))
            w = QStringLiteral("The shine mask goes in the texture's alpha, which %1 already uses: the whole surface shines.")
                    .arg(p.transparency ? QStringLiteral("transparency") : p.envMask == 1 ? QStringLiteral("the reflection mask") : QStringLiteral("Glows (without a glow mask)"));
        warn->setText(w);
        warn->setVisible(!w.isEmpty());
    }

    void save() {
        if (!writeMasks()) return;
        MatProps p = gather();
        QByteArray k = key.toUtf8();
        if (overrideBox->isChecked()) {
            QByteArray s = p.serialize().toUtf8();
            bonk_set_mat_override(k.constData(), s.constData());
        } else {
            bonk_set_mat_override(k.constData(), "");
            if (!p.saveSidecar(imageFile)) {
                QMessageBox::warning(this, windowTitle(), QStringLiteral("Couldn't save %1").arg(MatProps::sidecarFor(imageFile)));
                return;
            }
        }
        accept();
    }
};

// ------------------------------------------------------------------ textures

/// Source's own limit; anything power-of-two up to this is left alone (0.12.1: was 1024)
constexpr int kMaxTexture = 4096;

bool isPow2(int v) { return v > 0 && (v & (v - 1)) == 0; }

int nearestPow2(double v) {
    int p = 1 << int(std::lround(std::log2(std::max(1.0, v))));
    return std::clamp(p, 4, kMaxTexture);
}

bool needsResize(QSize s) { return s.width() > kMaxTexture || s.height() > kMaxTexture || !isPow2(s.width()) || !isPow2(s.height()); }

/// Fit within 4096 keeping the aspect, then each side to the nearest power of two.
QSize resizeTarget(QSize s) {
    double k = std::min(1.0, double(kMaxTexture) / std::max(s.width(), s.height()));
    return QSize(nearestPow2(s.width() * k), nearestPow2(s.height() * k));
}

/// One image in assets/Textures.
struct TexEntry {
    QString key;   // material name: cleaned relative path without extension
    QString file;  // absolute path
    QString rel;   // relative to assets/Textures, as on disk
    QString group; // first folder, or empty
    QDateTime mtime;
    QSize size;
    QIcon icon;
    bool converted = false;
    bool props = false; // has a .bonkmat
    QString vtf;        // where its VTF goes
    int frames = 1;     // an animation strip: frames stacked top to bottom
    bool linked = false;       // one of Towns & Cities' own textures, used from that addon
    QString gameTex, gameBump; // linked: its texture and normal map as the game knows them
    QSize frameSize() const { return QSize(size.width(), size.height() / std::max(1, frames)); }
};

/// The project's textures: scans assets/Textures (live, through a file
/// watcher), decodes the images for the renderer and makes swatches.
class TextureLibrary {
public:
    std::vector<TexEntry> entries;
    std::function<void()> changed;                       // the list or an image changed
    std::function<void(const QStringList &)> oversized;  // new images that need resizing (relative paths)
    std::function<void(const QStringList &)> stale;      // textures whose VTF was removed because the image changed

    TextureLibrary() {
        debounce.setSingleShot(true);
        debounce.setInterval(400);
        QObject::connect(&debounce, &QTimer::timeout, &debounce, [this] { scan(); });
        QObject::connect(&watcher, &QFileSystemWatcher::directoryChanged, &debounce, [this] { debounce.start(); });
        QObject::connect(&watcher, &QFileSystemWatcher::fileChanged, &debounce, [this] { debounce.start(); });
    }

    void setProject(const Project *p) {
        project = p;
        asked.clear();
        for (const TexEntry &e : entries) bonk_texture_remove(e.key.toUtf8().constData());
        entries.clear();
        if (!watcher.directories().isEmpty()) watcher.removePaths(watcher.directories());
        if (!watcher.files().isEmpty()) watcher.removePaths(watcher.files());
        scan();
    }

    const TexEntry *find(const QString &key) const {
        for (const TexEntry &e : entries)
            if (e.key == key) return &e;
        for (const TexEntry &e : linked)
            if (e.key == key) return &e;
        return nullptr;
    }

    // ---- Towns & Cities' own textures. They stay in that addon: Bonk keeps
    // decoded pictures of them (linkCache, shared by every project) to show
    // and paint with, and exports point at the game's own files.
    std::vector<TexEntry> linked;

    static QString linkCache() {
        return QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/tc_textures");
    }
    static QString linkThumb(const QString &key) { return linkCache() + QStringLiteral("/.thumbs/") + key + QStringLiteral(".png"); }
    static QString linkInfo(const QString &key) { return linkCache() + QLatin1Char('/') + key + QStringLiteral(".link"); }

    /// Read the cache's list (pictures load when a texture is first used).
    void scanLinked() {
        const QString root = linkCache();
        std::vector<TexEntry> next;
        QStringList found;
        if (QFileInfo::exists(root)) {
            QDirIterator it(root, {QStringLiteral("*.link")}, QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext()) found << it.next();
        }
        found.sort(Qt::CaseInsensitive);
        for (const QString &info : found) {
            TexEntry e;
            e.linked = true;
            e.file = info.chopped(5) + QStringLiteral(".png");
            QFileInfo fi(e.file);
            if (!fi.exists()) continue;
            e.rel = QDir(root).relativeFilePath(e.file);
            e.key = e.rel.chopped(4);
            e.group = e.rel.contains(QLatin1Char('/')) ? e.rel.section(QLatin1Char('/'), 0, -2) : QString();
            e.mtime = fi.lastModified();
            QFile f(info);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
            const QStringList l = QString::fromUtf8(f.readAll()).split(QLatin1Char('\n'));
            e.gameTex = l.value(0).trimmed();
            e.gameBump = l.value(1).trimmed();
            e.size = QSize(l.value(2).section(QLatin1Char(' '), 0, 0).toInt(), l.value(2).section(QLatin1Char(' '), 1, 1).toInt());
            if (e.gameTex.isEmpty()) continue;
            const TexEntry *old = nullptr;
            for (const TexEntry &o : linked)
                if (o.key == e.key) old = &o;
            if (old && old->mtime == e.mtime && !old->icon.isNull()) {
                e.icon = old->icon;
            } else {
                QImage t(linkThumb(e.key));
                if (t.isNull()) t = QImage(e.file).scaled(192, 192, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                QImage sq(192, 192, QImage::Format_ARGB32_Premultiplied);
                sq.fill(Qt::transparent);
                {
                    QPainter q(&sq);
                    q.drawImage((192 - t.width()) / 2, (192 - t.height()) / 2, t);
                }
                e.icon = QIcon(QPixmap::fromImage(sq));
                if (old && loadedLinked.contains(e.key)) loadedLinked.remove(e.key); // the picture changed: load it again
            }
            e.converted = true; // nothing to convert: the game has it already
            e.props = QFileInfo::exists(MatProps::sidecarFor(e.file));
            next.push_back(e);
        }
        const QSet<QString> was = loadedLinked;
        for (const TexEntry &o : linked) {
            bool kept = false;
            for (const TexEntry &n : next) kept |= n.key == o.key;
            if (!kept && loadedLinked.remove(o.key)) bonk_texture_remove(o.key.toUtf8().constData());
        }
        linked = std::move(next);
        for (const QString &k : was)
            if (!loadedLinked.contains(k)) ensureLoaded(k);
    }

    /// A linked texture's picture, for the views (loaded the first time it's needed).
    bool ensureLoaded(const QString &key) {
        if (loadedLinked.contains(key)) return true;
        for (const TexEntry &e : linked) {
            if (e.key != key) continue;
            if (find(key) != &e) return false; // the project has its own texture by that name
            const QImage rgba = QImage(e.file).convertToFormat(QImage::Format_RGBA8888);
            if (rgba.isNull()) return false;
            bonk_texture_set(key.toUtf8().constData(), rgba.width(), rgba.height(), rgba.constBits());
            loadedLinked.insert(key);
            return true;
        }
        return false;
    }

    QStringList groups() const {
        QStringList g;
        if (project && project->isOpen()) {
            QDirIterator it(project->texturesDir(), QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
            while (it.hasNext()) g << QDir(project->texturesDir()).relativeFilePath(it.next());
        }
        g.sort(Qt::CaseInsensitive);
        return g;
    }

    /// Rescan the folder; reload images that are new or changed.
    void scan() {
        scanLinked();
        if (!project || !project->isOpen()) {
            if (changed) changed();
            return;
        }
        const QString root = project->texturesDir();
        QDir().mkpath(root);
        std::vector<TexEntry> next;
        QStringList dirs{root}, files;
        QStringList fresh;
        QDirIterator it(root, {QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"),
                               QStringLiteral("*.PNG"), QStringLiteral("*.JPG"), QStringLiteral("*.JPEG")},
                        QDir::Files, QDirIterator::Subdirectories);
        QStringList found;
        while (it.hasNext()) found << it.next();
        found.sort(Qt::CaseInsensitive);
        bool any = false, unreadable = false;
        QStringList staleNow;
        for (const QString &path : found) {
            QFileInfo fi(path);
            TexEntry e;
            e.file = fi.absoluteFilePath();
            e.rel = QDir(root).relativeFilePath(e.file);
            QString noext = e.rel.left(e.rel.size() - fi.suffix().size() - 1);
            e.key = cleanGamePath(noext);
            e.group = e.rel.contains(QLatin1Char('/')) ? e.rel.section(QLatin1Char('/'), 0, -2) : QString();
            e.mtime = fi.lastModified();
            bool dup = false;
            for (const TexEntry &n : next) dup |= n.key == e.key;
            if (dup) continue;
            const TexEntry *old = find(e.key);
            if (old && old->linked) {
                // the project's own texture takes the name over
                if (loadedLinked.remove(e.key)) bonk_texture_remove(e.key.toUtf8().constData());
                old = nullptr;
            }
            if (QFileInfo::exists(MatProps::sidecarFor(e.file))) e.frames = std::max(1, MatProps::loadSidecar(e.file).frames);
            if (old && old->file == e.file && old->mtime == e.mtime && old->frames == e.frames) {
                e.size = old->size;
                e.icon = old->icon;
            } else {
                QImage img(e.file);
                if (img.isNull()) {
                    unreadable = true; // probably still being copied: look again shortly
                    continue;
                }
                e.size = img.size();
                QImage rgba = img.convertToFormat(QImage::Format_RGBA8888);
                bonk_texture_set(e.key.toUtf8().constData(), rgba.width(), rgba.height(), rgba.constBits());
                // square swatch, the image centered in it with its aspect kept
                QImage sq(192, 192, QImage::Format_ARGB32_Premultiplied);
                sq.fill(Qt::transparent);
                {
                    // an animation shows its first frame, with a film-strip mark
                    const QImage first = e.frames > 1 ? img.copy(0, 0, img.width(), img.height() / e.frames) : img;
                    QImage t = first.scaled(192, 192, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    QPainter q(&sq);
                    q.drawImage((192 - t.width()) / 2, (192 - t.height()) / 2, t);
                    if (e.frames > 1) {
                        q.setRenderHint(QPainter::Antialiasing);
                        q.setPen(Qt::NoPen);
                        q.setBrush(QColor(0, 0, 0, 170));
                        // bottom right: the bottom-left corner is the material-properties dot
                        q.drawRoundedRect(QRectF(112, 150, 74, 36), 6, 6);
                        QFont f = smoothFont();
                        f.setPixelSize(22);
                        f.setBold(true);
                        q.setFont(f);
                        // a drawn play triangle (fonts don't all have ▶), then the frame count
                        q.setBrush(Qt::white);
                        q.drawPolygon(QPolygonF({QPointF(121, 159), QPointF(121, 177), QPointF(136, 168)}));
                        q.setPen(Qt::white);
                        q.drawText(QRectF(138, 150, 46, 36), Qt::AlignVCenter | Qt::AlignLeft, QString::number(e.frames));
                    }
                }
                e.icon = QIcon(QPixmap::fromImage(sq));
                any = true;
                if (needsResize(e.frames > 1 ? e.frameSize() : e.size) && !asked.contains(e.file)) fresh << e.rel;
            }
            e.vtf = vtfPath(e.key);
            QFileInfo vi(e.vtf);
            if (vi.exists() && vi.lastModified() < e.mtime) {
                // the image changed after it was converted: that VTF is stale
                QFile::remove(e.vtf);
                staleNow << e.key;
            }
            // colours use Towns & Cities' own tinted materials: nothing to convert
            e.converted = e.key.startsWith(QStringLiteral("colors/")) || QFileInfo::exists(e.vtf);
            e.props = QFileInfo::exists(MatProps::sidecarFor(e.file));
            files << e.file;
            next.push_back(e);
        }
        for (const TexEntry &o : entries) {
            bool kept = false;
            for (const TexEntry &n : next) kept |= n.key == o.key;
            if (!kept) {
                bonk_texture_remove(o.key.toUtf8().constData());
                any = true;
            }
        }
        if (next.size() != entries.size()) any = true;
        entries = std::move(next);
        QDirIterator di(root, QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
        while (di.hasNext()) dirs << di.next();
        // keep the watcher in step with the folders and files
        QStringList wd = watcher.directories(), wf = watcher.files();
        for (const QString &d : wd) if (!dirs.contains(d)) watcher.removePath(d);
        for (const QString &f : wf) if (!files.contains(f)) watcher.removePath(f);
        for (const QString &d : dirs) if (!wd.contains(d)) watcher.addPath(d);
        for (const QString &f : files) if (!wf.contains(f)) watcher.addPath(f);
        // paused (an import is writing files) or the setting is off: no question now
        if (paused || !askResize) fresh.clear();
        for (const QString &r : fresh) asked.insert(root + QLatin1Char('/') + r);
        if (unreadable && retries < 5) {
            ++retries;
            debounce.start(1000);
        } else {
            retries = 0;
            if (!debounce.isActive()) debounce.setInterval(400);
        }
        if (changed) changed();
        (void)any;
        if (!fresh.isEmpty() && oversized) oversized(fresh);
        if (!staleNow.isEmpty() && stale) stale(staleNow);
    }

    /// Resize an image in place; the original moves to assets/Original Textures.
    bool resize(const QString &rel, QString *err) {
        const QString src = project->texturesDir() + QLatin1Char('/') + rel;
        QImage img(src);
        if (img.isNull()) {
            *err = QStringLiteral("Couldn't read %1").arg(rel);
            return false;
        }
        QSize t = resizeTarget(img.size());
        QImage out = img.scaled(t, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        QString dest = project->originalsDir() + QLatin1Char('/') + rel;
        QDir().mkpath(QFileInfo(dest).absolutePath());
        if (QFileInfo::exists(dest)) {
            QFileInfo di(dest);
            for (int n = 2;; ++n) {
                QString c = di.absolutePath() + QLatin1Char('/') + di.completeBaseName() + QStringLiteral(" (%1).").arg(n) + di.suffix();
                if (!QFileInfo::exists(c)) { dest = c; break; }
            }
        }
        if (!QFile::rename(src, dest)) {
            if (!QFile::copy(src, dest) || !QFile::remove(src)) {
                *err = QStringLiteral("Couldn't move %1 to Original Textures").arg(rel);
                return false;
            }
        }
        if (!out.save(src, nullptr, 95)) {
            *err = QStringLiteral("Couldn't save the resized %1").arg(rel);
            QFile::rename(dest, src);
            return false;
        }
        return true;
    }

    void rescanSoon() { debounce.start(); }

    QString vtfPath(const QString &key) const {
        return project->addonDir() + QLatin1Char('/') + project->texturePool + QLatin1Char('/') + key + QStringLiteral(".vtf");
    }

    /// Convert one texture to VTF (using its material properties for the
    /// normal-map / alpha-test flags). Returns an error message or "".
    QString convert(const TexEntry &e) {
        QImage img(e.file);
        if (img.isNull()) return QStringLiteral("Couldn't read %1").arg(e.rel);
        QImage rgba = img.convertToFormat(QImage::Format_RGBA8888);
        MatProps p = MatProps::loadSidecar(e.file);
        int flags = (p.isNormalMap ? 1 : 0) | (p.transparency == 1 ? 2 : 0);
        if (p.phongMasked && p.phong && p.transparency == 0 && p.envMask != 1 && !(p.selfillum && p.selfillumMask.isEmpty())) rgba = masks::withShineAlpha(rgba, e.file);
        QByteArray path = rustPath(e.vtf.isEmpty() ? vtfPath(e.key) : e.vtf);
        if (p.frames > 1) {
            // an animation strip: one VTF frame per strip cell (AnimatedTexture)
            const int fh = rgba.height() / p.frames;
            if (fh < 1 || bonk_write_vtf_frames(path.constData(), rgba.width(), fh, p.frames, rgba.constBits(), flags) != 0)
                return fh < 1 ? QStringLiteral("the animation's frames are too small") : QString::fromUtf8(bonk_last_error());
            return QString();
        }
        if (bonk_write_vtf(path.constData(), rgba.width(), rgba.height(), rgba.constBits(), flags) != 0)
            return QString::fromUtf8(bonk_last_error());
        return QString();
    }

    bool hasProject() const { return project && project->isOpen(); }

    /// Ask about resizing these files again (they were just imported or replaced).
    void forget(const QStringList &files) {
        for (const QString &f : files) asked.remove(QFileInfo(f).absoluteFilePath());
    }

    /// Never ask about these (textures that came from a working Source game or addon).
    void markAsked(const QStringList &files) {
        for (const QString &f : files) asked.insert(QFileInfo(f).absoluteFilePath());
    }

    /// Hold the watcher's scans while an import writes many files; resuming
    /// scans once, so a batch gets (at most) one question.
    void pauseScans(bool on) {
        paused = on;
        watcher.blockSignals(on);
        if (on) debounce.stop();
        else scan();
    }

    bool askResize = true;

private:
    const Project *project = nullptr;
    QFileSystemWatcher watcher;
    QTimer debounce;
    QSet<QString> asked; // files already offered a resize this session
    QSet<QString> loadedLinked; // linked textures whose pictures the views have
    bool paused = false;
    int retries = 0;
};

/// Swatch grid; Ctrl+wheel zooms. Swatches can be dragged onto folder tiles;
/// files dragged in from outside are handed to the picker.
class SwatchList : public QListWidget {
public:
    std::function<void(int)> zoomBy;
    std::function<bool(const QMimeData *)> extEnter;
    std::function<void()> extLeave;
    std::function<void(const QMimeData *)> extDrop;
    std::function<void(const QString &key, const QString &folder)> moveInto;
    std::function<bool(QKeyEvent *)> keys;

protected:
    void wheelEvent(QWheelEvent *e) override {
        if ((e->modifiers() & Qt::ControlModifier) && zoomBy) {
            int d = e->angleDelta().y();
            if (d) zoomBy(d > 0 ? 16 : -16);
            e->accept();
            return;
        }
        QListWidget::wheelEvent(e);
    }
    void keyPressEvent(QKeyEvent *e) override {
        if (keys && keys(e)) return;
        QListWidget::keyPressEvent(e);
    }
    /// With the swatch grid focused, its own Cut / Copy / Paste / Delete / F2
    /// (texture files) win over the Edit menu's (brushes, layers).
    bool event(QEvent *e) override {
        if (e->type() == QEvent::ShortcutOverride) {
            auto *k = static_cast<QKeyEvent *>(e);
            if (k->matches(QKeySequence::Cut) || k->matches(QKeySequence::Copy) || k->matches(QKeySequence::Paste) ||
                k->matches(QKeySequence::Delete) || k->key() == Qt::Key_F2) {
                e->accept();
                return true;
            }
        }
        return QListWidget::event(e);
    }
    QListWidgetItem *folderAt(const QPoint &pos) const {
        QListWidgetItem *it = itemAt(pos);
        return it && it->data(Qt::UserRole + 1).toInt() == 4 ? it : nullptr;
    }
    void dragEnterEvent(QDragEnterEvent *e) override {
        if (e->source() == this) {
            e->acceptProposedAction();
            return;
        }
        if (extEnter && extEnter(e->mimeData())) e->acceptProposedAction();
        else e->ignore();
    }
    void dragMoveEvent(QDragMoveEvent *e) override {
        if (e->source() == this) {
            QListWidgetItem *f = folderAt(e->position().toPoint());
            if (f) {
                setCurrentItem(f, QItemSelectionModel::NoUpdate);
                e->setDropAction(Qt::MoveAction);
                e->accept();
            } else {
                e->ignore();
            }
            return;
        }
        e->acceptProposedAction();
    }
    void dragLeaveEvent(QDragLeaveEvent *e) override {
        if (extLeave) extLeave();
        QListWidget::dragLeaveEvent(e);
    }
    void dropEvent(QDropEvent *e) override {
        if (e->source() == this) {
            QListWidgetItem *f = folderAt(e->position().toPoint());
            const QString key = dragKey;
            if (f && !key.isEmpty() && moveInto) {
                const QString folder = f->data(Qt::UserRole).toString();
                QTimer::singleShot(0, this, [this, key, folder] { moveInto(key, folder); });
            }
            e->setDropAction(Qt::IgnoreAction); // we move the file ourselves
            e->accept();
            return;
        }
        if (extDrop) extDrop(e->mimeData());
        e->acceptProposedAction();
    }
    void startDrag(Qt::DropActions actions) override {
        QListWidgetItem *it = currentItem();
        dragKey = it && it->data(Qt::UserRole + 1).toInt() == 1 ? it->data(Qt::UserRole).toString() : QString();
        if (dragKey.isEmpty()) return;
        QListWidget::startDrag(actions);
    }

private:
    QString dragKey;
};

/// Dockable texture picker: built-in materials plus the project's textures.
/// Clicking a swatch makes it the current texture (and, by default, switches
/// to Face Select & Paint so right-click paints it). Double-click opens the
/// texture's Material Properties. While Face Select & Paint is on, the Face
/// section below the swatches edits the selected faces' alignment.
class TexturePicker : public QWidget {
public:
    std::function<void(unsigned)> changed;  // editor flags to handle (repaint etc.)
    std::function<void()> importReq;        // Import… pressed
    std::function<void()> animReq;          // Import Animation… pressed
    std::function<void(const QStringList &, const QString &)> dropped; // paths, group ("" = ask)
    std::function<void()> switchToFace;     // swatch clicked outside Face Select & Paint
    std::function<void(const QStringList &)> convertReq; // keys to convert ([] = all)
    std::function<QSet<QString>()> otherModelKeys;        // textures only the project's other models use
    std::function<void(const QString &)> propertiesReq;   // double-clicked a project texture
    /// File operations for the main window: op is cut / copy / paste / move /
    /// rename / delete / newfolder / renamefolder / deletefolder / color;
    /// keys are material names, arg a folder (relative to assets/Textures)
    std::function<void(const QString &op, const QStringList &keys, const QString &arg)> fileReq;
    /// Towns & Cities' own textures: "sync" (the view was opened), "refresh", "find" (choose the addon's folder)
    std::function<void(const QString &op)> tcReq;
    QString tcNote; // why there's nothing to show (no addon found…)
    bool canPaste = false;
    bool applyOnClick = false;
    bool switchOnClick = true;

    explicit TexturePicker(TextureLibrary *library, QWidget *parent = nullptr) : QWidget(parent), lib(library) {
        auto *v = new QVBoxLayout(this);
        v->setContentsMargins(8, 6, 8, 8);
        v->setSpacing(6);

        // "Propper'd" banner for textures whose VTF went stale
        banner = new QFrame;
        banner->setStyleSheet(QStringLiteral("QFrame { background:#f2c94c; color:#3a2c00; border-radius:5px; } QLabel { background:transparent; color:#3a2c00; }"));
        auto *bv = new QVBoxLayout(banner);
        bv->setContentsMargins(8, 6, 6, 6);
        bv->setSpacing(4);
        bannerText = new QLabel;
        bannerText->setWordWrap(true);
        bv->addWidget(bannerText);
        auto *bl = new QHBoxLayout;
        bl->addStretch(1);
        auto *bconv = new QPushButton(QStringLiteral("Convert Now"));
        auto *bx = new QPushButton(QStringLiteral("Later"));
        bl->addWidget(bconv);
        bl->addWidget(bx);
        bv->addLayout(bl);
        banner->hide();
        v->addWidget(banner);
        QObject::connect(bx, &QPushButton::clicked, this, [this] { staleKeys.clear(); banner->hide(); });
        QObject::connect(bconv, &QPushButton::clicked, this, [this] {
            QStringList k = staleKeys;
            staleKeys.clear();
            banner->hide();
            if (convertReq) convertReq(k);
        });

        target = new QLabel;
        target->setWordWrap(true);
        v->addWidget(target);
        filter = new QLineEdit;
        filter->setPlaceholderText(QStringLiteral("Filter materials…"));
        filter->setClearButtonEnabled(true);
        group = new QComboBox;
        group->addItem(QStringLiteral("Folders"), QStringLiteral("#"));
        group->addItem(QStringLiteral("All textures"), QStringLiteral("*"));
        group->addItem(QStringLiteral("Built-in"), QStringLiteral("@"));
        group->addItem(QStringLiteral("Towns & Cities"), QStringLiteral("&"));
        group->setToolTip(QStringLiteral("Folders: browse assets/Textures like a file manager (folders become materials/ folders)\n"
                                         "All textures: everything in one grid\n"
                                         "Towns & Cities: the game addon's own textures, used straight from it (nothing is copied)"));
        auto *fr = new QHBoxLayout;
        fr->addWidget(filter, 3);
        fr->addWidget(group, 2);
        v->addLayout(fr);
        thisModelOnly = new QCheckBox(QStringLiteral("Hide other models' textures"));
        thisModelOnly->setToolTip(QStringLiteral("Leaves out textures that only the project's other models use (ones this model uses stay),\n"
                                                 "and textures in the models/ folder (Source's materials/models: other models' skins)."));
        thisModelOnly->setChecked(QSettings().value("picker/thisModelOnly", false).toBool());
        QObject::connect(thisModelOnly, &QCheckBox::toggled, this, [this](bool on) {
            QSettings().setValue("picker/thisModelOnly", on);
            rebuild();
        });
        v->addWidget(thisModelOnly);
        crumbs = new QLabel;
        crumbs->setTextFormat(Qt::RichText);
        crumbs->setTextInteractionFlags(Qt::LinksAccessibleByMouse);
        crumbs->setWordWrap(true);
        v->addWidget(crumbs);
        QObject::connect(crumbs, &QLabel::linkActivated, this, [this](const QString &link) {
            if (link.startsWith(QStringLiteral("tc:"))) {
                tcDir = link.mid(3);
                rebuild();
                return;
            }
            enter(link == QStringLiteral("/") ? QString() : link);
        });
        list = new SwatchList;
        list->setViewMode(QListView::IconMode);
        list->setResizeMode(QListView::Adjust);
        list->setMovement(QListView::Static);
        list->setWrapping(true);
        list->setUniformItemSizes(true);
        list->setWordWrap(true);
        list->setTextElideMode(Qt::ElideMiddle);
        list->setSpacing(4);
        list->setSelectionMode(QAbstractItemView::SingleSelection);
        list->setFocusPolicy(Qt::ClickFocus); // for Ctrl+X / C / V, Delete, F2, Backspace
        list->setDragEnabled(true);
        list->setDragDropMode(QAbstractItemView::DragDrop);
        list->setDefaultDropAction(Qt::MoveAction);
        list->setAcceptDrops(true);
        list->viewport()->setAcceptDrops(true);
        list->extEnter = [this](const QMimeData *m) { return beginDrop(m); };
        list->extLeave = [this] { endDrop(); };
        list->extDrop = [this](const QMimeData *m) { finishDrop(m); };
        list->moveInto = [this](const QString &key, const QString &folder) { if (fileReq) fileReq(QStringLiteral("move"), {key}, folder); };
        list->keys = [this](QKeyEvent *e) { return listKey(e); };
        list->setContextMenuPolicy(Qt::CustomContextMenu);
        list->setMinimumHeight(gCompact ? 120 : 170);
        setAcceptDrops(true);
        v->addWidget(list, 1);
        auto *zr = new QHBoxLayout;
        zr->addWidget(new QLabel(QStringLiteral("Zoom")));
        zoom = new QSlider(Qt::Horizontal);
        zoom->setRange(32, 192);
        zoom->setValue(QSettings().value("picker/zoom", gCompact ? lowOr(48, 40) : 64).toInt());
        zoom->setToolTip(QStringLiteral("Swatch size (Ctrl+wheel over the swatches)"));
        zr->addWidget(zoom, 1);
        v->addLayout(zr);
        current = new QLabel;
        current->setWordWrap(true);
        v->addWidget(current);
        auto *br = new QGridLayout;
        br->setSpacing(4);
        applyBtn = new QPushButton(QStringLiteral("Apply"));
        applyBtn->setToolTip(QStringLiteral("Put the current texture on the selected faces, or on every face of the selected brushes"));
        auto *importBtn = new QPushButton(QStringLiteral("Import…"));
        importBtn->setToolTip(QStringLiteral("Copy PNG / JPG files into the project's assets/Textures (or drop them here)"));
        convertBtn = new QPushButton(QStringLiteral("Convert All"));
        convertBtn->setToolTip(QStringLiteral("Convert every texture that isn't converted yet to VTF\n(into addon/<project>/<texture pool>)"));
        auto *animBtn = new QPushButton(QStringLiteral("Import Animation…"));
        animBtn->setToolTip(QStringLiteral("Make an animated texture: pick several images (its frames, in name order),\n"
                                           "one sprite sheet, or a GIF. It plays in the 3D view and in game (AnimatedTexture)."));
        QObject::connect(animBtn, &QPushButton::clicked, this, [this] { if (animReq) animReq(); });
        br->addWidget(applyBtn, 0, 0);
        br->addWidget(importBtn, 0, 1);
        br->addWidget(animBtn, 1, 0, 1, 2);
        br->addWidget(convertBtn, 2, 0, 1, 2);
        v->addLayout(br);

        buildFaceSection(v);

        hint = hintLabel(QString());
        v->addWidget(hint);
        if (gCompact) hint->hide(); // compact: the help lives in tooltips

        setZoom(zoom->value());
        QObject::connect(zoom, &QSlider::valueChanged, this, [this](int z) { setZoom(z); });
        list->zoomBy = [this](int d) { zoom->setValue(zoom->value() + d); };
        QObject::connect(filter, &QLineEdit::textChanged, this, [this] { rebuild(); });
        QObject::connect(group, &QComboBox::currentIndexChanged, this, [this] {
            if (group->currentData().toString() == QStringLiteral("&") && tcReq) tcReq(QStringLiteral("sync"));
            rebuild();
        });
        QObject::connect(list, &QListWidget::itemClicked, this, [this](QListWidgetItem *it) {
            const int kind = it->data(Qt::UserRole + 1).toInt();
            if (kind == 2) {
                if (importReq) importReq();
                return;
            }
            if (kind == 3) {
                if (fileReq) fileReq(QStringLiteral("colour"), {}, dir);
                return;
            }
            if (kind == 4 || kind == 5) return; // folders open on double-click
            if (kind == 7) {
                if (tcReq) tcReq(QStringLiteral("find"));
                return;
            }
            choose(it);
            if (switchOnClick && tool != 6 && switchToFace) switchToFace();
            if (applyOnClick) applyCurrent();
        });
        QObject::connect(list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *it) {
            int kind = it->data(Qt::UserRole + 1).toInt();
            if (kind == 4) {
                enter(it->data(Qt::UserRole).toString());
            } else if (kind == 5) {
                tcDir = it->data(Qt::UserRole).toString();
                rebuild();
            } else if (kind == 1 || kind == 6) {
                if (propertiesReq) propertiesReq(it->data(Qt::UserRole).toString());
            } else if (kind == 0) {
                choose(it);
                applyCurrent();
            }
        });
        QObject::connect(list, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
            QListWidgetItem *it = list->itemAt(pos);
            const int kind = it ? it->data(Qt::UserRole + 1).toInt() : -1;
            QMenu m;
            auto file = [this](const QString &op, const QStringList &k, const QString &a) { if (fileReq) fileReq(op, k, a); };
            if (kind == 1) {
                const QString key = it->data(Qt::UserRole).toString();
                const TexEntry *e = lib->find(key);
                if (!e) return;
                const bool colour = key.startsWith(QStringLiteral("colors/"));
                m.addAction(colour ? QStringLiteral("Color Finish…") : QStringLiteral("Material Properties…"), [this, key] { if (propertiesReq) propertiesReq(key); });
                if (!colour) m.addAction(QStringLiteral("Reflections…"), [file, key] { file(QStringLiteral("reflections"), {key}, QString()); });
                m.addAction(QStringLiteral("Select Faces Using This"), [this, key] { selectUsing(key); });
                m.addAction(QStringLiteral("Replace This Texture…"), [this, key] { replaceDialog(key); });
                // colours never become VTFs: Towns & Cities tints its own material with them
                if (!colour) m.addAction(e->converted ? QStringLiteral("Convert Again") : QStringLiteral("Convert to VTF"), [this, key] { if (convertReq) convertReq({key}); });
                m.addSeparator();
                m.addAction(QStringLiteral("Cut"), [file, key] { file(QStringLiteral("cut"), {key}, QString()); })->setShortcut(QKeySequence::Cut);
                m.addAction(QStringLiteral("Copy"), [file, key] { file(QStringLiteral("copy"), {key}, QString()); })->setShortcut(QKeySequence::Copy);
                m.addAction(QStringLiteral("Move to Folder…"), [file, key] { file(QStringLiteral("moveto"), {key}, QString()); });
                m.addAction(QStringLiteral("Rename…"), [file, key] { file(QStringLiteral("rename"), {key}, QString()); })->setShortcut(QKeySequence(Qt::Key_F2));
                m.addAction(QStringLiteral("Delete…"), [file, key] { file(QStringLiteral("delete"), {key}, QString()); })->setShortcut(QKeySequence::Delete);
                m.addSeparator();
                const QString path = e->file;
                m.addAction(QStringLiteral("Show in Folder"), [path] { QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(path).absolutePath())); });
            } else if (kind == 6) {
                const QString key = it->data(Qt::UserRole).toString();
                m.addAction(QStringLiteral("Material Properties…"), [this, key] { if (propertiesReq) propertiesReq(key); });
                m.addAction(QStringLiteral("Select Faces Using This"), [this, key] { selectUsing(key); });
                m.addAction(QStringLiteral("Replace This Texture…"), [this, key] { replaceDialog(key); });
                m.addSeparator();
                m.addAction(QStringLiteral("Refresh from Towns & Cities"), [this] { if (tcReq) tcReq(QStringLiteral("refresh")); });
                m.addAction(QStringLiteral("Choose the Towns & Cities Folder…"), [this] { if (tcReq) tcReq(QStringLiteral("find")); });
            } else if (group->currentData().toString() == QStringLiteral("&")) {
                if (kind == 5) {
                    const QString folder = it->data(Qt::UserRole).toString();
                    m.addAction(QStringLiteral("Open"), [this, folder] { tcDir = folder; rebuild(); });
                    m.addSeparator();
                }
                m.addAction(QStringLiteral("Refresh from Towns & Cities"), [this] { if (tcReq) tcReq(QStringLiteral("refresh")); });
                m.addAction(QStringLiteral("Choose the Towns & Cities Folder…"), [this] { if (tcReq) tcReq(QStringLiteral("find")); });
            } else if (kind == 4) {
                const QString folder = it->data(Qt::UserRole).toString();
                m.addAction(QStringLiteral("Open"), [this, folder] { enter(folder); });
                QAction *pa = m.addAction(QStringLiteral("Paste Into"), [file, folder] { file(QStringLiteral("paste"), {}, folder); });
                pa->setEnabled(canPaste);
                m.addAction(QStringLiteral("Rename Folder…"), [file, folder] { file(QStringLiteral("renamefolder"), {}, folder); });
                m.addAction(QStringLiteral("Delete Folder…"), [file, folder] { file(QStringLiteral("deletefolder"), {}, folder); });
            } else {
                if (!lib->hasProject()) return;
                m.addAction(QStringLiteral("New Folder…"), [file, this] { file(QStringLiteral("newfolder"), {}, dir); });
                QAction *pa = m.addAction(QStringLiteral("Paste"), [file, this] { file(QStringLiteral("paste"), {}, dir); });
                pa->setEnabled(canPaste);
                pa->setShortcut(QKeySequence::Paste);
                m.addSeparator();
                m.addAction(QStringLiteral("New Color…"), [file, this] { file(QStringLiteral("colour"), {}, dir); });
                m.addAction(QStringLiteral("Import…"), [this] { if (importReq) importReq(); });
            }
            m.exec(list->viewport()->mapToGlobal(pos));
        });
        QObject::connect(applyBtn, &QPushButton::clicked, this, [this] { applyCurrent(); });
        QObject::connect(importBtn, &QPushButton::clicked, this, [this] { if (importReq) importReq(); });
        QObject::connect(convertBtn, &QPushButton::clicked, this, [this] { if (convertReq) convertReq({}); });
        rebuild();
    }

    /// Open the Towns & Cities view (at one of its folders).
    void showTc(const QString &folder = QString()) {
        group->setCurrentIndex(group->findData(QStringLiteral("&")));
        if (!folder.isEmpty()) {
            tcDir = folder;
            rebuild();
        }
    }

    /// The folder being browsed (relative to assets/Textures; "" = top).
    QString folder() const { return dir; }

    void enter(const QString &d) {
        dir = d;
        if (group->currentData().toString() != QStringLiteral("#")) {
            QSignalBlocker b(group);
            group->setCurrentIndex(0);
        }
        rebuild();
    }

    /// Rebuild the swatches from the library.
    void rebuild() {
        const QString mode = group->currentData().toString();
        const QString f = filter->text().trimmed().toLower();
        const bool browse = mode == QStringLiteral("#") && f.isEmpty();
        const QStringList folders = lib->groups();
        if (!dir.isEmpty() && !folders.contains(dir)) dir.clear(); // it went away
        // breadcrumb
        if (browse && lib->hasProject()) {
            QString html = QStringLiteral("<a href='/'>Textures</a>");
            QString acc;
            for (const QString &part : dir.split(QLatin1Char('/'), Qt::SkipEmptyParts)) {
                acc = acc.isEmpty() ? part : acc + QLatin1Char('/') + part;
                html += QStringLiteral(" › <a href='%1'>%2</a>").arg(acc.toHtmlEscaped(), part.toHtmlEscaped());
            }
            crumbs->setText(html);
            crumbs->show();
        } else {
            crumbs->hide();
        }

        list->clear();
        thisModelOnly->setVisible(mode != QStringLiteral("&"));
        if (mode == QStringLiteral("&")) {
            rebuildTc(f);
            return;
        }
        const QSet<QString> others = thisModelOnly->isChecked() && otherModelKeys ? otherModelKeys() : QSet<QString>();
        auto otherModels = [&](const QString &key) {
            return thisModelOnly->isChecked() && (others.contains(key) || key.startsWith(QStringLiteral("models/")));
        };
        const bool showBuiltins = mode == QStringLiteral("@") || mode == QStringLiteral("*") || (browse && dir.isEmpty()) ||
                                  (!f.isEmpty() && (QStringLiteral("nodraw").contains(f)));
        if (showBuiltins) {
            addItem(QStringLiteral("nodraw"), QStringLiteral("tools/toolsnodraw"), builtinIcon(true),
                    QStringLiteral("nodraw (tools/toolsnodraw)\nNever rendered: for faces nobody will see"), QStringLiteral("@"));
        }
        if (browse) {
            for (const QString &g : folders) {
                const QString parent = g.contains(QLatin1Char('/')) ? g.section(QLatin1Char('/'), 0, -2) : QString();
                if (parent != dir) continue;
                int n = 0;
                for (const TexEntry &e : lib->entries) n += (e.group == g || e.group.startsWith(g + QLatin1Char('/'))) && !otherModels(e.key);
                if (n == 0 && thisModelOnly->isChecked()) continue; // only other models' textures in there
                auto *it = new QListWidgetItem(folderIcon(), g.section(QLatin1Char('/'), -1));
                it->setData(Qt::UserRole, g);
                it->setData(Qt::UserRole + 1, 4);
                it->setData(Qt::UserRole + 2, QStringLiteral("@folder"));
                it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDropEnabled);
                it->setToolTip(QStringLiteral("%1/ — %2 texture%3\nDouble-click to open; drag swatches onto it to move them; right-click for more")
                                   .arg(g).arg(n).arg(n == 1 ? QString() : QStringLiteral("s")));
                list->addItem(it);
            }
        }
        int unconverted = 0;
        for (const TexEntry &e : lib->entries) {
            unconverted += !e.converted;
            if (mode == QStringLiteral("@") && f.isEmpty()) continue;
            if (otherModels(e.key)) continue;
            if (masks::isMaskKey(e.key)) continue; // made in the mask editor: shown on their texture's Maps tab
            if (browse && e.group != dir) continue;
            if (!f.isEmpty() && !e.key.contains(f) && !QFileInfo(e.rel).completeBaseName().toLower().contains(f)) continue;
            const bool over = !QString::fromUtf8(bonk_mat_override(e.key.toUtf8().constData())).isEmpty();
            QString tip = QStringLiteral("%1\n%2 × %3 · assets/Textures/%4").arg(e.key).arg(e.size.width()).arg(e.size.height()).arg(e.rel);
            if (needsResize(e.size)) tip += QStringLiteral("\nNot a power of two (or over 4096): Source needs it resized");
            const bool colour = e.key.startsWith(QStringLiteral("colors/"));
            if (colour) {
                // Towns & Cities colours tint one of its own materials: no VTF, no VMT
                QString fin = MatProps::loadSidecar(e.file).finish;
                if (fin.isEmpty()) fin = QStringLiteral("paint");
                for (const auto &c : tcChoices(QStringLiteral("finish")))
                    if (c.first == fin) fin = c.second;
                tip = QStringLiteral("%1\nTowns & Cities color, finish: %2").arg(e.key, fin);
                tip += QStringLiteral("\nTints T&C's own material in game: no VTF or VMT is made");
                if (over) tip += QStringLiteral("\nThis model uses its own finish");
                tip += QStringLiteral("\nDouble-click: choose the finish · right-click: more · drag onto a folder to move");
            } else {
                tip += e.converted ? QStringLiteral("\nConverted to VTF") : QStringLiteral("\nNot converted to VTF yet");
                if (e.props) tip += QStringLiteral("\nHas material properties");
                if (over) tip += QStringLiteral("\nThis model overrides its properties");
                tip += QStringLiteral("\nDouble-click: Material Properties · right-click: more · drag onto a folder to move");
            }
            addItem(QFileInfo(e.rel).completeBaseName(), e.key, badged(e.icon, !e.converted, e.props || over), tip, e.group);
        }
        if (mode != QStringLiteral("@") && f.isEmpty()) {
            auto *col = new QListWidgetItem(colourIcon(), QStringLiteral("Color"));
            col->setData(Qt::UserRole + 1, 3);
            col->setData(Qt::UserRole + 2, QStringLiteral("@add"));
            col->setFlags(Qt::ItemIsEnabled);
            col->setToolTip(QStringLiteral("A solid color: in Towns & Cities it tints one of its own materials (paint, metal, wood…),\n"
                                           "like the built-in furniture, so it needs no VTF. Double-click it to choose the finish."));
            list->addItem(col);
            auto *add = new QListWidgetItem(addIcon(), QStringLiteral("Import"));
            add->setData(Qt::UserRole + 1, 2);
            add->setData(Qt::UserRole + 2, QStringLiteral("@add"));
            add->setFlags(Qt::ItemIsEnabled);
            add->setToolTip(QStringLiteral("Import PNG / JPG files into this folder, or drop them onto the picker"));
            list->addItem(add);
        }
        convertBtn->setEnabled(lib->hasProject() && !lib->entries.empty());
        convertBtn->setText(unconverted ? QStringLiteral("Convert All (%1)").arg(unconverted) : QStringLiteral("Convert All"));
        syncCurrent();
    }

    /// The Towns & Cities view: that addon's textures, by its own folders.
    /// They can be painted with and given material properties, not moved or
    /// renamed (they belong to the addon).
    void rebuildTc(const QString &f) {
        convertBtn->setEnabled(false);
        convertBtn->setText(QStringLiteral("Convert All"));
        QStringList folders;
        for (const TexEntry &e : lib->linked)
            for (QString g = e.group; !g.isEmpty(); g = g.contains(QLatin1Char('/')) ? g.section(QLatin1Char('/'), 0, -2) : QString())
                if (!folders.contains(g)) folders << g;
        folders.sort(Qt::CaseInsensitive);
        if (!tcDir.isEmpty() && !folders.contains(tcDir)) tcDir.clear();
        // the one top folder (st_homeconstruct) isn't worth a click
        if (tcDir.isEmpty() && !tcEntered && folders.contains(QStringLiteral("st_homeconstruct"))) tcDir = QStringLiteral("st_homeconstruct");
        tcEntered = tcEntered || !lib->linked.empty();
        const bool browse = f.isEmpty();
        if (browse) {
            QString html = QStringLiteral("<a href='tc:'>Towns &amp; Cities</a>");
            QString acc;
            for (const QString &part : tcDir.split(QLatin1Char('/'), Qt::SkipEmptyParts)) {
                acc = acc.isEmpty() ? part : acc + QLatin1Char('/') + part;
                html += QStringLiteral(" › <a href='tc:%1'>%2</a>").arg(acc.toHtmlEscaped(), part.toHtmlEscaped());
            }
            crumbs->setText(html);
            crumbs->show();
        } else {
            crumbs->hide();
        }
        if (lib->linked.empty()) {
            auto *add = new QListWidgetItem(addIcon(), QStringLiteral("Find Towns & Cities"));
            add->setData(Qt::UserRole + 1, 7);
            add->setData(Qt::UserRole + 2, QStringLiteral("@add"));
            add->setFlags(Qt::ItemIsEnabled);
            add->setToolTip((tcNote.isEmpty() ? QStringLiteral("Bonk couldn't find the Towns & Cities addon.") : tcNote) +
                            QStringLiteral("\nClick to choose its folder (the one with lua and materials in it)."));
            list->addItem(add);
            syncCurrent();
            return;
        }
        if (browse) {
            for (const QString &g : folders) {
                const QString parent = g.contains(QLatin1Char('/')) ? g.section(QLatin1Char('/'), 0, -2) : QString();
                if (parent != tcDir) continue;
                int n = 0;
                for (const TexEntry &e : lib->linked) n += e.group == g || e.group.startsWith(g + QLatin1Char('/'));
                auto *it = new QListWidgetItem(folderIcon(), g.section(QLatin1Char('/'), -1));
                it->setData(Qt::UserRole, g);
                it->setData(Qt::UserRole + 1, 5);
                it->setData(Qt::UserRole + 2, QStringLiteral("@folder"));
                it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
                it->setToolTip(QStringLiteral("%1/ — %2 texture%3\nDouble-click to open").arg(g).arg(n).arg(n == 1 ? QString() : QStringLiteral("s")));
                list->addItem(it);
            }
        }
        for (const TexEntry &e : lib->linked) {
            if (lib->find(e.key) != &e) continue; // the project has its own texture by that name
            if (browse && e.group != tcDir) continue;
            if (!f.isEmpty() && !e.key.contains(f)) continue;
            const bool over = !QString::fromUtf8(bonk_mat_override(e.key.toUtf8().constData())).isEmpty();
            QString tip = QStringLiteral("%1\n%2 × %3 · Towns & Cities' own texture").arg(e.key).arg(e.size.width()).arg(e.size.height());
            tip += QStringLiteral("\nUsed straight from the addon: nothing is copied or converted");
            if (over) tip += QStringLiteral("\nThis model overrides its properties");
            tip += QStringLiteral("\nDouble-click: Material Properties · right-click: more");
            auto *it = new QListWidgetItem(badged(e.icon, false, e.props || over), QFileInfo(e.rel).completeBaseName());
            it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            it->setData(Qt::UserRole, e.key);
            it->setData(Qt::UserRole + 1, 6);
            it->setData(Qt::UserRole + 2, QStringLiteral("&"));
            it->setToolTip(tip);
            list->addItem(it);
        }
        syncCurrent();
    }

    /// Select the swatch for the editor's current material.
    void syncCurrent() {
        const QString cur = QString::fromUtf8(bonk_current_material());
        QSignalBlocker b(list);
        list->clearSelection();
        for (int i = 0; i < list->count(); ++i) {
            QListWidgetItem *it = list->item(i);
            if (it->data(Qt::UserRole + 1).toInt() != 2 && it->data(Qt::UserRole + 1).toInt() != 5 && it->data(Qt::UserRole).toString() == cur) {
                list->setCurrentItem(it);
                it->setSelected(true);
                list->scrollToItem(it);
                break;
            }
        }
        QString name = displayName(cur);
        bool missing = !cur.isEmpty() && cur != QStringLiteral("tools/toolsnodraw") && !lib->find(cur);
        current->setText(QStringLiteral("Current: <b>%1</b>%2").arg(name.toHtmlEscaped(),
                         missing ? QStringLiteral(" <span style='color:#e0823d'>(not in this project)</span>") : QString()));
        updateHint();
    }

    /// Called when the tool changes: the Face section shows in Face Select & Paint.
    void setTool(int t) {
        if (t == tool) return;
        tool = t;
        faceBox->setVisible(tool == 6);
        updateHint();
        refreshFace();
    }

    void refresh() {
        if (!isVisible()) return;
        QString t = QString::fromUtf8(bonk_material_target());
        if (t != lastTarget) {
            lastTarget = t;
            target->setText(QStringLiteral("Applies to:<br><b>%1</b>").arg(t.toHtmlEscaped()));
        }
        refreshFace();
    }

    /// Show the "convert it before it gets Propper'd" banner.
    void showStale(const QStringList &keys) {
        for (const QString &k : keys)
            if (!staleKeys.contains(k)) staleKeys << k;
        if (staleKeys.isEmpty()) return;
        QString names = staleKeys.size() == 1 ? QStringLiteral("<b>%1</b> changed").arg(staleKeys.first().section(QLatin1Char('/'), -1).toHtmlEscaped())
                                              : QStringLiteral("<b>%1 textures</b> changed").arg(staleKeys.size());
        bannerText->setText(QStringLiteral("%1, so the old VTF is gone. Convert it before it gets <i>Propper'd</i>!").arg(names));
        banner->show();
    }

protected:
    void showEvent(QShowEvent *e) override {
        lastTarget.clear();
        refresh();
        QWidget::showEvent(e);
    }

    // ---- drag and drop from Dolphin (or anything that drags files)
    static QStringList localPaths(const QMimeData *m) {
        QStringList out;
        if (!m->hasUrls()) return out;
        for (const QUrl &u : m->urls()) {
            if (!u.isLocalFile()) continue;
            QFileInfo fi(u.toLocalFile());
            const QString suf = fi.suffix().toLower();
            if (fi.isDir() || suf == QStringLiteral("png") || suf == QStringLiteral("jpg") || suf == QStringLiteral("jpeg"))
                out << fi.absoluteFilePath();
        }
        return out;
    }
    /// Where dropped / imported files go: the folder being browsed ("" = ask).
    QString dropGroup() const {
        return group->currentData().toString() == QStringLiteral("#") ? dir : QString();
    }
    bool beginDrop(const QMimeData *m) {
        if (localPaths(m).isEmpty()) return false;
        dropping = true;
        const QString g = dropGroup();
        list->setStyleSheet(QStringLiteral("QListWidget { border: 2px solid palette(highlight); }"));
        hint->setText(g.isEmpty() ? QStringLiteral("<b>Drop to import</b> (you'll pick a group)") : QStringLiteral("<b>Drop to import into %1</b>").arg(g.toHtmlEscaped()));
        hint->show();
        return true;
    }
    void finishDrop(const QMimeData *m) {
        QStringList paths = localPaths(m);
        endDrop();
        if (paths.isEmpty()) return;
        const QString g = dropGroup();
        // let the drop finish (Dolphin waits for it) before any dialogs
        QTimer::singleShot(0, this, [this, paths, g] { if (dropped) dropped(paths, g); });
    }
    void dragEnterEvent(QDragEnterEvent *e) override {
        if (beginDrop(e->mimeData())) e->acceptProposedAction();
    }
    void dragMoveEvent(QDragMoveEvent *e) override { e->acceptProposedAction(); }
    void dragLeaveEvent(QDragLeaveEvent *) override { endDrop(); }
    void dropEvent(QDropEvent *e) override {
        e->acceptProposedAction();
        finishDrop(e->mimeData());
    }

    /// Keys in the swatch grid: Ctrl+X / C / V, Delete, F2, Backspace.
    bool listKey(QKeyEvent *e) {
        if (group->currentData().toString() == QStringLiteral("&")) { // the addon's textures aren't files to move about
            if (e->key() != Qt::Key_Backspace || tcDir.isEmpty()) return false;
            tcDir = tcDir.contains(QLatin1Char('/')) ? tcDir.section(QLatin1Char('/'), 0, -2) : QString();
            rebuild();
            return true;
        }
        if (!fileReq) return false;
        QListWidgetItem *it = list->currentItem();
        const bool tex = it && it->data(Qt::UserRole + 1).toInt() == 1 && it->isSelected();
        const QString key = tex ? it->data(Qt::UserRole).toString() : QString();
        if (e->matches(QKeySequence::Cut) && tex) fileReq(QStringLiteral("cut"), {key}, QString());
        else if (e->matches(QKeySequence::Copy) && tex) fileReq(QStringLiteral("copy"), {key}, QString());
        else if (e->matches(QKeySequence::Paste)) fileReq(QStringLiteral("paste"), {}, dir);
        else if (e->matches(QKeySequence::Delete) && tex) fileReq(QStringLiteral("delete"), {key}, QString());
        else if (e->key() == Qt::Key_F2 && tex) fileReq(QStringLiteral("rename"), {key}, QString());
        else if (e->key() == Qt::Key_Backspace && !dir.isEmpty()) enter(dir.contains(QLatin1Char('/')) ? dir.section(QLatin1Char('/'), 0, -2) : QString());
        else return false;
        return true;
    }

private:
    TextureLibrary *lib;
    QFrame *banner;
    QLabel *bannerText;
    QStringList staleKeys;
    QLabel *target, *current, *hint, *crumbs;
    QString dir; // folder being browsed
    QString tcDir; // Towns & Cities view: its folder being browsed
    bool tcEntered = false;
    QLineEdit *filter;
    QCheckBox *thisModelOnly;
    QComboBox *group;
    SwatchList *list;
    QSlider *zoom;
    QPushButton *applyBtn, *convertBtn;
    QString lastTarget;
    bool dropping = false;
    int tool = -1;

    // Face section
    QGroupBox *faceBox;
    QLabel *faceCount, *facePreview, *faceTexName;
    QPushButton *selUsingBtn, *replaceBtn;

    QStringList selectedMats() const {
        return QString::fromUtf8(bonk_selected_face_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    }

    void selectUsing(const QString &key) {
        QByteArray k = key.toUtf8();
        const int n = bonk_select_faces_with(k.constData());
        if (switchToFace) switchToFace();
        if (changed) changed(F_R3D | F_R2D | F_TOOL);
        (void)n;
        refreshFace();
    }

    /// Replace a texture: on the selected faces, or everywhere in the model.
    void replaceDialog(const QString &find) {
        QDialog d(this);
        d.setWindowTitle(QStringLiteral("Replace texture"));
        auto *form = new QFormLayout(&d);
        auto *findBox = new QComboBox;
        auto *withBox = new QComboBox;
        findBox->setEditable(true);
        withBox->setEditable(true);
        QStringList keys{QStringLiteral("tools/toolsnodraw")};
        for (const TexEntry &e : lib->entries) keys << e.key;
        const QStringList sel = selectedMats();
        if (find.isEmpty() && sel.size() > 1) findBox->addItem(QStringLiteral("(any texture on the selected faces)"), QString());
        for (const QString &k : keys) findBox->addItem(displayName(k), k);
        if (!find.isEmpty()) {
            int i = findBox->findData(find);
            if (i < 0) { findBox->addItem(displayName(find), find); i = findBox->count() - 1; }
            findBox->setCurrentIndex(i);
        }
        for (const QString &k : keys) withBox->addItem(displayName(k), k);
        const QString cur = QString::fromUtf8(bonk_current_material());
        int wi = withBox->findData(cur);
        withBox->setCurrentIndex(wi < 0 ? 0 : wi);
        auto *everywhere = new QRadioButton(QStringLiteral("Everywhere in the model"));
        auto *selected = new QRadioButton(QStringLiteral("Only on the selected faces"));
        selected->setEnabled(!sel.isEmpty());
        (sel.isEmpty() || !find.isEmpty() ? everywhere : selected)->setChecked(true);
        form->addRow(QStringLiteral("Find"), findBox);
        form->addRow(QStringLiteral("Replace with"), withBox);
        form->addRow(everywhere);
        form->addRow(selected);
        form->addRow(hintLabel(QStringLiteral("Texture alignment stays as it is. Ctrl+Z undoes it.")));
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        bb->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Replace"));
        form->addRow(bb);
        QObject::connect(bb, &QDialogButtonBox::accepted, &d, &QDialog::accept);
        QObject::connect(bb, &QDialogButtonBox::rejected, &d, &QDialog::reject);
        if (d.exec() != QDialog::Accepted) return;
        auto keyOf = [](QComboBox *c) {
            const int i = c->findText(c->currentText());
            return i >= 0 ? c->itemData(i).toString() : cleanGamePath(c->currentText());
        };
        const QByteArray f = keyOf(findBox).toUtf8(), w = keyOf(withBox).toUtf8();
        bonk_replace_material(f.constData(), w.constData(), selected->isChecked());
        if (changed) changed(F_R3D | F_R2D | F_TOOL);
        refreshFace();
    }
    QDoubleSpinBox *fShiftU, *fShiftV, *fScaleU, *fScaleV, *fRot;
    QCheckBox *lockBox, *scaleBox, *groupBox;
    bool syncingFace = false;

    static QString displayName(const QString &m) {
        if (m.isEmpty() || m == QStringLiteral("tools/toolsnodraw")) return QStringLiteral("nodraw");
        return m;
    }

    void updateHint() {
        if (dropping) return;
        const QString cur = displayName(QString::fromUtf8(bonk_current_material()));
        if (gCompact) {
            list->setToolTip(tool == 6 ? QStringLiteral("Right-click a face in 3D to paint the current texture (Shift: whole brush, Alt: wrap on). "
                                                        "Drag a selected face to move its texture; Ctrl+drag rotates, Shift+drag scales. Ctrl+wheel zooms.")
                                       : QStringLiteral("Click a swatch to paint with it, double-click for Material Properties. Ctrl+wheel zooms. Drop images here to import."));
        }
        hint->setText(tool == 6 ? QStringLiteral("Right-click a face to paint <b>%1</b> (Shift: whole brush, Alt: wrap on). "
                                                 "Drag a selected face: move the texture; Ctrl+drag rotate, Shift+drag scale.").arg(cur.toHtmlEscaped())
                                : QStringLiteral("Click a swatch to paint with it. Drop PNG / JPG files or folders here to import them."));
    }

    void buildFaceSection(QVBoxLayout *v) {
        faceBox = new QGroupBox(QStringLiteral("Face"));
        auto *g = new QGridLayout(faceBox);
        g->setContentsMargins(8, 6, 8, 8);
        g->setHorizontalSpacing(6);
        g->setVerticalSpacing(4);
        // the selected face's texture: a thumbnail and its name
        auto *pv = new QHBoxLayout;
        facePreview = new QLabel;
        facePreview->setFixedSize(48, 48);
        facePreview->setScaledContents(true);
        facePreview->setFrameShape(QFrame::StyledPanel);
        faceTexName = new QLabel;
        faceTexName->setWordWrap(true);
        faceTexName->setTextInteractionFlags(Qt::TextSelectableByMouse);
        pv->addWidget(facePreview);
        pv->addWidget(faceTexName, 1);
        g->addLayout(pv, 0, 0, 1, 4);
        faceCount = new QLabel;
        g->addWidget(faceCount, 8, 0, 1, 4);
        auto *fr = new QHBoxLayout;
        selUsingBtn = new QPushButton(QStringLiteral("Select All Using"));
        selUsingBtn->setToolTip(QStringLiteral("Select every face in the model that uses this texture"));
        replaceBtn = new QPushButton(QStringLiteral("Replace…"));
        replaceBtn->setToolTip(QStringLiteral("Swap this texture for another, on the selected faces or everywhere in the model"));
        fr->addWidget(selUsingBtn);
        fr->addWidget(replaceBtn);
        g->addLayout(fr, 9, 0, 1, 4);
        QObject::connect(selUsingBtn, &QPushButton::clicked, this, [this] {
            const QStringList m = selectedMats();
            if (!m.isEmpty()) selectUsing(m.first());
        });
        QObject::connect(replaceBtn, &QPushButton::clicked, this, [this] {
            const QStringList m = selectedMats();
            replaceDialog(m.size() == 1 ? m.first() : QString());
        });
        auto spin = [](double lo, double hi, double step, int dec) {
            auto *s = new QDoubleSpinBox;
            s->setRange(lo, hi);
            s->setSingleStep(step);
            s->setDecimals(dec);
            s->setKeyboardTracking(false);
            s->setAccelerated(true);
            s->setMinimumWidth(60);
            s->setMinimumHeight(24);
            return s;
        };
        fShiftU = spin(-65536, 65536, 8, 1);
        fShiftV = spin(-65536, 65536, 8, 1);
        fScaleU = spin(-64, 64, 0.05, 3);
        fScaleV = spin(-64, 64, 0.05, 3);
        fRot = spin(-360, 360, 15, 1);
        fRot->setWrapping(true);
        fRot->setRange(-180, 180);
        g->addWidget(new QLabel(QStringLiteral("Shift")), 1, 0);
        g->addWidget(fShiftU, 1, 1);
        g->addWidget(fShiftV, 1, 2);
        g->addWidget(new QLabel(QStringLiteral("Scale")), 2, 0);
        g->addWidget(fScaleU, 2, 1);
        g->addWidget(fScaleV, 2, 2);
        g->addWidget(new QLabel(QStringLiteral("Rotate")), 3, 0);
        g->addWidget(fRot, 3, 1);
        fShiftU->setToolTip(QStringLiteral("Horizontal shift in texels"));
        fShiftV->setToolTip(QStringLiteral("Vertical shift in texels"));
        fScaleU->setToolTip(QStringLiteral("Horizontal scale: world units per texel (0.25 is Hammer's default)"));
        fScaleV->setToolTip(QStringLiteral("Vertical scale: world units per texel"));
        fRot->setToolTip(QStringLiteral("Rotation in degrees"));
        auto *just = new QGridLayout;
        just->setSpacing(2);
        auto jb = [this, just](const QString &t, const QString &tip, int mode, int r, int c, int span = 1) {
            auto *b = new QPushButton(t);
            b->setToolTip(tip);
            b->setMinimumWidth(10);
            b->setMinimumHeight(24);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            QObject::connect(b, &QPushButton::clicked, this, [this, mode] { if (changed) changed(bonk_face_justify(mode)); refreshFace(); });
            just->addWidget(b, r, c, 1, span);
        };
        jb(QStringLiteral("L"), QStringLiteral("Justify left"), 0, 0, 0);
        jb(QStringLiteral("R"), QStringLiteral("Justify right"), 1, 0, 1);
        jb(QStringLiteral("T"), QStringLiteral("Justify top"), 2, 0, 2);
        jb(QStringLiteral("B"), QStringLiteral("Justify bottom"), 3, 0, 3);
        jb(QStringLiteral("C"), QStringLiteral("Center"), 4, 0, 4);
        jb(QStringLiteral("Stretch"), QStringLiteral("Fit one copy of the image across the face (or the whole sheet with Treat as one)"), 5, 1, 0, 3);
        jb(QStringLiteral("Reset"), QStringLiteral("Back to world-aligned, scale 0.25"), 6, 1, 3, 2);
        g->addLayout(just, 4, 0, 1, 4);
        groupBox = new QCheckBox(QStringLiteral("Treat as one"));
        groupBox->setToolTip(QStringLiteral("With several faces selected, the controls work on them as one surface:\n"
                                            "Stretch, justify, shift, scale and rotate use the group's edges and center,\n"
                                            "and faces around corners are unfolded from the source face so seams line up."));
        lockBox = new QCheckBox(QStringLiteral("Texture Lock"));
        lockBox->setToolTip(QStringLiteral("Textures travel with brushes you move or rotate"));
        scaleBox = new QCheckBox(QStringLiteral("Scale texture with brush"));
        scaleBox->setToolTip(QStringLiteral("With Texture Lock: resizing a brush stretches its textures too.\n"
                                            "Off: textures keep their size and stay anchored."));
        g->addWidget(groupBox, 5, 0, 1, 4);
        g->addWidget(lockBox, 6, 0, 1, 2);
        g->addWidget(scaleBox, 7, 0, 1, 4);
        v->addWidget(faceBox);
        faceBox->hide();

        QSettings st;
        lockBox->setChecked(st.value("texture/lock", true).toBool());
        scaleBox->setChecked(st.value("texture/scaleWithBrush", false).toBool());
        scaleBox->setEnabled(lockBox->isChecked());
        bonk_set_texlock(lockBox->isChecked(), scaleBox->isChecked());
        auto lockChanged = [this] {
            QSettings().setValue("texture/lock", lockBox->isChecked());
            QSettings().setValue("texture/scaleWithBrush", scaleBox->isChecked());
            scaleBox->setEnabled(lockBox->isChecked());
            bonk_set_texlock(lockBox->isChecked(), scaleBox->isChecked());
        };
        QObject::connect(lockBox, &QCheckBox::toggled, this, lockChanged);
        QObject::connect(scaleBox, &QCheckBox::toggled, this, lockChanged);
        QObject::connect(groupBox, &QCheckBox::toggled, this, [](bool on) { bonk_set_tex_group(on); });
        int field = 0;
        for (QDoubleSpinBox *s : {fShiftU, fShiftV, fScaleU, fScaleV, fRot}) {
            QObject::connect(s, &QDoubleSpinBox::valueChanged, this, [this, field](double val) {
                if (syncingFace) return;
                if (changed) changed(bonk_face_set(field, float(val)));
                refreshFace();
            });
            ++field;
        }
    }

    /// Show the source face's values in the Face section.
    void refreshFace() {
        if (tool != 6 || !faceBox->isVisible()) return;
        float info[8] = {0};
        int n = bonk_face_info(info);
        syncingFace = true;
        for (QDoubleSpinBox *s : {fShiftU, fShiftV, fScaleU, fScaleV, fRot}) s->setEnabled(n > 0);
        if (n > 0) {
            if (!fShiftU->hasFocus()) fShiftU->setValue(info[1]);
            if (!fShiftV->hasFocus()) fShiftV->setValue(info[2]);
            if (!fScaleU->hasFocus()) fScaleU->setValue(info[3]);
            if (!fScaleV->hasFocus()) fScaleV->setValue(info[4]);
            if (!fRot->hasFocus()) fRot->setValue(info[5]);
            faceCount->setText(n == 1 ? QStringLiteral("1 face · image %1 × %2").arg(int(info[6])).arg(int(info[7]))
                                      : QStringLiteral("%1 faces (values from the source face)").arg(n));
        } else {
            faceCount->setText(QStringLiteral("Click faces in the 3D view to edit their textures"));
        }
        const QStringList mats = n > 0 ? selectedMats() : QStringList();
        facePreview->setVisible(!mats.isEmpty());
        faceTexName->setVisible(!mats.isEmpty());
        selUsingBtn->setEnabled(mats.size() == 1);
        if (mats.size() == 1) {
            const QString k = mats.first();
            const TexEntry *e = lib->find(k);
            const bool nd = k.isEmpty() || k == QStringLiteral("tools/toolsnodraw");
            facePreview->setPixmap((e ? e->icon : builtinIcon(nd)).pixmap(96, 96));
            faceTexName->setText(QStringLiteral("<b>%1</b>%2").arg(displayName(k).toHtmlEscaped(),
                                 !e && !nd ? QStringLiteral("<br><span style='color:#e0823d'>not in this project</span>") : QString()));
        } else if (mats.size() > 1) {
            facePreview->setPixmap(QPixmap());
            faceTexName->setText(QStringLiteral("<b>%1 textures</b>").arg(mats.size()));
        }
        groupBox->setEnabled(n > 1);
        syncingFace = false;
    }

    void endDrop() {
        dropping = false;
        list->setStyleSheet(QString());
        if (gCompact) hint->hide();
        updateHint();
    }

    void addItem(const QString &label, const QString &key, const QIcon &icon, const QString &tip, const QString &grp) {
        auto *it = new QListWidgetItem(icon, label);
        it->setFlags(grp == QStringLiteral("@") ? (Qt::ItemIsEnabled | Qt::ItemIsSelectable) : (Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled));
        it->setData(Qt::UserRole, key);
        it->setData(Qt::UserRole + 1, grp == QStringLiteral("@") ? 0 : 1);
        it->setData(Qt::UserRole + 2, grp);
        it->setToolTip(tip);
        list->addItem(it);
    }

    void setZoom(int z) {
        list->setIconSize(QSize(z, z));
        QFontMetrics fm(list->font());
        list->setGridSize(QSize(z + 14, z + fm.height() + 10));
        QSettings().setValue("picker/zoom", z);
    }

    void choose(QListWidgetItem *it) {
        lib->ensureLoaded(it->data(Qt::UserRole).toString());
        QByteArray k = it->data(Qt::UserRole).toString().toUtf8();
        bonk_set_current_material(k.constData());
        syncCurrent();
    }

    void applyCurrent() {
        bonk_apply_material(bonk_current_material());
        lastTarget.clear();
        refresh();
        if (changed) changed(F_R3D | F_R2D | F_TOOL);
    }

    static QIcon builtinIcon(bool nodraw) {
        QPixmap px(128, 128);
        px.fill(nodraw ? QColor(219, 189, 64) : QColor(90, 94, 104));
        QPainter p(&px);
        p.setRenderHint(QPainter::Antialiasing);
        if (nodraw) {
            p.setPen(QPen(QColor(120, 100, 30), 10));
            for (int k = -128; k < 256; k += 28) p.drawLine(k, 128, k + 128, 0);
        } else {
            p.setPen(QPen(QColor(200, 200, 200), 6));
            p.drawLine(24, 24, 104, 104);
            p.drawLine(104, 24, 24, 104);
        }
        return QIcon(px);
    }

    // Picker tiles in Towns & Cities' style: flat colour on an off-white sticker outline.
    static void sticker(QPainter &p, const QPainterPath &path, const QColor &fill, qreal outline = 10) {
        p.setPen(QPen(QColor(0xf4, 0xf1, 0xea), outline, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(QColor(0xf4, 0xf1, 0xea));
        p.drawPath(path);
        p.setPen(Qt::NoPen);
        p.setBrush(fill);
        p.drawPath(path);
    }

    static QIcon folderIcon() {
        QPixmap px(128, 128);
        px.fill(Qt::transparent);
        QPainter p(&px);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath back;
        back.addRoundedRect(QRectF(12, 24, 50, 30), 7, 7);
        back.addRoundedRect(QRectF(12, 36, 104, 70), 9, 9);
        sticker(p, back.simplified(), QColor(0xd9, 0x96, 0x2b));
        QPainterPath front;
        front.moveTo(14, 52);
        front.lineTo(118, 52);
        front.lineTo(110, 106);
        front.lineTo(12, 106);
        front.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0xf2, 0xb3, 0x3d));
        p.drawPath(front);
        return QIcon(px);
    }

    static QIcon colourIcon() {
        QPixmap px(128, 128);
        px.fill(Qt::transparent);
        QPainter p(&px);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath disc;
        disc.addEllipse(QRectF(16, 16, 96, 96));
        sticker(p, disc, Qt::transparent);
        const QColor cs[4] = {QColor(0xef, 0x6b, 0x5b), QColor(0xf2, 0xb3, 0x3d), QColor(0x7f, 0xae, 0x5f), QColor(0x6f, 0xb3, 0xe8)};
        for (int i = 0; i < 4; ++i) {
            p.setPen(Qt::NoPen);
            p.setBrush(cs[i]);
            p.drawPie(QRectF(16, 16, 96, 96), i * 90 * 16, 90 * 16);
        }
        p.setBrush(QColor(0xf4, 0xf1, 0xea));
        p.drawEllipse(QPointF(64, 64), 24, 24);
        p.setPen(QPen(QColor(0x3a, 0x3f, 0x47), 7, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(64, 52, 64, 76);
        p.drawLine(52, 64, 76, 64);
        return QIcon(px);
    }

    static QIcon addIcon() {
        QPixmap px(128, 128);
        px.fill(Qt::transparent);
        QPainter p(&px);
        p.setRenderHint(QPainter::Antialiasing);
        QPen pen(QColor(0xf4, 0xf1, 0xea, 200), 4, Qt::CustomDashLine, Qt::RoundCap);
        pen.setDashPattern({4, 3});
        p.setPen(pen);
        p.drawRoundedRect(QRectF(8, 8, 112, 112), 12, 12);
        QPainterPath c;
        c.addEllipse(QPointF(64, 64), 26, 26);
        sticker(p, c, QColor(0xf2, 0xb3, 0x3d), 9);
        p.setPen(QPen(Qt::white, 8, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(64, 50, 64, 78);
        p.drawLine(50, 64, 78, 64);
        return QIcon(px);
    }

    /// Swatch badges: orange corner = not converted yet, blue dot = has
    /// material properties.
    static QIcon badged(const QIcon &icon, bool unconverted, bool props) {
        if (!unconverted && !props) return icon;
        QPixmap px = icon.pixmap(QSize(192, 192));
        if (px.isNull()) return icon;
        QPainter p(&px);
        p.setRenderHint(QPainter::Antialiasing);
        const qreal s = std::max(px.width(), px.height()) * 0.24;
        p.setPen(Qt::NoPen);
        if (unconverted) {
            QPolygonF tri;
            tri << QPointF(px.width() - s, 0) << QPointF(px.width(), 0) << QPointF(px.width(), s);
            p.setBrush(QColor(242, 140, 40));
            p.drawPolygon(tri);
        }
        if (props) {
            p.setBrush(QColor(255, 255, 255));
            p.drawEllipse(QPointF(s * 0.5, px.height() - s * 0.5), s * 0.32, s * 0.32);
            p.setBrush(QColor(60, 140, 240));
            p.drawEllipse(QPointF(s * 0.5, px.height() - s * 0.5), s * 0.24, s * 0.24);
        }
        return QIcon(px);
    }
};


// ------------------------------------------------------------------ budget bar

/// Limits the meters measure against (what a Towns & Cities piece should stay under; editable).
struct BudgetLimits {
    int tris = 10922;   // per material: one Lua mesh holds 32,768 corners
    int verts = 6000;   // whole piece triangles (soft)
    int materials = 12; // (soft)
    int pieces = 48;    // collision hulls (soft)
    void load() {
        QSettings s;
        tris = s.value("tcbudget/trianglesPerMaterial", 10922).toInt();
        verts = s.value("tcbudget/triangles", 6000).toInt();
        materials = s.value("tcbudget/materials", 12).toInt();
        pieces = s.value("tcbudget/collisionPieces", 48).toInt();
    }
    void save() const {
        QSettings s;
        s.setValue("tcbudget/trianglesPerMaterial", tris);
        s.setValue("tcbudget/triangles", verts);
        s.setValue("tcbudget/materials", materials);
        s.setValue("tcbudget/collisionPieces", pieces);
    }
};

/// One meter: label, bar, "used / limit". Green, yellow from 75 %, red at the limit.
class BudgetMeter : public QWidget {
public:
    QString name;
    int used = 0, limit = 1;
    bool soft = false; // only a warning: yellow past the limit, never red
    QString softNote = QStringLiteral("heavy for a piece, may still be fine");
    std::function<void()> clicked;

    explicit BudgetMeter(const QString &n) : name(n) {
        setMinimumWidth(gCompact ? 150 : 190);
        setMaximumWidth(gCompact ? 300 : 360); // label, bar and numbers stay together
        setFixedHeight(gCompact ? lowOr(18, 14) : 22);
        setCursor(Qt::PointingHandCursor);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }

protected:
    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() == Qt::LeftButton && clicked) clicked();
    }
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const double frac = limit > 0 ? double(used) / limit : 0.0;
        QColor col = soft ? (frac >= 1.0 ? QColor(230, 175, 40) : QColor(70, 170, 90))
                          : frac >= 1.0 ? QColor(220, 60, 50) : frac >= 0.75 ? QColor(230, 175, 40) : QColor(70, 170, 90);
        QFont f = uiPx(font(), gCompact ? 10 : 11);
        p.setFont(f);
        QFontMetrics fm(f);
        const QString mark = soft ? (frac >= 1.0 ? QStringLiteral("▲ ") : QString())
                                  : frac >= 1.0 ? QStringLiteral("✖ ") : frac >= 0.75 ? QStringLiteral("▲ ") : QString();
        const QString left = mark + name;
        const QString right = soft ? (frac >= 1.0 ? QStringLiteral("%1 · %2").arg(QLocale().toString(used), softNote) : QStringLiteral("%1 / %2").arg(QLocale().toString(used), QLocale().toString(limit)))
                                   : QStringLiteral("%1 / %2").arg(QLocale().toString(used), QLocale().toString(limit));
        const int lw = fm.horizontalAdvance(left) + 6;
        // a long note gives way: the bar keeps at least 40 px, the note is shortened with …
        const int rw = soft ? std::min(fm.horizontalAdvance(right) + 6, std::max(40, width() - lw - 46)) : fm.horizontalAdvance(right) + 6;
        const QString rightShown = soft && fm.horizontalAdvance(right) + 6 > rw ? fm.elidedText(right, Qt::ElideRight, rw - 6) : right;
        QRectF bar(lw, height() * 0.25, std::max(20, width() - lw - rw), height() * 0.5);
        p.setPen(palette().color(QPalette::WindowText));
        p.drawText(QRect(0, 0, lw, height()), Qt::AlignVCenter | Qt::AlignLeft, left);
        p.drawText(QRect(width() - rw, 0, rw, height()), Qt::AlignVCenter | Qt::AlignRight, rightShown);
        p.setPen(Qt::NoPen);
        p.setBrush(palette().color(QPalette::Mid));
        p.drawRoundedRect(bar, 3, 3);
        QRectF fill = bar;
        fill.setWidth(bar.width() * std::min(1.0, frac));
        p.setBrush(col);
        p.drawRoundedRect(fill, 3, 3);
    }
};

/// The bottom bar: what the piece costs, live, against Towns & Cities' limits.
class BudgetBar : public QWidget {
public:
    BudgetLimits limits;
    std::function<void(unsigned)> changed;

    BudgetBar() {
        limits.load();
        auto *h = new QHBoxLayout(this);
        h->setContentsMargins(gCompact ? 6 : 10, 2, gCompact ? 6 : 10, 2);
        h->setSpacing(gCompact ? 10 : 18);
        meters[0] = new BudgetMeter(QStringLiteral("Triangles / material"));
        meters[1] = new BudgetMeter(QStringLiteral("Triangles"));
        meters[2] = new BudgetMeter(QStringLiteral("Materials"));
        meters[3] = new BudgetMeter(QStringLiteral("Collision pieces"));
        meters[1]->soft = meters[2]->soft = meters[3]->soft = true;
        meters[1]->softNote = QStringLiteral("heavy: a lot may hold many of these");
        meters[2]->softNote = QStringLiteral("each material is one more draw");
        meters[3]->softNote = QStringLiteral("expensive collision, may still work fine");
        meters[3]->setMinimumWidth(gCompact ? 200 : 260); // room for some of "Expensive collision mesh…"
        meters[3]->setMaximumWidth(gCompact ? 460 : 620);
        for (int i = 0; i < 4; ++i) {
            h->addWidget(meters[i], 1);
            if (i == 3) h->addStretch(1);
            meters[i]->clicked = [this, i] {
                bonk_budget_offenders(i == 1 ? 0 : i, 1);
                if (changed) changed(F_R3D | F_R2D);
            };
        }
        timer.setSingleShot(true);
        timer.setInterval(150);
        QObject::connect(&timer, &QTimer::timeout, this, [this] { update_(); });
        update_();
    }

    /// Ask for a refresh (coalesced).
    void poke() {
        if (!timer.isActive()) timer.start();
    }

    /// Anything over its limit, for a warning before compiling.
    QStringList over() const {
        QStringList o;
        for (BudgetMeter *m : meters)
            if (!m->soft && m->used > m->limit) o << QStringLiteral("%1: %2 / %3").arg(m->name).arg(m->used).arg(m->limit);
        return o;
    }

    void update_() {
        int b[5] = {0};
        bonk_budget(b);
        const int used[4] = {b[1], b[0], b[3], b[4]};
        const int lim[4] = {limits.tris, limits.verts, limits.materials, limits.pieces};
        for (int i = 0; i < 4; ++i) {
            meters[i]->used = used[i];
            meters[i]->limit = std::max(1, lim[i]);
            meters[i]->update();
        }
        const QString top0 = QString::fromUtf8(bonk_budget_offenders(0, 0));
        meters[0]->setToolTip(QStringLiteral("Triangles of the busiest material: %1 (whole piece: %2).\n"
                                             "Towns & Cities builds one Lua mesh per material, capped at 32,768 corners = %3 triangles.\n"
                                             "Nodraw faces don't count, so nodraw hidden faces to save budget.\n\nHeaviest:\n%4\n\nClick to select them.")
                                  .arg(b[1]).arg(b[0]).arg(limits.tris).arg(top0.isEmpty() ? QStringLiteral("(nothing yet)") : top0));
        meters[1]->setToolTip(QStringLiteral("Triangles in the whole piece. Every copy on every lot is drawn, so keep furniture light:\n"
                                             "past %1 the meter turns yellow.\n\nHeaviest:\n%2\n\nClick to select them.")
                                  .arg(limits.verts).arg(top0.isEmpty() ? QStringLiteral("(nothing yet)") : top0));
        meters[2]->setToolTip(QStringLiteral("Different materials on visible faces (nodraw doesn't count; colors share Towns & Cities' own).\n"
                                             "Each one is another draw of the piece.\n\nClick to select one brush per material."));
        meters[3]->setToolTip(QStringLiteral("Convex pieces in the collision layers: each collision brush is one hull.\n"
                                             "Past %1 the meter turns yellow: expensive physics, but the piece may still work fine.\n"
                                             "Simplified collision (or J, Join Brushes) brings it down.\n\nClick to select them.").arg(limits.pieces));
    }

private:
    BudgetMeter *meters[4];
    QTimer timer;
};

// ------------------------------------------------------------------ guide & about

#include "guide.inc"
#include "../importer.inc"
#include "../spawnlist.inc"
#include "prefabs.inc"
#include "workshop.inc"
#include "variants.inc"

// ------------------------------------------------------------------ main window

constexpr int kLayoutVersion = 10;

/// New collision layer: a copy of the visual model, or a simplified hull of it.
class CollisionDialog : public QDialog {
public:
    int mode = 1;
    double detail = 8.0;

    CollisionDialog(QWidget *parent, double startDetail, bool forCompile, bool allowSimplified = true) : QDialog(parent), detail(startDetail) {
        setWindowTitle(forCompile ? QStringLiteral("Generate a collision model") : QStringLiteral("New collision layer"));
        auto *v = new QVBoxLayout(this);
        if (forCompile)
            v->addWidget(hintLabel(QStringLiteral("This model has no collision layer, so it would have no physics: it can't be picked up "
                                                  "and things fall through it. Bonk can make one for this compile (it isn't saved into "
                                                  "the model; Layers → + Collision makes one you can edit).")));
        complexBtn = new QRadioButton(QStringLiteral("Complex"));
        auto *ct = hintLabel(QStringLiteral("A complex mesh has all of the geometric detail of your visual model: one convex piece per brush."));
        simpleBtn = new QRadioButton(QStringLiteral("Simplified"));
        auto *st = hintLabel(QStringLiteral("A simplified mesh removes as many details as possible, optimizing it automatically for you: "
                                            "walls, floors, roofs and stairs stay (stairs become ramps), windows are filled in, open "
                                            "doorways stay open, and pieces that line up are merged."));
        v->addWidget(complexBtn);
        v->addWidget(ct);
        v->addWidget(simpleBtn);
        v->addWidget(st);
        auto *rowW = new QWidget;
        auto *row = new QHBoxLayout(rowW);
        row->setContentsMargins(0, 0, 0, 0);
        row->addSpacing(22);
        row->addWidget(new QLabel(QStringLiteral("Detail size")));
        detailBox = new QComboBox;
        for (int g : {1, 2, 4, 8, 16, 32, 64}) detailBox->addItem(QStringLiteral("Grid %1").arg(g), g);
        detailBox->setToolTip(QStringLiteral("Brushes thinner than this on their second-longest side count as details"));
        int di = detailBox->findData(int(std::lround(startDetail)));
        detailBox->setCurrentIndex(di < 0 ? detailBox->findData(8) : di);
        row->addWidget(detailBox);
        row->addStretch(1);
        v->addWidget(rowW);
        count = new QLabel;
        v->addWidget(count);
        // Simplified collision is an Advanced feature (Settings → Advanced mode)
        for (QWidget *w : {static_cast<QWidget *>(simpleBtn), static_cast<QWidget *>(st), rowW, static_cast<QWidget *>(count)}) w->setVisible(allowSimplified);
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        bb->button(QDialogButtonBox::Ok)->setText(forCompile ? QStringLiteral("Generate") : QStringLiteral("Create"));
        if (forCompile) {
            QPushButton *without = bb->addButton(QStringLiteral("Compile Without"), QDialogButtonBox::ActionRole);
            QObject::connect(without, &QPushButton::clicked, this, [this] { mode = -1; accept(); });
        }
        v->addWidget(bb);
        (allowSimplified ? simpleBtn : complexBtn)->setChecked(true);
        timer.setSingleShot(true);
        timer.setInterval(250);
        QObject::connect(&timer, &QTimer::timeout, this, [this] { recount(); });
        QObject::connect(detailBox, &QComboBox::currentIndexChanged, this, [this] { count->setText(QStringLiteral("Counting…")); timer.start(); });
        QObject::connect(simpleBtn, &QRadioButton::toggled, this, [this](bool on) { detailBox->setEnabled(on); });
        QObject::connect(bb, &QDialogButtonBox::accepted, this, [this] {
            mode = simpleBtn->isChecked() ? 1 : 0;
            detail = detailBox->currentData().toDouble();
            accept();
        });
        QObject::connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
        resize(520, sizeHint().height());
        if (allowSimplified) QTimer::singleShot(0, this, [this] { recount(); });
    }

private:
    QRadioButton *complexBtn, *simpleBtn;
    QComboBox *detailBox;
    QLabel *count;
    QTimer timer;

    void recount() {
        int out[2] = {0, 0};
        const int n = bonk_simplify_count(float(detailBox->currentData().toDouble()), out);
        count->setText(QStringLiteral("Complex: <b>%1</b> pieces · Simplified: <b>%2</b> pieces").arg(QLocale().toString(out[1]), QLocale().toString(n)));
    }
};

class MainWindow : public QMainWindow {
public:
    MainWindow();

    Viewport *views[4];
    QLabel *status;
    QAction *toolSelect, *toolBlock, *toolVertex, *toolBisect, *toolMannequin, *toolOrigin, *toolFace;
    QAction *showTcGrid = nullptr;
    QAction *showMannequins = nullptr, *ignoreGroupsAct = nullptr, *nodraw2dAct = nullptr, *edges3dAct = nullptr;
    QAction *lookGhost = nullptr, *lookSolid = nullptr;
    QAction *importVmfAct = nullptr, *savePrefabAct = nullptr, *lookMenuAct = nullptr;
    bool modeApplying = false;     // applyMode() is running
    bool pickerHiddenForCollision = false; // the Texture Picker was put away while editing collision
    int appliedMode = -1;          // 0 Simple, 1 Advanced (as last applied)
    QSpinBox *fovSpin = nullptr;
    ToolPanel *panel = nullptr;
    LayersPane *layers = nullptr;
    TexturePicker *picker = nullptr;
    TextureLibrary library;
    Project project;
    QDockWidget *toolsDock = nullptr, *pickerDock = nullptr, *layersDock = nullptr, *budgetDock = nullptr, *prefabsDock = nullptr;
    PrefabsPane *prefabs = nullptr;
    VariantsPane *variants = nullptr;
    ModelPreview *previewWin = nullptr;
    QDockWidget *variantsDock = nullptr;
    BudgetBar *budget = nullptr;
    QByteArray defaultLayout;
    QMenu *recentMenu = nullptr, *recentModelsMenu = nullptr;
    QAction *projectSettingsAct = nullptr, *closeProjectAct = nullptr;
    bool captured = false;
    Prefs prefs;
    QElapsedTimer saveFlash; // "Project saved!" blink in every view
    QString filePath;
    // Cursor pinned during a hold-key action (S / Shift / R): the view, where
    // the cursor is frozen, and the virtual position the mouse has moved to.
    int pinView = -1;
    QPoint pinLocal;
    QPointF pinVirt;

    QSplitter *rowTop = nullptr, *rowBottom = nullptr;
    bool expanded3d = false, full3d = false;
    QList<QDockWidget *> fullHidDocks; // put away for F4
    bool fullWasMax = false;

    /// Shift+Z: the 3D view fills the views' area (press again for all four).
    void setExpand3d(bool on) {
        if (on == expanded3d) return;
        expanded3d = on;
        for (int i = 1; i < 4; ++i) views[i]->setVisible(!on);
        rowBottom->setVisible(!on);
        if (!on) rowBottom->setSizes(rowTop->sizes());
        views[0]->setFocus();
        statusBar()->showMessage(on ? QStringLiteral("3D view expanded (Shift+Z for all four views)") : QString(), 3000);
    }
    void toggleExpand3d() {
        if (full3d) toggleFull3d(); // F4 includes the expansion
        else setExpand3d(!expanded3d);
    }
    /// F4: the 3D view alone, full screen: no menus, panels or status bar.
    void toggleFull3d() {
        full3d = !full3d;
        if (full3d) {
            fullWasMax = isMaximized();
            fullHidDocks.clear();
            for (QDockWidget *d : findChildren<QDockWidget *>())
                if (d->isVisible() && !d->isFloating()) {
                    fullHidDocks << d;
                    d->hide();
                }
            menuBar()->hide();
            statusBar()->hide();
            setExpand3d(true);
            showFullScreen();
        } else {
            for (QDockWidget *d : fullHidDocks) d->show();
            fullHidDocks.clear();
            menuBar()->show();
            statusBar()->show();
            setExpand3d(false);
            if (fullWasMax) showMaximized();
            else showNormal();
        }
        views[0]->setFocus();
    }

    unsigned long long viewsRev = 0;
    bool lastColl = false; // the document edit all four views were last drawn for
    void handle(unsigned flags, Viewport *src = nullptr) {
        // any edit (deleting brushes too) redraws every view, so nothing it removed lingers in one
        if (const unsigned long long rev = bonk_layers_rev(); rev != viewsRev) {
            viewsRev = rev;
            flags |= F_R3D | F_R2D;
        }
        if (flags & F_CAP_ON) setCapture(true);
        if (flags & F_CAP_OFF) setCapture(false);
        if (flags & F_R3D) views[0]->update();
        if (flags & F_R2D)
            for (int i = 1; i < 4; ++i) views[i]->update();
        if (const bool coll = bonk_editing_collision(); coll != lastColl) {
            lastColl = coll; // into or out of collision editing: Paint and Texture come and go
            flags |= F_TOOL;
        }
        if (flags & F_TOOL) {
            syncTool();
            if (picker) picker->syncCurrent();
        }
        unsigned cur = (flags >> 8) & 0xff;
        if (cur && src && !captured) {
            src->setCursor(cursorOf(cur));
            src->cursorKind = -1;
        }
        if (src && !captured) decorateCursor(src);
        status->setText(QString::fromUtf8(bonk_status()));
        updateTitle();
        if (layers) {
            layers->refresh();
            layers->syncSelection();
        }
        if (picker) picker->refresh();
        if (budget) budget->poke();
        syncPin();
    }

    /// Pin or release the cursor to follow the editor's hold-key actions.
    void syncPin() {
        int v = (prefs.pinCursor && !captured) ? bonk_hold_view() : -1;
        if (v == pinView) return;
        if (pinView > 0) {
            Viewport *old = views[pinView];
            pinView = -1;
            old->releaseMouse();
            QCursor::setPos(old->mapToGlobal(pinLocal)); // back where it was
            old->update();
        }
        if (v > 0 && v < 4) {
            Viewport *w = views[v];
            pinLocal = w->mapFromGlobal(QCursor::pos());
            pinVirt = QPointF(pinLocal);
            w->rel.start(QPointF(pinLocal));
            pinView = v;
            // The real cursor is hidden while it's held (the view draws a stand-in
            // where it was, see Viewport::paintOverlay): a hidden, grabbed cursor
            // is one the system lets Bonk keep in place, where a visible one could
            // be flung out of the window by a fast move.
            w->grabMouse(Qt::BlankCursor);
            w->update();
        }
    }

    /// Cursor badges: a paintbrush in Face Select & Paint, and the held key's
    /// action (G move, Shift copy, R rotate, S size) while one is held.
    void decorateCursor(Viewport *v) {
        int hint[2] = {-1, 0};
        bonk_hold_hint(hint);
        int kind = 0;
        if (hint[1] >= 1 && hint[1] <= 4 && hint[0] == v->id) kind = hint[1];
        else if (bonk_tool() == 6 && (v->cursor().shape() == Qt::ArrowCursor || v->cursorKind == 6)) kind = 6;
        if (kind == v->cursorKind) return;
        if (kind == 0) {
            if (v->cursorKind > 0) v->setCursor(Qt::ArrowCursor);
            v->cursorKind = 0;
            return;
        }
        v->cursorKind = kind;
        v->setCursor(badgeCursor(kind));
    }

    static QCursor badgeCursor(int kind) {
        static std::map<int, QCursor> cache;
        auto it = cache.find(kind);
        if (it != cache.end()) return it->second;
        const int S = 40;
        QPixmap pm(S, S);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        // a plain arrow
        QPolygonF arrow({QPointF(1, 1), QPointF(1, 17), QPointF(5.5, 13), QPointF(8.5, 19.5), QPointF(11, 18.5), QPointF(8, 12), QPointF(13.5, 12)});
        p.setPen(QPen(Qt::black, 1.2));
        p.setBrush(Qt::white);
        p.drawPolygon(arrow);
        const QRectF badge(17, 17, 21, 21);
        if (kind == 6) {
            QString ic = toolIconPath(QStringLiteral("paint-cursor"));
            if (!ic.isEmpty()) p.drawPixmap(badge.toRect(), QIcon(ic).pixmap(QSize(42, 42)));
        } else {
            static const char *letters[5] = {"", "G", "⧉", "R", "S"};
            static const QColor cols[5] = {QColor(), QColor(70, 140, 230), QColor(80, 180, 110), QColor(220, 140, 50), QColor(200, 90, 200)};
            p.setPen(QPen(QColor(0, 0, 0, 200), 1.2));
            p.setBrush(cols[kind]);
            p.drawRoundedRect(badge.adjusted(1, 1, -1, -1), 5, 5);
            QFont f = smoothFont();
            f.setBold(true);
            f.setPixelSize(13);
            p.setFont(f);
            p.setPen(Qt::white);
            p.drawText(badge, Qt::AlignCenter, QString::fromUtf8(letters[kind]));
        }
        p.end();
        return cache[kind] = QCursor(pm, 1, 1);
    }

    /// Mouse 4 / 5: Select / Face Select & Paint, with the tool's icon flashing by the cursor.
    void quickTool(Viewport *v, bool paint, QPointF at) {
        command(paint ? CMD_TOOL_FACE : CMD_TOOL_SELECT);
        v->toolFlash.start();
        v->toolFlashIcon = paint ? QStringLiteral("face") : QStringLiteral("select");
        v->toolFlashAt = at;
        v->update();
        for (int ms : {120, 300, 500, 720}) QTimer::singleShot(ms, v, [v] { v->update(); });
    }

    // ---------------------------------------------------------- physics

    void newCollisionLayer() {
        int mode = prefs.advanced ? 1 : 0; // Simple mode: a Complex copy, no question to answer
        double detail = prefs.simplifyDetail;
        if (prefs.advanced && !qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
            CollisionDialog d(this, prefs.simplifyDetail, false, prefs.advanced);
            if (d.exec() != QDialog::Accepted) return;
            mode = d.mode;
            detail = d.detail;
        }
        if (mode == 1 && detail != prefs.simplifyDetail) {
            prefs.simplifyDetail = detail;
            prefs.save();
            prefs.apply();
        }
        bonk_new_collision(mode, float(detail));
        handle(F_R3D | F_R2D | F_TOOL);
    }

    // ---------------------------------------------------------------- spawnlist

    /// A spawn icon: the saved model drawn off screen with a transparent
    /// background, at 2× and scaled down for smooth edges.
    QImage renderThumb(const QString &bpmdl, const ThumbCam &cam, int w, int h) {
        Viewport *v = views[0];
        if (qEnvironmentVariableIsSet("BONK_SHOT_THUMBS")) { // developer aid: no GL off screen, use thumbnails drawn elsewhere
            QImage img(qEnvironmentVariable("BONK_SHOT_THUMBS") + QLatin1Char('/') + QFileInfo(bpmdl).completeBaseName() + QStringLiteral(".png"));
            if (img.isNull()) return img;
            if (w != h) { // crop the square stand-in to the shape
                const int s = img.width();
                img = w > h ? img.copy(0, (s - s * h / w) / 2, s, s * h / w) : img.copy((s - s * w / h) / 2, 0, s * w / h, s);
            }
            return img.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        }
        if (!v->context() || !v->isValid()) return QImage();
        v->makeCurrent();
        // drawn at twice the size (up to 1024 on the longer side) and scaled down, for smooth edges
        const double up = std::min(2.0, 1024.0 / std::max(w, h));
        const int sw = std::max(1, int(w * up)), sh = std::max(1, int(h * up));
        QOpenGLFramebufferObjectFormat fmt;
        fmt.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
        fmt.setSamples(0);
        QImage out;
        {
            QOpenGLFramebufferObject fbo(sw, sh, fmt);
            if (fbo.isValid() && fbo.bind()) {
                QOpenGLFunctions *gl = v->context()->functions();
                gl->glViewport(0, 0, sw, sh);
                const QByteArray p = rustPath(bpmdl);
                ThumbCam c = cam;
                if (c.dist <= 0) c = fitCam(bpmdl, c, double(w) / h);
                if (bonk_render_thumb(0, p.constData(), float(c.yaw), float(c.pitch), float(std::max(1.0, c.dist)), float(c.tx), float(c.ty), float(c.tz),
                                      float(c.fov), sw, sh) == 0)
                    out = fbo.toImage(true).convertToFormat(QImage::Format_ARGB32);
                fbo.release();
            }
        }
        v->doneCurrent();
        if (out.isNull()) return out;
        return out.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    }

    ThumbRenderer thumbRenderer() {
        return [this](const QString &f, const ThumbCam &c, int w, int h) { return renderThumb(f, c, w, h); };
    }

    /// View → Model Preview: the model as compiled (skin, bodygroups, LOD), off screen.
    QImage renderPreview(int skin, const QString &choices, int lod, const ThumbCam &cam, int w, int h, bool grid, int *tris) {
        Viewport *v = views[0];
        if (tris) *tris = 0;
        if (!v->context() || !v->isValid()) return QImage();
        v->makeCurrent();
        const double up = std::min(2.0, 2048.0 / std::max(w, h));
        const int sw = std::max(1, int(w * up)), sh = std::max(1, int(h * up));
        QOpenGLFramebufferObjectFormat fmt;
        fmt.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
        QImage out;
        {
            QOpenGLFramebufferObject fbo(sw, sh, fmt);
            if (fbo.isValid() && fbo.bind()) {
                v->context()->functions()->glViewport(0, 0, sw, sh);
                const QByteArray c = choices.toUtf8();
                const int n = bonk_render_preview(0, skin, c.constData(), lod, float(cam.yaw), float(cam.pitch), float(std::max(1.0, cam.dist)),
                                                  float(cam.tx), float(cam.ty), float(cam.tz), float(cam.fov), sw, sh, grid);
                if (n >= 0) {
                    out = fbo.toImage(true).convertToFormat(QImage::Format_ARGB32);
                    if (tris) *tris = n;
                }
                fbo.release();
            }
        }
        v->doneCurrent();
        return out.isNull() ? out : out.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    }

    /// View → Model Preview…
    void openPreview() {
        if (!previewWin) {
            previewWin = new ModelPreview(this);
            previewWin->render = [this](int skin, const QString &c, int lod, const ThumbCam &cam, int w, int h, bool grid, int *tris) {
                return renderPreview(skin, c, lod, cam, w, h, grid, tris);
            };
        }
        previewWin->show();
        previewWin->raise();
        previewWin->reload(true);
    }

    /// Tools → Spawnlist Editor…
    void openSpawnlists() {
        if (!project.isOpen()) {
            QMessageBox::information(this, QStringLiteral("Spawnlist Editor"), QStringLiteral("Open a project first: the spawnlist belongs to the project's addon."));
            return;
        }
        if (bonk_is_dirty() && !filePath.isEmpty() && !qEnvironmentVariableIsSet("BONK_SCREENSHOT")) save(); // spawn icons are drawn from the saved models
        SpawnlistDialog d(this, project, thumbRenderer(), [this](const QString &r) {
            if (!r.isEmpty()) statusBar()->showMessage(r.startsWith(QLatin1Char('!')) ? r.mid(1) : r, 8000);
        });
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_SELECT")) {
            const QStringList a = qEnvironmentVariable("BONK_SPAWNLIST_SELECT").split(QLatin1Char(','));
            d.select(a.value(0).toInt(), a.value(1, QStringLiteral("-1")).toInt());
        }
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_DROP")) d.devDrop(qEnvironmentVariable("BONK_SPAWNLIST_DROP"));
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_ADDONS") || qEnvironmentVariableIsSet("BONK_SPAWNLIST_GAME")) d.devPickModels(); // developer aid: Add Models → From Addons / Games
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_TREEMOVE")) {
            const QStringList m = qEnvironmentVariable("BONK_SPAWNLIST_TREEMOVE").split(QLatin1Char(','));
            d.devTreeMove(m.value(0).toInt(), m.value(1).toInt(), m.value(2).toInt());
        }
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_ENTER")) { // developer aid: press Enter in the dialog
            d.show();
            QWidget *f = d.focusWidget() ? d.focusWidget() : &d;
            QKeyEvent dn(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier), up(QEvent::KeyRelease, Qt::Key_Return, Qt::NoModifier);
            QApplication::sendEvent(f, &dn);
            QApplication::sendEvent(f, &up);
        }
        if (qEnvironmentVariableIsSet("BONK_SCREENSHOT")) {
            d.show();
            for (int i = 0; i < 5; ++i) QApplication::processEvents(); // let deferred layouts run
            d.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".dialog.png"));
            return;
        }
        d.exec();
    }

    /// After a compile (and before an export): the spawnlist into the addon, when there is one.
    void writeSpawnlistQuiet(CompileWindow *cw = nullptr) {
        if (!project.isOpen()) return;
        Spawnlists sl;
        if (!sl.load(project) || sl.empty()) return;
        const QString r = writeSpawnlists(sl, project, thumbRenderer());
        if (cw && !r.isEmpty()) cw->note(r.startsWith(QLatin1Char('!')) ? r.mid(1).toHtmlEscaped() : r.toHtmlEscaped());
    }

    /// Tools → Set Mass…: the model's weight in game.
    void setMass() {
        QDialog d(this);
        d.setWindowTitle(QStringLiteral("Set Mass"));
        auto *v = new QVBoxLayout(&d);
        auto *autoBox = new QCheckBox(QStringLiteral("Automatic (studiomdl works it out from the collision model's volume)"));
        auto *kg = new QDoubleSpinBox;
        kg->setRange(0.1, 50000.0);
        kg->setDecimals(1);
        kg->setSuffix(QStringLiteral(" kg"));
        kg->setGroupSeparatorShown(true);
        const float cur = bonk_mass();
        autoBox->setChecked(cur <= 0.0f);
        kg->setValue(cur > 0.0f ? cur : 500.0);
        kg->setEnabled(cur > 0.0f);
        auto *row = new QHBoxLayout;
        row->addWidget(new QLabel(QStringLiteral("Mass")));
        row->addWidget(kg, 1);
        v->addWidget(autoBox);
        v->addLayout(row);
        auto *grid = new QGridLayout;
        struct P { const char *name; double kg; const char *tip; };
        const P presets[] = {{"Feather-light", 1, "A paper cup: blows around"},
                             {"Light (ragdoll)", 90, "About a person"},
                             {"Moderate", 500, "A heavy crate or a car door"},
                             {"Heavy", 5000, "A car"},
                             {"Very Heavy (house)", 50000, "Source's maximum: a house barely budges"}};
        int i = 0;
        for (const P &p : presets) {
            auto *b = new QPushButton(QStringLiteral("%1\n%2 kg").arg(QString::fromUtf8(p.name), QLocale().toString(p.kg, 'f', 0)));
            b->setToolTip(QString::fromUtf8(p.tip));
            const double val = p.kg;
            QObject::connect(b, &QPushButton::clicked, &d, [autoBox, kg, val] { autoBox->setChecked(false); kg->setValue(val); });
            grid->addWidget(b, i / 3, i % 3);
            ++i;
        }
        v->addLayout(grid);
        v->addWidget(hintLabel(QStringLiteral("Written as $mass in the QC's collision model when you compile. Saved in the model.")));
        QObject::connect(autoBox, &QCheckBox::toggled, kg, [kg](bool a) { kg->setEnabled(!a); });
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        QObject::connect(bb, &QDialogButtonBox::accepted, &d, &QDialog::accept);
        QObject::connect(bb, &QDialogButtonBox::rejected, &d, &QDialog::reject);
        v->addWidget(bb);
        if (d.exec() != QDialog::Accepted) return;
        bonk_set_mass(autoBox->isChecked() ? 0.0f : float(kg->value()));
        updateTitle();
        statusBar()->showMessage(autoBox->isChecked() ? QStringLiteral("Mass: automatic")
                                                      : QStringLiteral("Mass: %1 kg").arg(QLocale().toString(kg->value(), 'f', 1)), 4000);
    }

    /// Start Garry's Mod through Steam (it never touches the game's files).
    void startGmod() {
        QDesktopServices::openUrl(QUrl(QStringLiteral("steam://rungameid/4000")));
        statusBar()->showMessage(QStringLiteral("Starting Garry's Mod… (already running? change map to load new models)"), 6000);
    }

    // ---------------------------------------------------------- clipboard

    /// Ctrl+C / Ctrl+X: the selection goes on the system clipboard, so it can
    /// be pasted into another model, project or Bonk window.
    void copySelection(bool cut) {
        const QByteArray src = project.isOpen() ? rustPath(project.texturesDir()) : QByteArray();
        const QString text = QString::fromUtf8(bonk_copy(src.constData(), cut));
        if (!text.isEmpty()) {
            auto *md = new QMimeData;
            md->setData(QStringLiteral("application/x-bonk-brushes"), text.toUtf8());
            md->setText(text);
            QApplication::clipboard()->setMimeData(md);
        }
        handle(F_R3D | F_R2D | F_TOOL);
    }

    /// Ctrl+V (same spot) / Ctrl+Shift+V (under the mouse). Textures the
    /// brushes use that this project doesn't have are copied in from the
    /// project they came from.
    void pasteClipboard(bool atMouse) {
        const QMimeData *md = QApplication::clipboard()->mimeData();
        QString text = md && md->hasFormat(QStringLiteral("application/x-bonk-brushes"))
                           ? QString::fromUtf8(md->data(QStringLiteral("application/x-bonk-brushes")))
                           : (md ? md->text() : QString());
        if (!text.contains(QStringLiteral("BonkModel"))) {
            statusBar()->showMessage(QStringLiteral("Nothing to paste: copy brushes in Bonk first (Ctrl+C)"), 4000);
            return;
        }
        const int fetched = fetchClipboardTextures(text);
        const QByteArray t = text.toUtf8();
        handle(bonk_paste(t.constData(), atMouse), views[1]);
        if (fetched)
            statusBar()->showMessage(QStringLiteral("Copied %1 texture%2 in from the project the brushes came from")
                                         .arg(fetched).arg(fetched == 1 ? QString() : QStringLiteral("s")), 6000);
    }

    // ---------------------------------------------------------------- prefabs

    bool prefabsShown = false;

    /// The prefab's thumbnail: drawn like a spawn icon, from a three-quarter view.
    QImage prefabThumb(const PrefabInfo &p) {
        ThumbCam cam;
        cam.yaw = p.builtin ? -72 : -55; // windows and doors: nearly face on
        cam.pitch = p.builtin ? 10 : 28;
        // the built-in set's textures aren't in the project until one is placed:
        // lend the drawing the ones the project doesn't have
        QList<QByteArray> lent;
        if (p.builtin) {
            const QString root = p.textures();
            QDirIterator it(root, {QStringLiteral("*.png")}, QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext()) {
                const QString f = it.next();
                const QString rel = QDir(root).relativeFilePath(f);
                const QString key = rel.left(rel.size() - 4);
                if (library.find(key)) continue;
                const QImage rgba = QImage(f).convertToFormat(QImage::Format_RGBA8888);
                if (rgba.isNull()) continue;
                const QByteArray k = key.toUtf8();
                bonk_texture_set(k.constData(), rgba.width(), rgba.height(), rgba.constBits());
                const MatProps mp = MatProps::loadSidecar(f);
                bonk_texture_alpha(k.constData(), mp.transparency, float(mp.alphaRef));
                lent << k;
            }
        }
        const QImage img = renderThumb(p.file, fitCam(p.file, cam, 1.0), 128, 128);
        for (const QByteArray &k : lent) bonk_texture_remove(k.constData());
        return img;
    }

    /// Edit → Save Selection as Prefab… (and the Prefabs tab's button).
    void savePrefab() {
        const QByteArray src = project.isOpen() ? rustPath(project.texturesDir()) : QByteArray();
        QString text = QString::fromUtf8(bonk_prefab_text(src.constData()));
        if (text.isEmpty()) {
            statusBar()->showMessage(QStringLiteral("Select the brushes to save as a prefab first"), 4000);
            return;
        }
        const float lift = bonk_selection_lift();
        SavePrefabDialog d(this, project.isOpen(), QStringLiteral("Prefab"));
        d.rootFor = [this](bool shared) { return shared ? sharedPrefabDir() : projectPrefabDir(project); };
        d.fillFolders();
        if (qEnvironmentVariableIsSet("BONK_PREFAB_NAME")) { // developer aid: answer the dialog
            const QStringList a = qEnvironmentVariable("BONK_PREFAB_NAME").split(QLatin1Char(','));
            d.name->setText(a.value(0));
            d.where->setCurrentIndex(a.value(2) == QStringLiteral("project") ? std::min(1, d.where->count() - 1) : 0);
            d.folder->setCurrentText(a.value(1));
        } else if (d.exec() != QDialog::Accepted) {
            return;
        }
        const bool shared = d.where->currentData().toBool();
        const QString root = shared ? sharedPrefabDir() : projectPrefabDir(project);
        const QString folder = prefabFolderPath(d.folder->currentText());
        const QString dir = root + (folder.isEmpty() ? QString() : QLatin1Char('/') + folder);
        const QString base = dir + QLatin1Char('/') + prefabFileName(d.name->text());
        if (QFileInfo::exists(base + QStringLiteral(".bpfab")) && !qEnvironmentVariableIsSet("BONK_ASSUME_YES") &&
            QMessageBox::question(this, QStringLiteral("Save as Prefab"), QStringLiteral("There's already a prefab called \"%1\" there. Replace it?")
                                                                              .arg(QFileInfo(base).fileName())) != QMessageBox::Yes)
            return;
        QDir().mkpath(dir);
        PrefabInfo p;
        p.file = base + QStringLiteral(".bpfab");
        p.shared = shared;
        p.name = QFileInfo(base).fileName();
        // shared prefabs carry copies of their textures (and their material properties)
        int copied = 0;
        if (shared) {
            QDir(p.textures()).removeRecursively();
            static const QRegularExpression matRe(QStringLiteral("\"mat\"\\s+\"([^\"]*)\""));
            QSet<QString> used;
            for (auto it = matRe.globalMatch(text); it.hasNext();) used.insert(it.next().captured(1));
            for (const TexEntry &e : library.entries) {
                if (!used.contains(e.key)) continue;
                const QString dest = p.textures() + QLatin1Char('/') + e.rel;
                QDir().mkpath(QFileInfo(dest).absolutePath());
                if (QFile::copy(e.file, dest)) {
                    ++copied;
                    const QString side = MatProps::sidecarFor(e.file);
                    if (QFileInfo::exists(side)) QFile::copy(side, MatProps::sidecarFor(dest));
                }
            }
        }
        static const QRegularExpression srcRe(QStringLiteral("\"source_textures\"\\s+\"[^\"]*\""));
        text.replace(srcRe, QStringLiteral("\"source_textures\"\t\"\"")); // set again where it's placed
        QFile f(p.file);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            QMessageBox::warning(this, QStringLiteral("Save as Prefab"), QStringLiteral("Couldn't write %1").arg(p.file));
            return;
        }
        f.write(text.toUtf8());
        f.close();
        QFile m(p.meta());
        if (m.open(QIODevice::WriteOnly | QIODevice::Truncate))
            m.write(QJsonDocument(QJsonObject{{"lift", double(lift)}, {"format", 1}}).toJson());
        QFile::remove(p.thumb()); // drawn fresh by the refresh
        prefabs->refresh();
        prefabsDock->show();
        prefabsDock->raise();
        statusBar()->showMessage(QStringLiteral("Saved the prefab \"%1\"%2%3").arg(p.name)
                                     .arg(shared ? QStringLiteral(" (shared)") : QStringLiteral(" in this project"))
                                     .arg(copied ? QStringLiteral(" with %1 texture%2").arg(copied).arg(copied == 1 ? QString() : QStringLiteral("s")) : QString()),
                                 6000);
    }

    // ---------------------------------------------------------------- workshop

    /// File → Manage Workshop…: Steam check, then the Workshop window.
    void manageWorkshop() {
        if (!project.isOpen()) {
            QMessageBox::information(this, QStringLiteral("Manage Workshop"), QStringLiteral("Open a project first: it's the project's addon that gets published."));
            return;
        }
        const bool dev = qEnvironmentVariableIsSet("BONK_SCREENSHOT");
        SteamFind sf;
        sf.detect();
        SteamStatus st;
        st.detect(sf);
        if (dev && qEnvironmentVariableIsSet("BONK_WORKSHOP_PERSONA")) { // developer aid
            st.running = true;
            st.persona = qEnvironmentVariable("BONK_WORKSHOP_PERSONA");
        }
        if (!st.running && !st.unsure) {
            QMessageBox box(QMessageBox::Information, QStringLiteral("Manage Workshop"),
                            QStringLiteral("Steam isn't running. Start Steam and sign in, then open Manage Workshop again."), QMessageBox::Close, this);
            QPushButton *startBtn = box.addButton(QStringLiteral("Start Steam"), QMessageBox::AcceptRole);
            box.exec();
            if (box.clickedButton() == startBtn) QDesktopServices::openUrl(QUrl(QStringLiteral("steam://open/main")));
            return;
        }
        QSettings s;
        if (!s.value("workshop/agreed", false).toBool() || qEnvironmentVariableIsSet("BONK_WORKSHOP_ASK")) {
            QMessageBox box(this);
            box.setWindowTitle(QStringLiteral("Manage Workshop"));
            box.setIcon(QMessageBox::Question);
            box.setText(QStringLiteral("<b>Use your Steam profile for the Workshop?</b>"));
            box.setInformativeText(QStringLiteral("%1<br><br>Bonk only uses your Steam profile to list your Workshop addons and to upload the ones "
                                                  "you publish from here. It doesn't read anything else, and it never sees your password: "
                                                  "Garry's Mod's own gmpublish talks to Steam.")
                                       .arg(st.persona.isEmpty() ? QStringLiteral("Steam is running.")
                                                                 : QStringLiteral("Steam is running and signed in as <b>%1</b>.").arg(st.persona.toHtmlEscaped())));
            auto *dontAsk = new QCheckBox(QStringLiteral("Don't ask again"));
            box.setCheckBox(dontAsk);
            box.setStandardButtons(QMessageBox::Ok | QMessageBox::No);
            box.setDefaultButton(QMessageBox::Ok);
            if (dev) {
                box.show();
                QApplication::processEvents();
                box.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".ask.png"));
                box.hide();
            } else {
                if (box.exec() != QMessageBox::Ok) return;
                if (dontAsk->isChecked()) s.setValue("workshop/agreed", true);
            }
        }
        WorkshopDialog d(this, project, sf, st, thumbRenderer(), [](bool on) { bonk_thumb_grid(on); }, [] { return true; });
        d.status = [this](const QString &m) { statusBar()->showMessage(m, 8000); };
        if (dev) {
            if (qEnvironmentVariableIsSet("BONK_WORKSHOP_FAKE")) { // "list output file,details json file"
                const QStringList f = qEnvironmentVariable("BONK_WORKSHOP_FAKE").split(QLatin1Char(','));
                QFile a(f.value(0)), b(f.value(1));
                a.open(QIODevice::ReadOnly);
                b.open(QIODevice::ReadOnly);
                d.fakeList(QString::fromUtf8(a.readAll()), b.readAll());
            }
            d.show();
            if (qEnvironmentVariableIsSet("BONK_WORKSHOP_REFRESH")) d.devRefresh();
            if (qEnvironmentVariableIsSet("BONK_WORKSHOP_SELECT")) d.devSelect(qEnvironmentVariable("BONK_WORKSHOP_SELECT"));
            if (qEnvironmentVariableIsSet("BONK_WORKSHOP_SNAP")) d.devSnap(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".snap.png"));
            for (int i = 0; i < 5; ++i) QApplication::processEvents();
            d.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".dialog.png"));
            if (qEnvironmentVariableIsSet("BONK_WORKSHOP_PUBLISH")) {
                d.devPublish(qEnvironmentVariable("BONK_WORKSHOP_PUBLISH"));
                QElapsedTimer t;
                t.start();
                while (t.elapsed() < 6000) QApplication::processEvents(QEventLoop::AllEvents, 50);
                for (QWidget *top : QApplication::topLevelWidgets())
                    if (top->isVisible() && top->windowTitle().startsWith(QStringLiteral("Publishing"))) top->grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".publish.png"));
            }
            return;
        }
        d.exec();
    }

    /// A prefab file dropped on view `view` at `at`.
    void dropPrefab(const QString &file, int view, QPointF at) {
        PrefabInfo p;
        p.file = file;
        p.name = QFileInfo(file).completeBaseName();
        p.shared = QFileInfo(file).absoluteFilePath().startsWith(QFileInfo(sharedPrefabDir()).absoluteFilePath() + QLatin1Char('/'));
        p.builtin = isTcPrefab(file);
        if (p.builtin) p.shared = true;
        placePrefab(p, view, at);
    }

    /// Place a prefab: dropped in a view (view, at), or under the mouse (view -1).
    void placePrefab(const PrefabInfo &p, int view, QPointF at) {
        const QString text = prefabText(p, project.isOpen() ? project.texturesDir() : QString());
        if (!text.contains(QStringLiteral("BonkModel"))) {
            statusBar()->showMessage(QStringLiteral("Couldn't read the prefab %1").arg(p.name), 5000);
            return;
        }
        const int fetched = fetchClipboardTextures(text);
        const QByteArray t = text.toUtf8();
        handle(bonk_place_prefab(t.constData(), view, float(at.x()), float(at.y()), prefabs->keepHeight(), float(p.lift())),
               view >= 0 ? views[view] : views[1]);
        if (fetched)
            statusBar()->showMessage(QStringLiteral("Placed %1 and copied in %2 of its texture%3").arg(p.name).arg(fetched).arg(fetched == 1 ? QString() : QStringLiteral("s")), 6000);
        if (view >= 0) views[view]->setFocus(Qt::OtherFocusReason);
    }

    int fetchClipboardTextures(const QString &text) {
        if (!project.isOpen()) return 0;
        static const QRegularExpression srcRe(QStringLiteral("\"source_textures\"\\s+\"([^\"]*)\""));
        static const QRegularExpression matRe(QStringLiteral("\"mat\"\\s+\"([^\"]*)\""));
        const QString src = srcRe.match(text).captured(1);
        if (src.isEmpty() || !QFileInfo(src).isDir() || QFileInfo(src).canonicalFilePath() == QFileInfo(project.texturesDir()).canonicalFilePath())
            return 0;
        QSet<QString> want;
        for (auto it = matRe.globalMatch(text); it.hasNext();) {
            const QString m = it.next().captured(1);
            if (!m.startsWith(QStringLiteral("tools/"))) want.insert(m);
        }
        for (const TexEntry &e : library.entries) want.remove(e.key);
        if (want.isEmpty()) return 0;
        QStringList written;
        library.pauseScans(true);
        QDirIterator it(src, {QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"), QStringLiteral("*.PNG"), QStringLiteral("*.JPG"), QStringLiteral("*.JPEG")},
                        QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString f = it.next();
            const QString rel = QDir(src).relativeFilePath(f);
            const QString key = cleanGamePath(rel.left(rel.lastIndexOf(QLatin1Char('.'))));
            if (!want.contains(key)) continue;
            const QString dest = project.texturesDir() + QLatin1Char('/') + rel;
            if (QFileInfo::exists(dest)) continue;
            QDir().mkpath(QFileInfo(dest).absolutePath());
            if (QFile::copy(f, dest)) {
                written << dest;
                want.remove(key);
                const QString side = MatProps::sidecarFor(f);
                if (QFileInfo::exists(side)) QFile::copy(side, MatProps::sidecarFor(dest));
            }
        }
        library.markAsked(written);
        library.pauseScans(false);
        return int(written.size());
    }

    // ---------------------------------------------------------- overlaps

    /// Tools → Find Overlapping Brushes: a list; clicking one selects the pair.
    void findOverlaps() {
        const QString r = QString::fromUtf8(bonk_overlap_scan());
        const QStringList lines = r.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        if (lines.isEmpty()) {
            QMessageBox::information(this, QStringLiteral("Overlapping brushes"),
                                     QStringLiteral("No brushes overlap. (Brushes that only touch are fine.)"));
            return;
        }
        auto *d = new QDialog(this);
        d->setAttribute(Qt::WA_DeleteOnClose);
        d->setWindowTitle(QStringLiteral("Overlapping brushes"));
        auto *v = new QVBoxLayout(d);
        int dups = 0;
        for (const QString &l : lines) dups += l.section(QLatin1Char(' '), 3, 3) == QStringLiteral("1");
        auto *info = new QLabel(QStringLiteral("<b>%1</b> pair%2 of brushes share space%3. Click one to select the pair and center the views on it.<br>"
                                               "Overlaps inside the visual model only waste triangles; in a collision model they make "
                                               "extra pieces. Visual and collision brushes aren't compared with each other.")
                                    .arg(lines.size()).arg(lines.size() == 1 ? QString() : QStringLiteral("s"))
                                    .arg(dups == 1 ? QStringLiteral(", one of them an exact duplicate (usually a leftover to delete)")
                                         : dups ? QStringLiteral(", %1 of them exact duplicates (usually leftovers to delete)").arg(dups) : QString()));
        info->setWordWrap(true);
        v->addWidget(info);
        auto *list = new QListWidget;
        for (const QString &l : lines) {
            const QStringList f = l.split(QLatin1Char(' '));
            if (f.size() < 4) continue;
            const bool dup = f[3] == QStringLiteral("1");
            auto *it = new QListWidgetItem(dup ? QStringLiteral("Duplicate: brush %1 and %2 are the same shape in the same place").arg(f[0], f[1])
                                               : QStringLiteral("Brush %1 and %2 share %3 units³").arg(f[0], f[1], QLocale().toString(f[2].toDouble(), 'f', 0)));
            it->setData(Qt::UserRole, f[0] + QLatin1Char(' ') + f[1]);
            if (dup) it->setForeground(QColor(230, 120, 60));
            list->addItem(it);
        }
        v->addWidget(list, 1);
        QObject::connect(list, &QListWidget::currentItemChanged, d, [this](QListWidgetItem *it) {
            if (!it) return;
            const QByteArray ids = it->data(Qt::UserRole).toString().toUtf8();
            handle(bonk_select_ids(ids.constData()));
        });
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Close);
        auto *again = bb->addButton(QStringLiteral("Scan Again"), QDialogButtonBox::ActionRole);
        QObject::connect(bb, &QDialogButtonBox::rejected, d, &QDialog::close);
        QObject::connect(again, &QPushButton::clicked, d, [this, d] { d->close(); QTimer::singleShot(0, this, [this] { findOverlaps(); }); });
        v->addWidget(bb);
        d->resize(560, 420);
        d->show();
    }

    void command(int c) {
        if (c == CMD_TOOL_VERTEX && !prefs.advanced && bonk_tool() == 2) return; // Simple mode has no vertex select to cycle to
        if (c == CMD_TOOL_ORIGIN && !prefs.advanced) { // O / 5: the Origin tool is Advanced only
            statusBar()->showMessage(QStringLiteral("The Origin tool is in Advanced mode (Settings → Editing)"), 3000);
            return;
        }
        handle(bonk_command(c));
        if (c == CMD_TOOL_FACE && bonk_tool() == 6) showPicker(); // Paint brings its palette
        if (c == CMD_TOGGLE_SEL_BOX_MODE && bonk_sel_box_mode() != 0) {
            prefs.selBoxWait = bonk_sel_box_mode() == 2; // the same choice as Settings → Editing
            prefs.save();
        }
        if (c == CMD_TOGGLE_BOX_TOUCH || c == CMD_TOGGLE_AXIS_LOCK || c == CMD_TOGGLE_COLLISION_SOLID) {
            // remembered between sessions
            int o[4] = {0, 1, 1, 0};
            bonk_selection_options(o);
            prefs.selInsideOnly = !o[1];
            prefs.axisLock = o[2];
            prefs.collisionSolid = o[3];
            prefs.save();
            syncTool();
        }
    }

    /// Show the Texture Picker, bringing its tab to the front.
    void showPicker() {
        if (!pickerDock || bonk_editing_collision()) return;
        pickerDock->show();
        pickerDock->raise();
    }

    /// P / 6 / the Paint button: the Paint tool with the Texture Picker in view.
    /// Pressed again while both are up, it puts the picker away (Paint stays).
    void paintTool() {
        if (bonk_editing_collision()) {
            statusBar()->showMessage(QStringLiteral("Paint is off while you edit collision"), 3000);
            syncTool();
            return;
        }
        if (bonk_tool() == 6 && pickerDock->isVisible() && !pickerDock->visibleRegion().isEmpty()) {
            pickerDock->hide();
            syncTool();
            return;
        }
        command(CMD_TOOL_FACE); // shows the picker
    }

    /// Show the Texture Picker (or bring its tab to the front); hide it if it's already in view.
    void toggleTexture() {
        if (!pickerDock->isVisible()) {
            pickerDock->show();
            pickerDock->raise();
        } else if (pickerDock->visibleRegion().isEmpty()) {
            pickerDock->raise();
        } else {
            pickerDock->hide();
        }
        syncTool();
    }

    void repaintAll() {
        for (Viewport *v : views) v->update();
    }

    void updateTitle() {
        QString name = filePath.isEmpty() ? QStringLiteral("Untitled") : QFileInfo(filePath).fileName();
        if (project.isOpen()) name += QStringLiteral(" — ") + project.name;
        setWindowTitle(QStringLiteral("%1[*] — %2").arg(name, QString::fromUtf8(kAppName)));
        setWindowModified(bonk_is_dirty());
    }

    /// What's on offer right now: Simple mode hides the expert features, and
    /// collision editing hides painting and textures.
    void applyMode() {
        if (modeApplying || !panel) return;
        modeApplying = true;
        const bool adv = prefs.advanced, coll = bonk_editing_collision();
        QSet<QString> hide;
        if (coll) hide << QStringLiteral("face");
        // the Origin tool stays in Simple: its arrow sets which way the piece faces in game
        if (!adv) hide << QStringLiteral("axis-lock") << QStringLiteral("box-touch") << QStringLiteral("vertex-pick");
        int t = bonk_tool();
        if ((coll && t == 6)) handle(bonk_command(CMD_TOOL_SELECT)); // Paint → Select
        if (!adv && bonk_vertex_pick()) handle(bonk_command(CMD_TOGGLE_VERTEX_PICK));
        int o[4] = {0, 1, 1, 0};
        bonk_selection_options(o);
        if (!adv) {
            // what Simple leaves: the box takes what it touches, no axis lock, solid collision
            if (!o[1]) handle(bonk_command(CMD_TOGGLE_BOX_TOUCH));
            if (o[2]) handle(bonk_command(CMD_TOGGLE_AXIS_LOCK));
            if (!o[3]) handle(bonk_command(CMD_TOGGLE_COLLISION_SOLID));
        }
        if (pickerDock) {
            if (coll && pickerDock->isVisible()) {
                pickerDock->hide();
                pickerHiddenForCollision = true;
                if (layersDock) layersDock->raise();
            } else if (!coll && pickerHiddenForCollision) {
                pickerDock->show();
                pickerHiddenForCollision = false;
            }
            pickerDock->toggleViewAction()->setEnabled(!coll);
        }
        if (appliedMode != int(adv)) {
            if (adv && appliedMode == 0) {
                // back to Advanced: the choices you had there
                bonk_selection_options(o);
                if (o[1] == prefs.selInsideOnly) handle(bonk_command(CMD_TOGGLE_BOX_TOUCH));
                if (bool(o[2]) != prefs.axisLock) handle(bonk_command(CMD_TOGGLE_AXIS_LOCK));
                if (bool(o[3]) != prefs.collisionSolid) handle(bonk_command(CMD_TOGGLE_COLLISION_SOLID));
            }
            appliedMode = int(adv);
            for (QDockWidget *d : {prefabsDock, variantsDock}) {
                if (!d) continue;
                d->toggleViewAction()->setVisible(adv);
                if (!adv) d->hide();
            }
            if (adv && prefabsDock && !prefabsDock->isVisible() && QSettings().value("window/simpleHidPanels", false).toBool()) {
                prefabsDock->show();
                variantsDock->show();
                tabifyDockWidget(layersDock, prefabsDock);
                tabifyDockWidget(prefabsDock, variantsDock);
                QTimer::singleShot(0, this, [this] { (pickerDock->isVisible() ? pickerDock : layersDock)->raise(); });
            }
            QSettings().setValue("window/simpleHidPanels", !adv);
            for (QAction *a : {importVmfAct, savePrefabAct, lookMenuAct})
                if (a) a->setVisible(adv);
            if (layers) {
                layers->simple = !adv;
            }
        }
        if (layers) {
            layers->ghostRow->setVisible(coll && adv);
            if (layers->lookRowW) layers->lookRowW->setVisible(adv);
        }
        panel->setHidden(hide);
        modeApplying = false;
    }

    void syncTool() {
        applyMode();
        int t = bonk_tool();
        const int bmode = bonk_bisect_delete();
        toolSelect->setChecked(t == 0);
        toolBlock->setChecked(t == 1);
        toolVertex->setChecked(t == 2);
        toolBisect->setChecked(t == 3);
        toolMannequin->setChecked(t == 4 && !bonk_place_kind());
        toolOrigin->setChecked(t == 5);
        toolFace->setChecked(t == 6);
        toolBisect->setText(bmode == 0 ? QStringLiteral("B&isect Tool (Split)")
                            : bmode == 1 ? QStringLiteral("B&isect Tool (Split && Delete Smaller)") : QStringLiteral("B&isect Tool (Split && Delete Larger)"));
        if (showMannequins) showMannequins->setChecked(bonk_show_mannequins());
        if (showTcGrid) showTcGrid->setChecked(bonk_show_tc_grid());
        if (ignoreGroupsAct) ignoreGroupsAct->setChecked(bonk_view_flags() & 1);
        if (nodraw2dAct) nodraw2dAct->setChecked(prefs.nd2d);
        if (edges3dAct) edges3dAct->setChecked(bonk_show_edges());
        if (lookGhost) {
            lookGhost->setChecked(!prefs.collisionSolid);
            lookSolid->setChecked(prefs.collisionSolid);
        }
        if (layers) layers->syncCollisionLook(prefs.collisionSolid);
        if (panel) panel->sync(t, bmode, prefs.greyTools);
        if (picker) picker->setTool(t);
        if (prefs.rememberBisect && bmode != prefs.bisectMode) {
            prefs.bisectMode = bmode;
            QSettings().setValue("tools/bisectMode", bmode);
        }
    }

    /// Tool shortcuts: a letter each, and the number keys 1–6.
    void applyToolKeys() {
        auto keys = [](QAction *a, int digit, int letter) {
            QList<QKeySequence> ks;
            if (letter) ks << QKeySequence(letter);
            ks << QKeySequence(digit);
            a->setShortcuts(ks);
        };
        keys(toolSelect, Qt::Key_1, 0); // Esc also deselects and comes back here
        keys(toolBlock, Qt::Key_2, Qt::Key_N);
        keys(toolVertex, Qt::Key_3, Qt::Key_V);
        keys(toolBisect, Qt::Key_4, Qt::Key_B);
        keys(toolOrigin, Qt::Key_5, Qt::Key_O);
        keys(toolFace, Qt::Key_6, Qt::Key_P);
    }

    void setCapture(bool on) {
        Viewport *v = views[0];
        if (on == captured) return;
        captured = on;
        if (on) {
            v->setFocus(Qt::OtherFocusReason);
            v->grabMouse(Qt::BlankCursor);
            v->grabKeyboard();
            v->center = v->rect().center();
            QCursor::setPos(v->mapToGlobal(v->center));
            v->rel.reset(); // the first move says where the cursor really is
        } else {
            v->releaseKeyboard();
            v->releaseMouse();
            v->setCursor(Qt::ArrowCursor);
        }
    }

    // ---------------------------------------------------------------- files

    QString lastDir() const {
        if (project.isOpen()) return project.modelsDir();
        QSettings s;
        QString d = s.value("files/lastDir").toString();
        return d.isEmpty() ? QDir::homePath() : d;
    }
    void rememberDir(const QString &path) {
        QSettings s;
        s.setValue("files/lastDir", QFileInfo(path).absolutePath());
    }

    bool loadFile(const QString &path) {
        if (path.endsWith(QStringLiteral(".bonkpj"), Qt::CaseInsensitive)) return openProjectFile(path);
        QByteArray p = rustPath(path);
        if (bonk_load(p.constData()) != 0) {
            QMessageBox::critical(this, QStringLiteral("Couldn't open model"), QString::fromUtf8(bonk_last_error()));
            return false;
        }
        filePath = QFileInfo(path).absoluteFilePath();
        rememberDir(filePath);
        addRecentModel(filePath);
        rebuildRecentModels();
        syncTextureAlpha(); // its overrides may differ
        if (sandboxedFile(filePath)) { // only the file is reachable: no project, nothing to look for
            handle(F_R3D | F_R2D | F_TOOL);
            return true;
        }
        // A model inside a project brings its project (and textures) along.
        QString pj = findProjectFor(filePath);
        if (!pj.isEmpty() && QFileInfo(pj).absoluteFilePath() != project.file) setProject(pj, false);
        handle(F_R3D | F_R2D | F_TOOL);
        // textures it uses that the project doesn't have (it moved): offer to find them
        if (qEnvironmentVariableIsSet("BONK_SCREENSHOT")) findMissingTextures(false);
        else QTimer::singleShot(0, this, [this] { findMissingTextures(false); });
        return true;
    }

    bool saveTo(const QString &path) {
        // First save inside a project: give the model its default game path.
        if (QString::fromUtf8(bonk_model_path()).isEmpty() && project.isOpen()) {
            QByteArray mp = project.defaultModelPath(QFileInfo(path).completeBaseName()).toUtf8();
            bonk_set_model_path(mp.constData());
        }
        QByteArray p = rustPath(path);
        if (bonk_save(p.constData()) != 0) {
            QMessageBox::critical(this, QStringLiteral("Couldn't save model"), QString::fromUtf8(bonk_last_error()));
            return false;
        }
        filePath = QFileInfo(path).absoluteFilePath();
        rememberDir(filePath);
        addRecentModel(filePath);
        rebuildRecentModels();
        statusBar()->showMessage(QStringLiteral("Saved %1. Bonk!").arg(QFileInfo(path).fileName()), 4000);
        saveFlash.start();
        handle(0);
        repaintAll();
        return true;
    }

    bool save() { return filePath.isEmpty() ? saveAs() : saveTo(filePath); }

    bool saveAs() {
        QString start = filePath.isEmpty() ? lastDir() + QStringLiteral("/untitled.bpmdl") : filePath;
        QString path = QFileDialog::getSaveFileName(this, QStringLiteral("Save model"), start,
                                                    QStringLiteral("Bonk! models (*.bpmdl)"));
        if (path.isEmpty()) return false;
        if (!path.endsWith(QStringLiteral(".bpmdl"), Qt::CaseInsensitive)) path += QStringLiteral(".bpmdl");
        return saveTo(path);
    }

    void open() {
        if (!maybeSave()) return;
        QString path = QFileDialog::getOpenFileName(this, QStringLiteral("Open model"), lastDir(),
                                                    QStringLiteral("Bonk! models (*.bpmdl);;Bonk! projects (*.bonkpj);;All files (*)"));
        if (!path.isEmpty()) loadFile(path);
    }

    void newModel() {
        if (!maybeSave()) return;
        filePath.clear();
        command(CMD_NEW);
    }

    /// The Furnish catalogue icon: the base look, three-quarter view, transparent. Null when nothing is drawn.
    QImage pieceIcon(int px) {
        ThumbCam cam;
        cam.yaw = -55.0; // from the front (Bonk's south) and a little to the side
        cam.pitch = 22.0;
        cam.fov = 30.0;
        float fit[4] = {0, 0, 0, 0};
        if (bonk_preview_fit(0, "", 0, float(cam.yaw), float(cam.pitch), float(cam.fov), 1.0f, fit) != 0) return QImage();
        cam.tx = fit[0];
        cam.ty = fit[1];
        cam.tz = fit[2];
        cam.dist = fit[3];
        return renderPreview(0, QString(), 0, cam, px, px, false, nullptr);
    }

    void modelProperties() {
        ModelPropertiesDialog d(this, project, modelStem(), pieceIcon(144));
        if (d.exec() == QDialog::Accepted) {
            updateTitle();
            handle(0);
        }
    }

    /// The model file's name ("untitled" before it's saved).
    QString modelStem() const { return filePath.isEmpty() ? QStringLiteral("untitled") : QFileInfo(filePath).completeBaseName(); }

    // ---------------------------------------------------------------- projects

    /// Make `path` the open project. With `freshModel`, also start a new model
    /// (asking to save the current one first).
    bool setProject(const QString &path, bool freshModel) {
        Project p;
        QString err;
        if (!p.load(path, &err)) {
            QMessageBox::critical(this, QStringLiteral("Couldn't open project"), err);
            return false;
        }
        if (freshModel) {
            if (!maybeSave()) return false;
            filePath.clear();
            bonk_command(CMD_NEW);
        }
        p.createFolders(&err); // fill in anything missing (e.g. a fresh git checkout)
        project = p;
        addRecentProject(project.file);
        library.setProject(&project);
        if (prefabs) prefabs->refresh();
        rebuildRecentMenu();
        statusBar()->showMessage(QStringLiteral("Project %1: %2 texture%3").arg(project.name).arg(library.entries.size())
                                 .arg(library.entries.size() == 1 ? QString() : QStringLiteral("s")), 4000);
        handle(F_R3D | F_R2D | F_TOOL);
        return true;
    }

    bool openProjectFile(const QString &path) {
        if (sandboxedFile(path)) return false;
        return setProject(QFileInfo(path).absoluteFilePath(), true);
    }

    /// In the Flatpak, a file from outside what Bonk may see (an external drive,
    /// say) comes through the document portal as that one file, at
    /// /run/user/<id>/doc/…: the folder around it (the project, its textures)
    /// can't be read. Says so (once per file) and returns true for such a file.
    bool sandboxedFile(const QString &path) {
        const QString abs = QFileInfo(path).absoluteFilePath();
        static const QRegularExpression portal(QStringLiteral("^/run/(flatpak/doc|user/\\d+/doc)/"));
        const bool flatpak = !qEnvironmentVariableIsEmpty("FLATPAK_ID") || QFileInfo::exists(QStringLiteral("/.flatpak-info"));
        if ((!flatpak && !qEnvironmentVariableIsSet("BONK_FAKE_PORTAL")) || !portal.match(abs).hasMatch()) return false;
        static QSet<QString> told;
        if (told.contains(abs)) return true;
        told.insert(abs);
        // where it really is, when the portal says (newer portals do)
        QString real;
#ifndef _WIN32
        {
            char buf[4096];
            const QByteArray f = QFile::encodeName(abs);
            const ssize_t n = getxattr(f.constData(), "user.document-portal.host-path", buf, sizeof buf - 1);
            if (n > 0) real = QString::fromUtf8(buf, int(n)).trimmed();
        }
#endif
        const QString where = real.isEmpty() ? QStringLiteral("outside your home folder") : QStringLiteral("in %1").arg(QFileInfo(real).absolutePath().toHtmlEscaped());
        const QString dir = real.isEmpty() ? QStringLiteral("/run/media") : QFileInfo(real).absolutePath().section(QLatin1Char('/'), 0, 3);
        const QString id = qEnvironmentVariableIsEmpty("FLATPAK_ID") ? QStringLiteral("io.github.ffseestevanli_oss.bonk") : qEnvironmentVariable("FLATPAK_ID");
        const QString cmd = QStringLiteral("flatpak override --user --filesystem=%1 %2").arg(dir, id);
        const QString msg = QStringLiteral("<b>Bonk can only see this one file, not the folder it's in.</b><br><br>"
                                           "%1 is %2, where the Flatpak version of Bonk isn't allowed to look, so it came in "
                                           "through Flatpak's file portal on its own. Its project (textures, other models, the addon "
                                           "folder) can't be read, so the model would open without textures and nothing could be saved "
                                           "next to it.<br><br>Either <b>move the project into your home folder</b> (Bonk Projects, Documents…), "
                                           "or let Bonk see that drive: run this in a terminal, then restart Bonk:<br><br><tt>%3</tt>")
                                .arg(QFileInfo(abs).fileName().toHtmlEscaped(), where, cmd.toHtmlEscaped());
        if (qEnvironmentVariableIsSet("BONK_SCREENSHOT")) {
            fprintf(stderr, "sandboxed: %s\n", qPrintable(cmd));
            return true;
        }
        QMessageBox box(QMessageBox::Warning, QStringLiteral("Outside what Bonk can see"), msg, QMessageBox::Ok, this);
        QPushButton *copyBtn = box.addButton(QStringLiteral("Copy Command"), QMessageBox::ActionRole);
        box.exec();
        if (box.clickedButton() == copyBtn) QApplication::clipboard()->setText(cmd);
        return true;
    }

    void openProject() {
        QString path = QFileDialog::getOpenFileName(this, QStringLiteral("Open project"), defaultProjectsDir(),
                                                    QStringLiteral("Bonk! projects (*.bonkpj)"));
        if (!path.isEmpty()) openProjectFile(path);
    }

    void newProject() {
        ProjectDialog d(this);
        if (d.exec() == QDialog::Accepted) openProjectFile(d.result.file);
    }

    void projectSettings() {
        if (!project.isOpen()) return;
        ProjectDialog d(this, &project);
        if (d.exec() == QDialog::Accepted) {
            project = d.result;
            library.setProject(&project);
            handle(0);
        }
    }

    void closeProject() {
        if (!project.isOpen() || !maybeSave()) return;
        project = Project();
        library.setProject(&project);
        if (prefabs) prefabs->refresh();
        filePath.clear();
        command(CMD_NEW);
        rebuildRecentMenu();
    }

    void rebuildRecentMenu() {
        if (!recentMenu) return;
        recentMenu->clear();
        const QStringList rec = recentProjects();
        for (const QString &r : rec) {
            QAction *a = recentMenu->addAction(QStringLiteral("%1   (%2)").arg(QFileInfo(r).completeBaseName(),
                                               tildePath(QFileInfo(r).absolutePath())));
            QObject::connect(a, &QAction::triggered, this, [this, r] { openProjectFile(r); });
        }
        if (rec.isEmpty()) recentMenu->addAction(QStringLiteral("(none yet)"))->setEnabled(false);
        if (projectSettingsAct) projectSettingsAct->setEnabled(project.isOpen());
        if (closeProjectAct) closeProjectAct->setEnabled(project.isOpen());
    }

    void rebuildRecentModels() {
        if (!recentModelsMenu) return;
        recentModelsMenu->clear();
        const QStringList rec = recentModels();
        QSettings().setValue("models/recent", rec); // prune missing files
        for (const QString &r : rec) {
            QAction *a = recentModelsMenu->addAction(modelLabel(r));
            a->setToolTip(tildePath(r));
            QObject::connect(a, &QAction::triggered, this, [this, r] { openRecentModel(r); });
        }
        if (rec.isEmpty()) recentModelsMenu->addAction(QStringLiteral("(none yet)"))->setEnabled(false);
        recentModelsMenu->addSeparator();
        QAction *clr = recentModelsMenu->addAction(QStringLiteral("Clear Recent Models"));
        clr->setEnabled(!rec.isEmpty());
        QObject::connect(clr, &QAction::triggered, this, [this] {
            QSettings().remove("models/recent");
            rebuildRecentModels();
        });
    }

    void openRecentModel(const QString &path) {
        if (!maybeSave()) return;
        loadFile(path);
    }

    /// Ctrl+Shift+O: the most recent model that isn't the one already open.
    void reopenLast() {
        for (const QString &r : recentModels())
            if (r != filePath) {
                openRecentModel(r);
                return;
            }
        statusBar()->showMessage(QStringLiteral("No other recent model to reopen."), 3000);
    }

    GuideWindow *guide = nullptr;

    /// The guide page for what you're doing right now.
    QString contextPage() const {
        QWidget *f = QApplication::focusWidget();
        if (f && picker && picker->isAncestorOf(f)) return QStringLiteral("textures");
        if (f && layers && layers->isAncestorOf(f)) return QStringLiteral("groups");
        if (f && budget && budget->isAncestorOf(f)) return QStringLiteral("budget");
        if (bonk_editing_collision()) return QStringLiteral("collision");
        switch (bonk_tool()) {
        case 1: return QStringLiteral("drawing");
        case 2: case 3: return QStringLiteral("vertices");
        case 6: return QStringLiteral("face");
        default: return QStringLiteral("selecting");
        }
    }

    void openGuide(const QString &page) {
        if (!guide) {
            guide = new GuideWindow(this);
            guide->build();
        }
        guide->showPage(page);
    }

    void startScreen() {
        StartScreen st(this);
        st.exec();
        prefs.startScreen = QSettings().value("ui/startScreen", true).toBool();
        switch (st.choice) {
        case StartScreen::NewProject: newProject(); break;
        case StartScreen::OpenProject: openProject(); break;
        case StartScreen::OpenRecent: openProjectFile(st.recentPath); break;
        case StartScreen::OpenModel: loadFile(st.recentPath); break;
        default: break;
        }
    }

    /// Make sure a project is open (offering to create or open one).
    bool ensureProject() {
        if (project.isOpen()) return true;
        QMessageBox box(QMessageBox::Information, QStringLiteral("Textures live in a project"),
                        QStringLiteral("Textures are kept in a project's assets/Textures folder, so they can be "
                                       "shared by every model in it. Create or open a project first."),
                        QMessageBox::Cancel, this);
        QPushButton *nb = box.addButton(QStringLiteral("New Project…"), QMessageBox::AcceptRole);
        QPushButton *ob = box.addButton(QStringLiteral("Open Project…"), QMessageBox::AcceptRole);
        box.exec();
        if (box.clickedButton() == nb) newProject();
        else if (box.clickedButton() == ob) openProject();
        return project.isOpen();
    }

    // ---- missing textures: a model moved out of its project, or into another one

    /// Textures the open model uses that the project doesn't have.
    QStringList missingTextures() const {
        QStringList out;
        for (const QString &m : QString::fromUtf8(bonk_used_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts))
            if (!m.startsWith(QStringLiteral("tools/")) && !library.find(m) && !out.contains(m)) out << m;
        return out;
    }

    /// The images under a textures folder, by material name (how Bonk names them).
    static QHash<QString, QString> texturesByKey(const QString &root) {
        QHash<QString, QString> map;
        QDirIterator it(root, {QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"), QStringLiteral("*.PNG"),
                               QStringLiteral("*.JPG"), QStringLiteral("*.JPEG")}, QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString f = it.next();
            const QString rel = QDir(root).relativeFilePath(f);
            const QString key = cleanGamePath(rel.left(rel.size() - QFileInfo(f).suffix().size() - 1));
            if (!map.contains(key)) map.insert(key, f);
        }
        return map;
    }

    /// Other projects' textures folders: recent projects and those in Bonk Projects.
    QStringList otherTextureRoots() const {
        QStringList pjs = recentProjects();
        QDirIterator it(defaultProjectsDir(), {QStringLiteral("*.bonkpj")}, QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString f = it.next();
            if (QDir(defaultProjectsDir()).relativeFilePath(f).count(QLatin1Char('/')) <= 3) pjs << f;
        }
        QStringList roots;
        for (const QString &pj : pjs) {
            const QString root = QFileInfo(pj).absolutePath() + QStringLiteral("/assets/Textures");
            if (project.isOpen() && QFileInfo(root) == QFileInfo(project.texturesDir())) continue;
            if (QFileInfo(root).isDir() && !roots.contains(root)) roots << root;
        }
        return roots;
    }

    /// Copy an image (and its material settings) into the project as `key`.
    bool copyTextureIn(const QString &src, const QString &key) {
        const QString dest = project.texturesDir() + QLatin1Char('/') + key + QLatin1Char('.') + QFileInfo(src).suffix().toLower();
        QDir().mkpath(QFileInfo(dest).absolutePath());
        if (QFileInfo::exists(dest)) return true;
        if (!QFile::copy(src, dest)) return false;
        const QString side = MatProps::sidecarFor(src);
        if (QFileInfo::exists(side)) QFile::copy(side, MatProps::sidecarFor(dest));
        return true;
    }

    /// After opening a model (or from Tools): its textures that aren't in the
    /// project are looked for in the other projects, then in a folder you pick,
    /// and copied in under the names the model uses.
    void findMissingTextures(bool fromMenu) {
        const bool dev = qEnvironmentVariableIsSet("BONK_SCREENSHOT");
        QStringList missing = missingTextures();
        if (missing.isEmpty()) {
            if (fromMenu) statusBar()->showMessage(QStringLiteral("Every texture this model uses is in the project. Bonk!"), 4000);
            return;
        }
        // where they are: the first other project that has each one
        QHash<QString, QString> found;   // key → image
        QStringList where;               // projects they came from
        for (const QString &root : otherTextureRoots()) {
            const QHash<QString, QString> map = texturesByKey(root);
            bool used = false;
            for (const QString &k : missing)
                if (!found.contains(k) && map.contains(k)) {
                    found.insert(k, map.value(k));
                    used = true;
                }
            if (used) where << QFileInfo(root).dir().absolutePath().section(QLatin1Char('/'), -2, -2);
            if (found.size() == missing.size()) break;
        }
        if (!project.isOpen()) {
            if (dev) return;
            // no project: open the one that has them, or make / open one
            QString pjFile;
            for (const QString &f : found) {
                pjFile = findProjectFor(f);
                if (!pjFile.isEmpty()) break;
            }
            QMessageBox box(QMessageBox::Question, QStringLiteral("Textures not found"),
                            QStringLiteral("This model uses %1 texture%2, and no project is open to find them in.")
                                .arg(missing.size()).arg(missing.size() == 1 ? QString() : QStringLiteral("s")),
                            QMessageBox::Cancel, this);
            QPushButton *openIt = pjFile.isEmpty() ? nullptr
                                  : box.addButton(QStringLiteral("Open %1").arg(QFileInfo(pjFile).completeBaseName()), QMessageBox::AcceptRole);
            QPushButton *other = box.addButton(QStringLiteral("Choose a Project…"), QMessageBox::AcceptRole);
            box.exec();
            if (openIt && box.clickedButton() == openIt) setProject(pjFile, false);
            else if (box.clickedButton() == other && ensureProject()) findMissingTextures(fromMenu);
            return;
        }
        const QString list = [&] {
            QStringList l;
            for (int i = 0; i < missing.size() && i < 8; ++i) l << missing[i];
            return l.join(QStringLiteral(", ")) + (missing.size() > 8 ? QStringLiteral("…") : QString());
        }();
        QMessageBox box(QMessageBox::Question, QStringLiteral("Textures not in this project"),
                        QStringLiteral("<b>This model uses %1 texture%2 that %3 doesn't have.</b>")
                            .arg(missing.size()).arg(missing.size() == 1 ? QString() : QStringLiteral("s"), project.name.toHtmlEscaped()),
                        QMessageBox::NoButton, this);
        QString info = list.toHtmlEscaped() + QStringLiteral("<br><br>");
        if (!found.isEmpty())
            info += QStringLiteral("Found %1 of them in %2. Copy them in? They keep their names, so the model finds them.")
                        .arg(found.size()).arg(where.join(QStringLiteral(", ")).toHtmlEscaped());
        else
            info += QStringLiteral("They aren't in your other projects. Point Bonk at a folder with the images (an old project's "
                                   "assets/Textures, or any folder): they're matched by name and copied in under the names the model uses.");
        box.setInformativeText(info);
        QPushButton *copyBtn = found.isEmpty() ? nullptr : box.addButton(QStringLiteral("Copy Them In"), QMessageBox::AcceptRole);
        QPushButton *folderBtn = box.addButton(QStringLiteral("Find in a Folder…"), QMessageBox::ActionRole);
        box.addButton(QStringLiteral("Not Now"), QMessageBox::RejectRole);
        if (copyBtn) box.setDefaultButton(copyBtn);
        QAbstractButton *clicked = nullptr;
        QString folder;
        if (dev) { // developer aid: copy what was found, or search BONK_MISSING_FOLDER
            folder = qEnvironmentVariable("BONK_MISSING_FOLDER");
            clicked = copyBtn && folder.isEmpty() ? static_cast<QAbstractButton *>(copyBtn) : static_cast<QAbstractButton *>(folderBtn);
        } else {
            box.exec();
            clicked = box.clickedButton();
        }
        if (clicked == folderBtn) {
            if (folder.isEmpty())
                folder = QFileDialog::getExistingDirectory(this, QStringLiteral("Folder with the missing textures"),
                                                           QSettings().value("files/importDir", QDir::homePath()).toString());
            if (folder.isEmpty()) return;
            found.clear();
            const QHash<QString, QString> map = texturesByKey(folder);
            QHash<QString, QStringList> byName; // file name → images, for folders laid out differently
            for (auto it = map.begin(); it != map.end(); ++it) byName[it.key().section(QLatin1Char('/'), -1)] << it.value();
            for (const QString &k : missing) {
                if (map.contains(k)) found.insert(k, map.value(k));
                else if (byName.value(k.section(QLatin1Char('/'), -1)).size() == 1) found.insert(k, byName.value(k.section(QLatin1Char('/'), -1)).first());
            }
        } else if (clicked != copyBtn || !copyBtn) {
            return;
        }
        int n = 0;
        QStringList failed;
        library.pauseScans(true);
        for (auto it = found.begin(); it != found.end(); ++it) {
            if (copyTextureIn(it.value(), it.key())) ++n;
            else failed << it.key();
        }
        library.pauseScans(false);
        library.scan();
        const QStringList still = missingTextures();
        if (dev) fprintf(stderr, "missing-textures copied %d, still missing %lld\n", n, (long long)still.size());
        handle(F_R3D | F_R2D);
        QString msg = QStringLiteral("Copied %1 texture%2 into %3.").arg(n).arg(n == 1 ? QString() : QStringLiteral("s"), project.name);
        if (!still.isEmpty()) msg += QStringLiteral(" %1 still missing: %2").arg(still.size()).arg(still.join(QStringLiteral(", ")));
        if (!failed.isEmpty()) msg += QStringLiteral(" Couldn't copy: %1").arg(failed.join(QStringLiteral(", ")));
        if (dev || still.isEmpty()) statusBar()->showMessage(msg, 8000);
        else QMessageBox::information(this, QStringLiteral("Textures"), msg + QStringLiteral("<br><br>Tools → Find Missing Textures… tries again."));
    }

    /// Import button: pick images, then copy them in.
    void importTextures() {
        if (!ensureProject()) return;
        QStringList files = QFileDialog::getOpenFileNames(this, QStringLiteral("Import textures"),
                                                          QSettings().value("files/importDir", QDir::homePath()).toString(),
                                                          QStringLiteral("Images (*.png *.jpg *.jpeg *.PNG *.JPG *.JPEG)"));
        if (files.isEmpty()) return;
        QSettings().setValue("files/importDir", QFileInfo(files.first()).absolutePath());
        const QString here = picker ? picker->folder() : QString();
        importPaths(files, here, here.isEmpty());
    }

    /// Copy images (and folders of images, which become groups) into
    /// assets/Textures/<group>. With `ask`, asks which group first.
    void importPaths(const QStringList &paths, QString g, bool ask) {
        if (!ensureProject()) return;
        if (ask) {
            QStringList groups = library.groups();
            groups.prepend(QStringLiteral("(no group)"));
            int pre = std::max(0, int(groups.indexOf(QSettings().value("files/lastGroup").toString())));
            bool ok = false;
            g = QInputDialog::getItem(this, QStringLiteral("Import textures"),
                                      QStringLiteral("Put them in which group? (type a new name to make one)"), groups, pre, true, &ok);
            if (!ok) return;
            QSettings().setValue("files/lastGroup", g);
            g = g == QStringLiteral("(no group)") ? QString() : g;
        }
        g = cleanGamePath(g);
        const QString base = project.texturesDir() + (g.isEmpty() ? QString() : QLatin1Char('/') + g);
        // (source file, destination file) pairs; a folder keeps its own name and subfolders
        QList<QPair<QString, QString>> jobs;
        for (const QString &p : paths) {
            QFileInfo fi(p);
            if (fi.isDir()) {
                const QString top = base + QLatin1Char('/') + cleanGamePath(fi.fileName());
                QDirIterator it(p, {QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"), QStringLiteral("*.PNG"),
                                    QStringLiteral("*.JPG"), QStringLiteral("*.JPEG")}, QDir::Files, QDirIterator::Subdirectories);
                while (it.hasNext()) {
                    const QString f = it.next();
                    QString rel = QDir(p).relativeFilePath(QFileInfo(f).absolutePath());
                    jobs.append({f, (rel == QStringLiteral(".") ? top : top + QLatin1Char('/') + cleanGamePath(rel)) + QLatin1Char('/') + QFileInfo(f).fileName()});
                }
            } else {
                jobs.append({fi.absoluteFilePath(), base + QLatin1Char('/') + fi.fileName()});
            }
        }
        if (jobs.isEmpty()) {
            statusBar()->showMessage(QStringLiteral("No PNG or JPG files to import there."), 4000);
            return;
        }
        enum { Ask, ReplaceAll, KeepAll, SkipAll } clash = Ask;
        QStringList failed, done;
        library.pauseScans(true);
        for (auto &j : jobs) {
            QString dest = j.second;
            if (QFileInfo(j.first).absoluteFilePath() == QFileInfo(dest).absoluteFilePath()) continue; // already there
            QDir().mkpath(QFileInfo(dest).absolutePath());
            if (QFileInfo::exists(dest)) {
                int what = clash;
                if (clash == Ask) {
                    QMessageBox box(QMessageBox::Question, QStringLiteral("Texture already in the project"),
                                    QStringLiteral("<b>%1</b> is already in assets/Textures%2.")
                                        .arg(QFileInfo(dest).fileName().toHtmlEscaped(), g.isEmpty() ? QString() : QStringLiteral("/") + g.toHtmlEscaped()),
                                    QMessageBox::NoButton, this);
                    QPushButton *rep = box.addButton(QStringLiteral("Replace"), QMessageBox::AcceptRole);
                    QPushButton *keep = box.addButton(QStringLiteral("Keep Both"), QMessageBox::AcceptRole);
                    QPushButton *skip = box.addButton(QStringLiteral("Skip"), QMessageBox::RejectRole);
                    auto *all = new QCheckBox(QStringLiteral("Do this for the rest"));
                    if (jobs.size() > 1) box.setCheckBox(all);
                    box.exec();
                    what = box.clickedButton() == rep ? ReplaceAll : box.clickedButton() == keep ? KeepAll : SkipAll;
                    (void)skip;
                    if (all->isChecked()) clash = decltype(clash)(what);
                }
                if (what == SkipAll) continue;
                if (what == ReplaceAll) {
                    QFile::remove(dest);
                } else {
                    QFileInfo di(dest);
                    for (int n = 2;; ++n) {
                        QString c = di.absolutePath() + QLatin1Char('/') + di.completeBaseName() + QStringLiteral("_%1.").arg(n) + di.suffix();
                        if (!QFileInfo::exists(c)) { dest = c; break; }
                    }
                }
            }
            if (!QFile::copy(j.first, dest)) { failed << QFileInfo(j.first).fileName(); continue; }
            done << dest;
        }
        if (!failed.isEmpty()) QMessageBox::warning(this, QStringLiteral("Import"), QStringLiteral("Couldn't copy: %1").arg(failed.join(QStringLiteral(", "))));
        library.forget(done);       // replaced files get the resize offer again
        library.pauseScans(false);  // one scan: one question for the whole batch
        statusBar()->showMessage(QStringLiteral("Imported %1 texture%2%3").arg(done.size()).arg(done.size() == 1 ? QString() : QStringLiteral("s"))
                                 .arg(g.isEmpty() ? QString() : QStringLiteral(" into ") + g), 4000);
    }

    /// Convert textures to VTF: `keys`, or everything not converted yet.
    void convertTextures(const QStringList &keys) {
        if (!ensureProject()) return;
        std::vector<TexEntry> todo;
        for (const TexEntry &e : library.entries)
            if (!e.key.startsWith(QStringLiteral("colors/")) && (keys.isEmpty() ? !e.converted : keys.contains(e.key))) todo.push_back(e);
        if (todo.empty()) {
            statusBar()->showMessage(library.entries.empty() ? QStringLiteral("No textures to convert yet.")
                                                             : QStringLiteral("Everything is already converted. Bonk!"), 4000);
            return;
        }
        QProgressDialog prog(QStringLiteral("Converting textures to VTF…"), QStringLiteral("Stop"), 0, int(todo.size()), this);
        prog.setWindowModality(Qt::WindowModal);
        prog.setMinimumDuration(400);
        QStringList errors;
        int done = 0;
        for (size_t i = 0; i < todo.size(); ++i) {
            prog.setValue(int(i));
            prog.setLabelText(QStringLiteral("Converting %1…").arg(todo[i].key));
            QCoreApplication::processEvents();
            if (prog.wasCanceled()) break;
            QString err = library.convert(todo[i]);
            if (err.isEmpty()) ++done;
            else errors << QStringLiteral("%1: %2").arg(todo[i].key, err);
        }
        prog.setValue(int(todo.size()));
        library.scan();
        if (!errors.isEmpty()) QMessageBox::warning(this, QStringLiteral("Convert"), errors.join(QLatin1Char('\n')));
        statusBar()->showMessage(QStringLiteral("Converted %1 texture%2 into addon/%3/%4. Bonk!").arg(done).arg(done == 1 ? QString() : QStringLiteral("s"))
                                 .arg(project.name, project.texturePool), 5000);
    }

    // ---------------------------------------------------------------- importing from Source

    /// Materials the open model uses that are real textures (not nodraw).
    static QStringList modelMaterials() {
        QStringList out;
        for (const QString &k : QString::fromUtf8(bonk_used_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts))
            if (!k.startsWith(QStringLiteral("tools/"))) out << k;
        return out;
    }

    /// Decode a source texture to PNG at assets/Textures/<key>.png. Returns the
    /// key it ended up under ("" = skipped or failed; *why says which).
    QString importOneTexture(const MatSource &src, const QString &vtfKey, const QString &key, const MatProps &props,
                             int &clash, QString *why, QStringList &written) {
        const QByteArray data = src.read(vtfKey + QStringLiteral(".vtf"));
        if (data.isEmpty()) {
            *why = QStringLiteral("%1: no %2.vtf").arg(key, vtfKey);
            return QString();
        }
        int w = 0, h = 0;
        const uchar *px = bonk_vtf_decode(reinterpret_cast<const uchar *>(data.constData()), size_t(data.size()), &w, &h);
        if (!px) {
            *why = QStringLiteral("%1: %2").arg(key, QString::fromUtf8(bonk_last_error()));
            return QString();
        }
        const QImage img = QImage(px, w, h, w * 4, QImage::Format_RGBA8888).copy();
        QString k = key;
        QString dest = project.texturesDir() + QLatin1Char('/') + k + QStringLiteral(".png");
        if (QFileInfo::exists(dest)) {
            const QImage old = QImage(dest).convertToFormat(QImage::Format_RGBA8888);
            if (old == img) { // already here: just refresh its settings
                if (!QFileInfo::exists(MatProps::sidecarFor(dest))) props.saveSidecar(dest);
                *why = QString();
                return k;
            }
            enum { Ask = -1, Replace = 0, KeepBoth = 1, Skip = 2 };
            int what = clash;
            if (clash == Ask && !qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
                // on top of the progress window (a modal dialog of its own), not hidden behind it
                QWidget *over = importOver ? importOver : static_cast<QWidget *>(this);
                QMessageBox box(QMessageBox::Question, QStringLiteral("Texture already in the project"),
                                QStringLiteral("<b>%1</b> is already in assets/Textures, but it's a different image.").arg(k.toHtmlEscaped()),
                                QMessageBox::NoButton, over);
                QPushButton *rep = box.addButton(QStringLiteral("Replace"), QMessageBox::AcceptRole);
                QPushButton *keep = box.addButton(QStringLiteral("Keep Both"), QMessageBox::AcceptRole);
                box.addButton(QStringLiteral("Skip"), QMessageBox::RejectRole);
                auto *all = new QCheckBox(QStringLiteral("Do this for the rest"));
                box.setCheckBox(all);
                box.exec();
                what = box.clickedButton() == rep ? Replace : box.clickedButton() == keep ? KeepBoth : Skip;
                if (all->isChecked()) clash = what;
            } else if (clash == Ask) {
                what = KeepBoth;
            }
            if (what == Skip) {
                *why = QString();
                return k; // keep using the project's own
            }
            if (what == KeepBoth) {
                for (int n = 2;; ++n) {
                    const QString c = QStringLiteral("%1_%2").arg(key).arg(n);
                    if (!QFileInfo::exists(project.texturesDir() + QLatin1Char('/') + c + QStringLiteral(".png"))) {
                        k = c;
                        break;
                    }
                }
                dest = project.texturesDir() + QLatin1Char('/') + k + QStringLiteral(".png");
            }
        }
        QDir().mkpath(QFileInfo(dest).absolutePath());
        if (!img.save(dest, "PNG")) {
            *why = QStringLiteral("%1: couldn't write %2").arg(key, dest);
            return QString();
        }
        props.saveSidecar(dest);
        written << dest;
        return k;
    }

    /// Bring materials in from `src`: `keys` (material paths), or everything.
    /// Shows a summary at the end; faces of the open model follow any renames.
    void runSourceImport(const MatSource &src, QStringList keys, bool everything) {
        if (everything) keys = src.materials();
        keys.removeDuplicates();
        keys.erase(std::remove_if(keys.begin(), keys.end(), [](const QString &k) { return k.startsWith(QStringLiteral("tools/")) || k.isEmpty(); }),
                   keys.end());
        if (keys.isEmpty()) return;
        // big imports (stock HL2): say how big first
        if (everything && keys.size() > 250) {
            qint64 bytes = 0;
            for (const QString &k : keys) {
                const QByteArray head = src.read(k + QStringLiteral(".vtf"), 80);
                int info[3] = {0, 0, 0};
                if (head.size() >= 64 && bonk_vtf_info(reinterpret_cast<const uchar *>(head.constData()), size_t(head.size()), info) == 0)
                    bytes += qint64(info[0]) * info[1] * 2; // PNGs land around half the raw size
            }
            if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES") &&
                QMessageBox::question(this, QStringLiteral("That's a lot of textures"),
                                      QStringLiteral("%1 holds <b>%2 materials</b>, about <b>%3</b> of PNGs once decoded into this project.<br><br>"
                                                     "Import them all?")
                                          .arg(src.describe().toHtmlEscaped(), QLocale().toString(keys.size()),
                                               QLocale().formattedDataSize(bytes, 1, QLocale::DataSizeTraditionalFormat)),
                                      QMessageBox::Yes | QMessageBox::Cancel) != QMessageBox::Yes)
                return;
        }
        QProgressDialog prog(QStringLiteral("Importing textures…"), QStringLiteral("Stop"), 0, int(keys.size()), this);
        prog.setWindowModality(Qt::WindowModal);
        prog.setMinimumDuration(300);
        importOver = &prog;
        library.pauseScans(true);
        struct Reset { QWidget **p; ~Reset() { *p = nullptr; } } resetOver{&importOver};
        int clash = -1, imported = 0;
        QStringList missing, problems, written;
        QList<QPair<QString, QString>> renamed;
        for (int i = 0; i < keys.size(); ++i) {
            prog.setValue(i);
            prog.setLabelText(QStringLiteral("Importing %1…").arg(keys[i]));
            QCoreApplication::processEvents();
            if (prog.wasCanceled()) break;
            const QString key = keys[i];
            if (!src.has(key + QStringLiteral(".vmt"))) {
                missing << key;
                continue;
            }
            const SourceVmt vmt = SourceVmt::load(src, key);
            if (!vmt.ok) {
                problems << QStringLiteral("%1: couldn't read its VMT").arg(key);
                continue;
            }
            const QString base = SourceVmt::clean(vmt.params.value(QStringLiteral("$basetexture")));
            if (base.isEmpty()) {
                problems << QStringLiteral("%1: no $basetexture (a %2 material)").arg(key, vmt.shader);
                continue;
            }
            MatProps props = vmt.props();
            const QString clean = cleanGamePath(key);
            QString why;
            // the normal map first, so the material can point at it
            const QString bump = SourceVmt::clean(vmt.params.value(QStringLiteral("$bumpmap"), vmt.params.value(QStringLiteral("$normalmap"))));
            if (!bump.isEmpty()) {
                MatProps np;
                np.isNormalMap = true;
                const QString bk = importOneTexture(src, bump, cleanGamePath(bump), np, clash, &why, written);
                if (!bk.isEmpty()) props.bumpmap = bk;
                else if (!why.isEmpty()) problems << why;
            }
            const QString k = importOneTexture(src, base, clean, props, clash, &why, written);
            if (k.isEmpty()) {
                if (!why.isEmpty()) problems << why;
                continue;
            }
            ++imported;
            if (k != key) renamed.append({key, k});
        }
        prog.setValue(int(keys.size()));
        // faces of the open model follow renames (keep-both copies, cleaned names)
        int moved = 0;
        for (const auto &r : renamed) moved += bonk_rename_material(r.first.toUtf8().constData(), r.second.toUtf8().constData());
        library.markAsked(written); // valid Source textures: never offer a resize
        library.pauseScans(false);
        handle(F_R3D | F_R2D | F_TOOL);
        QString msg = QStringLiteral("Imported <b>%1</b> texture%2 from %3 into assets/Textures.")
                          .arg(imported).arg(imported == 1 ? QString() : QStringLiteral("s"), src.describe().toHtmlEscaped());
        if (moved) msg += QStringLiteral("<br>%1 face%2 now point at renamed copies.").arg(moved).arg(moved == 1 ? QString() : QStringLiteral("s"));
        if (!missing.isEmpty())
            msg += QStringLiteral("<br><br><b>Not in there</b> (%1): %2%3").arg(missing.size()).arg(missing.mid(0, 12).join(QStringLiteral(", ")).toHtmlEscaped(),
                                                                                  missing.size() > 12 ? QStringLiteral("…") : QString());
        if (!problems.isEmpty())
            msg += QStringLiteral("<br><br><b>Problems</b> (%1):<br>%2%3").arg(problems.size()).arg(problems.mid(0, 10).join(QStringLiteral("<br>")).toHtmlEscaped(),
                                                                                  problems.size() > 10 ? QStringLiteral("<br>…") : QString());
        statusBar()->showMessage(QStringLiteral("Imported %1 textures. Bonk!").arg(imported), 5000);
        if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES")) QMessageBox::information(this, QStringLiteral("Import Source Textures"), msg);
        lastImportSummary = msg;
    }
    QString lastImportSummary;
    QWidget *importOver = nullptr; // the import's progress window: questions go on top of it

    /// File → Import Source Textures…
    void importSourceTextures() {
        if (!ensureProject()) return;
        MaterialSourceDialog d(this, modelMaterials(),
                               QStringLiteral("Bring in Source materials (VMT + VTF) as project textures: the stock materials of a "
                                              "<b>Steam game</b> you have installed (Garry's Mod, Half-Life 2, Counter-Strike: Source…), a <b>.vpk</b>, "
                                              "a <b>materials</b> folder (or the addon folder above one), or a Workshop <b>.gma</b>."));
        if (qEnvironmentVariableIsSet("BONK_SCREENSHOT") && qEnvironmentVariableIsSet("BONK_IMPORT_GAME")) { // developer aid: a game, a search
            d.devChoose(qEnvironmentVariable("BONK_IMPORT_GAME"), qEnvironmentVariable("BONK_IMPORT_SEARCH"));
            d.show();
            for (int i = 0; i < 5; ++i) QApplication::processEvents();
            d.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".importsource.png"));
            MaterialPickerDialog pd(this, d.src, d.keys());
            pd.show();
            for (int i = 0; i < 5; ++i) QApplication::processEvents();
            pd.devPick(qEnvironmentVariable("BONK_IMPORT_SEARCH"));
            for (int i = 0; i < 5; ++i) QApplication::processEvents();
            pd.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".choosematerials.png"));
            runSourceImport(d.src, d.keys(), false);
            return;
        }
        if (d.exec() != QDialog::Accepted) return;
        runSourceImport(d.src, d.keys(), d.importEverything());
    }

    /// File → Import VMF…
    void importVmf(QString path = QString()) {
        if (path.isEmpty()) {
            path = QFileDialog::getOpenFileName(this, QStringLiteral("Import Hammer map"), QSettings().value("import/vmfDir", QDir::homePath()).toString(),
                                                QStringLiteral("Hammer maps (*.vmf);;All files (*)"));
            if (path.isEmpty()) return;
        }
        QSettings().setValue("import/vmfDir", QFileInfo(path).absolutePath());
        // what's in it
        const QStringList lines = QString::fromUtf8(bonk_vmf_scan(rustPath(path).constData())).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        int solids = 0;
        QList<std::tuple<int, int, QString>> visgroups;
        int mats = 0;
        for (const QString &l : lines) {
            if (l.startsWith(QStringLiteral("solids "))) solids = l.mid(7).toInt();
            else if (l.startsWith(QStringLiteral("vg "))) {
                const QStringList f = l.mid(3).split(QLatin1Char('\t'));
                if (f.size() >= 3) visgroups.append({f[0].toInt(), f[1].toInt(), f[2]});
            } else if (l.startsWith(QStringLiteral("mat "))) ++mats;
        }
        if (solids == 0) {
            QMessageBox::warning(this, QStringLiteral("Import VMF"), lines.isEmpty() ? QString::fromUtf8(bonk_last_error())
                                                                                    : QStringLiteral("%1 has no brushes to import.").arg(QFileInfo(path).fileName()));
            return;
        }
        if (!maybeSave()) return;
        // how to bring it in
        enum { NewProject, AddToProject, JustOpen } how = JustOpen;
        if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
            QMessageBox box(QMessageBox::Question, QStringLiteral("Import VMF"),
                            QStringLiteral("<b>%1</b>: %2 brush%3, %4 material%5.<br><br>How do you want to bring it in?")
                                .arg(QFileInfo(path).fileName().toHtmlEscaped()).arg(solids).arg(solids == 1 ? QString() : QStringLiteral("es"))
                                .arg(mats).arg(mats == 1 ? QString() : QStringLiteral("s")),
                            QMessageBox::Cancel, this);
            box.setInformativeText(QStringLiteral("A project keeps its textures, so it can bring the map's materials in too."));
            QPushButton *np = box.addButton(QStringLiteral("Create New Project…"), QMessageBox::AcceptRole);
            QPushButton *ap = box.addButton(project.isOpen() ? QStringLiteral("Add to %1").arg(project.name) : QStringLiteral("Add to Existing Project…"),
                                            QMessageBox::AcceptRole);
            QPushButton *jo = box.addButton(QStringLiteral("Just Open It"), QMessageBox::AcceptRole);
            box.setDefaultButton(np);
            box.exec();
            if (box.clickedButton() == np) how = NewProject;
            else if (box.clickedButton() == ap) how = AddToProject;
            else if (box.clickedButton() == jo) how = JustOpen;
            else return;
        } else {
            how = qEnvironmentVariable("BONK_VMF_HOW") == QStringLiteral("add") ? AddToProject : JustOpen;
        }
        QString skip;
        if (!visgroups.isEmpty() && !qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
            VisgroupDialog vd(this, visgroups, solids);
            if (vd.exec() != QDialog::Accepted) return;
            skip = vd.skipped();
        }
        if (bonk_vmf_import(rustPath(path).constData(), skip.toUtf8().constData()) != 0) {
            QMessageBox::critical(this, QStringLiteral("Import VMF"), QString::fromUtf8(bonk_last_error()));
            return;
        }
        filePath.clear();
        // what came in
        QMap<QString, int> rep;
        for (const QString &l : QString::fromUtf8(bonk_vmf_report()).split(QLatin1Char('\n'), Qt::SkipEmptyParts))
            rep[l.section(QLatin1Char(' '), 0, 0)] = l.section(QLatin1Char(' '), 1).toInt();
        QStringList notes;
        auto note = [&](const char *k, const QString &text) {
            if (rep.value(QString::fromLatin1(k))) notes << text.arg(rep.value(QString::fromLatin1(k)));
        };
        note("collision", QStringLiteral("%1 clip brush(es) became the collision layer (hidden for now: tick Show in Layers to see it)"));
        note("groups", QStringLiteral("%1 group(s)"));
        note("excluded", QStringLiteral("%1 brush(es) in unticked visgroups left out"));
        note("skipped_tools", QStringLiteral("%1 skybox / hint / trigger brush(es) skipped"));
        note("skipped_entities", QStringLiteral("%1 trigger / logic brush(es) skipped"));
        note("displacements", QStringLiteral("%1 displacement(s) skipped"));
        note("point_entities", QStringLiteral("%1 point entit(ies) skipped (lights, spawns, props…)"));
        note("broken", QStringLiteral("%1 broken brush(es) skipped"));
        handle(F_R3D | F_R2D | F_TOOL);
        const QString stem = cleanProjectName(QFileInfo(path).completeBaseName());

        if (how == NewProject) {
            ProjectDialog d(this);
            if (auto *n = d.findChild<QLineEdit *>()) n->setText(stem);
            if (d.exec() != QDialog::Accepted) {
                statusBar()->showMessage(QStringLiteral("No project made: the map is open as an unsaved model."), 6000);
                how = JustOpen;
            } else if (!setProject(d.result.file, false)) {
                how = JustOpen;
            }
        } else if (how == AddToProject && !project.isOpen()) {
            const QString pj = QFileDialog::getOpenFileName(this, QStringLiteral("Add to which project?"), defaultProjectsDir(),
                                                            QStringLiteral("Bonk! projects (*.bonkpj)"));
            if (pj.isEmpty() || !setProject(QFileInfo(pj).absoluteFilePath(), false)) how = JustOpen;
        }
        if (how != JustOpen) {
            // the materials step, then save it as a model in the project
            const QStringList used = modelMaterials();
            if (!used.isEmpty()) {
                if (qEnvironmentVariableIsSet("BONK_ASSUME_YES") && !qEnvironmentVariable("BONK_IMPORT_SOURCE").isEmpty()) {
                    MatSource src;
                    if (src.open(qEnvironmentVariable("BONK_IMPORT_SOURCE")))
                        runSourceImport(src, used, qEnvironmentVariable("BONK_IMPORT_ALL") == QStringLiteral("1"));
                } else if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
                    MaterialSourceDialog d(this, used,
                                           QStringLiteral("Where are this map's materials? Pick the <b>Steam game</b> it was made for, "
                                                          "or point at the <b>materials</b> folder it used, the addon folder above one, a <b>.vpk</b> or a Workshop <b>.gma</b>."));
                    if (d.exec() == QDialog::Accepted) runSourceImport(d.src, d.keys(), d.importEverything());
                }
            }
            QString dest = project.modelsDir() + QLatin1Char('/') + stem + QStringLiteral(".bpmdl");
            for (int n = 2; QFileInfo::exists(dest); ++n) dest = project.modelsDir() + QStringLiteral("/%1_%2.bpmdl").arg(stem).arg(n);
            saveTo(dest);
        }
        updateTitle();
        const QString summary = notes.isEmpty() ? QString() : QStringLiteral("<br><br>") + notes.join(QStringLiteral("<br>"));
        statusBar()->showMessage(QStringLiteral("Imported %1 brushes from %2. Bonk!").arg(rep.value(QStringLiteral("brushes"))).arg(QFileInfo(path).fileName()), 6000);
        lastImportSummary = QStringLiteral("Imported %1 brushes.%2").arg(rep.value(QStringLiteral("brushes"))).arg(summary);
        if (!notes.isEmpty() && !qEnvironmentVariableIsSet("BONK_ASSUME_YES"))
            QMessageBox::information(this, QStringLiteral("Import VMF"),
                                     QStringLiteral("Imported <b>%1</b> brush%2 from %3.%4")
                                         .arg(rep.value(QStringLiteral("brushes"))).arg(rep.value(QStringLiteral("brushes")) == 1 ? QString() : QStringLiteral("es"),
                                              QFileInfo(path).fileName().toHtmlEscaped(), summary));
    }

    // ---------------------------------------------------------------- compiling

    CompileWindow *compileWin = nullptr;
    struct CompileJob {
        QString title;
    } job;

    QString colorPrefix; // the model being compiled: its color materials are named after it
    QString flatName(const QString &key) const {
        if (key.isEmpty()) return QStringLiteral("none");
        QString k = key;
        k.replace(QLatin1Char('/'), QLatin1Char('_'));
        if (key.startsWith(QStringLiteral("colors/")) && !colorPrefix.isEmpty()) k = colorPrefix + QLatin1Char('_') + k;
        return k;
    }

    /// Tell the 3D view which textures are cut-outs or see-through (from
    /// their Material Properties, the open model's overrides included).
    /// The 3D view's look for each texture: transparency, and how it moves
    /// (frames, scrolling, pulsing) as the game would show it.
    void syncTextureAlpha() {
        for (const TexEntry &e : library.entries) {
            const MatProps p = propsFor(e.key);
            const QByteArray k = e.key.toUtf8();
            bonk_texture_alpha(k.constData(), p.transparency, float(p.alphaRef));
            bonk_texture_anim(k.constData(), e.frames, float(p.fps), p.scroll ? float(p.scrollRate) : 0.0f, float(p.scrollAngle),
                              p.pulse, float(p.pulseMin), float(p.pulseMax), float(p.pulsePeriod));
            // reflection, glow and shine for the 3D view, with their masks
            const QByteArray rm = (p.envmap && p.envMask == 3 ? p.envMaskTex : QString()).toUtf8();
            const QByteArray gm = p.selfillumMask.toUtf8();
            const QByteArray sm = (p.phongMasked ? masks::keyFor(e.key, masks::Shine) : QString()).toUtf8();
            bonk_texture_look(k.constData(), p.envmap ? float(p.envTint) : 0.0f, rm.constData(),
                              p.selfillum && p.shader == QStringLiteral("VertexLitGeneric") ? 1 : 0, gm.constData(),
                              p.phong && p.shader == QStringLiteral("VertexLitGeneric") ? float(p.phongBoost) : 0.0f, float(p.phongExp), sm.constData());
        }
    }

    /// A material's properties: the model's override, else the texture's .bonkmat.
    MatProps propsFor(const QString &key) const {
        const QString ov = QString::fromUtf8(bonk_mat_override(key.toUtf8().constData()));
        const TexEntry *e = library.find(key);
        MatProps p = !ov.isEmpty() ? MatProps::parse(ov) : e ? MatProps::loadSidecar(e->file) : MatProps();
        if (e && e->linked) { // Towns & Cities' own texture: the game's files, not copies
            p.gameTex = e->gameTex;
            p.gameBump = e->gameBump;
        }
        return p;
    }

    /// Write a VMT unless the one on disk was edited by hand since Bonk last
    /// wrote it. Returns false when it was kept.
    bool writeVmt(const QString &path, const QString &text, QHash<QString, QString> &written) {
        const QString rel = QDir(project.addonDir()).relativeFilePath(path);
        const QString mine = QString::fromLatin1(QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha1).toHex());
        QFile f(path);
        if (f.exists() && f.open(QIODevice::ReadOnly)) {
            const QString cur = QString::fromLatin1(QCryptographicHash::hash(f.readAll(), QCryptographicHash::Sha1).toHex());
            f.close();
            if (cur == mine) {
                written[rel] = mine;
                return true;
            }
            if (written.value(rel) != cur) return false; // not what Bonk wrote: hand-edited
        }
        QDir().mkpath(QFileInfo(path).absolutePath());
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return true;
        f.write(text.toUtf8());
        written[rel] = mine;
        return true;
    }

    /// Ask before exporting: needs a project.
    bool compileReady() {
        if (!project.isOpen()) {
            QMessageBox box(QMessageBox::Information, QStringLiteral("Exporting needs a project"),
                            QStringLiteral("A piece goes into a project's addon folder, next to its textures. "
                                           "Create or open a project first."), QMessageBox::Cancel, this);
            QPushButton *nb = box.addButton(QStringLiteral("New Project…"), QMessageBox::AcceptRole);
            QPushButton *ob = box.addButton(QStringLiteral("Open Project…"), QMessageBox::AcceptRole);
            box.exec();
            if (box.clickedButton() == nb) newProject();
            else if (box.clickedButton() == ob) openProject();
            if (!project.isOpen()) return false;
        }
        if (filePath.isEmpty() && PieceSettings::current().id.isEmpty()) {
            // an unsaved model has no file name to take the piece id from
            ModelPropertiesDialog d(this, project, modelStem(), pieceIcon(144));
            if (d.exec() != QDialog::Accepted) return false;
        }
        return true;
    }

    /// The piece id (bk_<project>_<id>, or the model file's name).
    QString pieceId() const {
        QString part = PieceSettings::current().id;
        if (part.isEmpty()) part = modelStem();
        return QString::fromUtf8(bonk_tc_piece_id(project.name.toUtf8().constData(), part.toUtf8().constData()));
    }

    /// The colour a colour swatch stands for: colors/<hex>, or the swatch's own pixels when it was renamed.
    bool swatchColor(const QString &key, QColor *out) const {
        int c[3] = {0, 0, 0};
        if (bonk_tc_color_of(key.toUtf8().constData(), c)) {
            if (out) *out = QColor(c[0], c[1], c[2]);
            return true;
        }
        if (!key.startsWith(QStringLiteral("colors/"))) return false;
        const TexEntry *e = library.find(key);
        if (!e) return false;
        QImage im(e->file);
        if (im.isNull()) return false;
        if (out) *out = im.pixelColor(0, 0);
        return true;
    }

    /// Show the "where's Garry's Mod" message with a way into Settings.
    void gmodMissing(const QString &what) {
        QMessageBox box(QMessageBox::Warning, QStringLiteral("Garry's Mod not found"), what, QMessageBox::Close, this);
        QPushButton *sb = box.addButton(QStringLiteral("Settings…"), QMessageBox::AcceptRole);
        box.exec();
        if (box.clickedButton() == sb) configure();
    }

    CompileWindow *compileWindow() {
        if (!compileWin) {
            compileWin = new CompileWindow(this);
            compileWin->exportReq = [this] { exportToGMod(false); };
            compileWin->openFolderReq = [this] {
                if (project.isOpen()) QDesktopServices::openUrl(QUrl::fromLocalFile(project.addonDir()));
            };
        }
        return compileWin;
    }

    /// File → Export to Towns & Cities (F9): the model as a Lua Furnish piece for
    /// Steventechno's Towns & Cities: lua/st_homeconstruct/zz_bonk_<project>/sh_<id>.lua,
    /// its VMTs and VTFs, its catalogue icon and the server's download list. No studiomdl:
    /// STHC draws the piece from Lua meshes, and colours use STHC's own tinted materials.
    void compileModel() {
        if (!compileReady()) return;
        int b[5] = {0};
        bonk_budget(b);
        if (b[0] == 0) {
            QMessageBox::information(this, QStringLiteral("Nothing to export"),
                                     QStringLiteral("Nothing to export yet: every face is nodraw. Paint some faces first "
                                                    "(new brushes start out nodraw; collision brushes never render)."));
            return;
        }
        if (budget) {
            budget->update_();
            const QStringList over = budget->over();
            if (!over.isEmpty() && !qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
                QMessageBox box(QMessageBox::Warning, QStringLiteral("Over budget"),
                                QStringLiteral("This piece is over Towns & Cities' limits:<ul><li>%1</li></ul>"
                                               "A material past the limit won't fit in one Lua mesh and parts of it won't draw. "
                                               "Click a meter in the Budget bar to select what's heaviest.")
                                    .arg(over.join(QStringLiteral("</li><li>"))),
                                QMessageBox::NoButton, this);
                QPushButton *go = box.addButton(QStringLiteral("Export Anyway"), QMessageBox::AcceptRole);
                box.addButton(QMessageBox::Cancel);
                box.exec();
                if (box.clickedButton() != go) return;
            }
        }
        int physMode = 0;
        if (bonk_collision_pieces() == 0) {
            // no collision layer: generate one for this export (complex or simplified), or go without
            if (qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
                physMode = prefs.advanced ? 2 : 1;
            } else {
                CollisionDialog d(this, prefs.simplifyDetail, true, prefs.advanced);
                if (d.exec() != QDialog::Accepted) return;
                if (d.mode < 0) physMode = -1;
                else physMode = d.mode == 1 ? 2 : 1;
                if (d.mode == 1 && d.detail != prefs.simplifyDetail) {
                    prefs.simplifyDetail = d.detail;
                    prefs.save();
                }
            }
        }

        const QString id = pieceId();
        const QString addon = project.addonDir();
        QString pool = project.texturePool;
        if (pool.startsWith(QStringLiteral("materials/"))) pool.remove(0, 10);
        const QString vmtDir = pool + QStringLiteral("/pieces/") + id;
        const QString luaDir = QStringLiteral("lua/st_homeconstruct/zz_bonk_%1").arg(tcSlug(project.name).isEmpty() ? QStringLiteral("project") : tcSlug(project.name));
        const QString luaRel = luaDir + QStringLiteral("/sh_") + id + QStringLiteral(".lua");
        job.title = QStringLiteral("sthc:living_") + id;
        CompileWindow *cw = compileWindow();
        cw->start(job.title);

        // what the materials are: see-through ones, colours and their finishes
        QStringList clear, colors, finishes;
        for (const QString &key : QString::fromUtf8(bonk_used_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const MatProps mp_ = propsFor(key);
            QColor c;
            if (swatchColor(key, &c)) {
                colors << key + QLatin1Char('\t') + c.name();
                if (!mp_.finish.isEmpty()) finishes << key + QLatin1Char('\t') + mp_.finish;
            } else if (mp_.transparency == 2) {
                clear << key;
            }
        }
        int out[7] = {0};
        const QByteArray idB = id.toUtf8(), nameB = PieceSettings::current().name.toUtf8(), stemB = modelStem().toUtf8(), vdB = vmtDir.toUtf8(),
                         clB = clear.join(QLatin1Char('\n')).toUtf8(), coB = colors.join(QLatin1Char('\n')).toUtf8(),
                         fiB = finishes.join(QLatin1Char('\n')).toUtf8(), lpB = rustPath(addon + QLatin1Char('/') + luaRel);
        QString pretty = modelStem();
        pretty.replace(QLatin1Char('_'), QLatin1Char(' '));
        if (!pretty.isEmpty()) pretty[0] = pretty[0].toUpper();
        const QByteArray prettyB = pretty.toUtf8();
        bonk_set_simplify_detail(float(prefs.simplifyDetail));
        const char *mats = bonk_tc_export(idB.constData(), nameB.isEmpty() ? prettyB.constData() : nameB.constData(), vdB.constData(), clB.constData(),
                                          coB.constData(), fiB.constData(), physMode, float(prefs.simplifyDetail), lpB.constData(), out);
        Q_UNUSED(stemB);
        if (!mats) {
            cw->finish(false, QString::fromUtf8(bonk_last_error()).toHtmlEscaped());
            cw->show();
            cw->raise();
            return;
        }
        const QStringList keys = QString::fromUtf8(mats).split(QLatin1Char('\n'), Qt::SkipEmptyParts);

        // --- textures (VTFs) and VMTs
        QHash<QString, QString> written;
        const QString record = project.buildDir() + QStringLiteral("/vmt-written.txt");
        {
            QFile rf(record);
            if (rf.open(QIODevice::ReadOnly | QIODevice::Text))
                for (const QString &l : QString::fromUtf8(rf.readAll()).split(QLatin1Char('\n'), Qt::SkipEmptyParts))
                    written[l.section(QLatin1Char('\t'), 1)] = l.section(QLatin1Char('\t'), 0, 0);
        }
        QStringList kept, missing, convertErr;
        int converted = 0;
        auto ensureVtf = [&](const QString &key) {
            const TexEntry *e = library.find(key);
            if (!e) {
                missing << key;
                return;
            }
            if (e->linked) return; // Towns & Cities has it already
            if (!e->converted) {
                const QString err = library.convert(*e);
                if (err.isEmpty()) ++converted;
                else convertErr << QStringLiteral("%1: %2").arg(key, err);
            }
        };
        for (const QString &key : keys) {
            QString text;
            if (key == QStringLiteral("bonk_hidden")) {
                text = QStringLiteral("// Written by Bonk!: what a style shows in place of a brush it hides.\n"
                                      "\"VertexLitGeneric\"\n{\n\t\"$basetexture\" \"tools/toolsnodraw\"\n\t\"$no_draw\" \"1\"\n"
                                      "\t\"$translucent\" \"1\"\n\t\"$alpha\" \"0\"\n}\n");
            } else {
                ensureVtf(key);
                const MatProps mp_ = propsFor(key);
                for (const QString &t : mp_.extraTextures()) ensureVtf(t);
                text = mp_.vmt(key, project.texturePool);
                // a Lua mesh drawn as a model: $model, unless the VMT was written by hand
                if (mp_.custom.trimmed().isEmpty() && !text.contains(QStringLiteral("$model"))) {
                    const int at = text.indexOf(QStringLiteral("{\n"));
                    if (at >= 0) text.insert(at + 2, QStringLiteral("\t\"$model\" \"1\"\n"));
                }
            }
            const QString path = addon + QStringLiteral("/materials/") + vmtDir + QLatin1Char('/') +
                                 QString::fromUtf8(bonk_tc_flat(key.toUtf8().constData())) + QStringLiteral(".vmt");
            if (!writeVmt(path, text, written)) kept << QDir(addon).relativeFilePath(path);
        }
        {
            QDir().mkpath(project.buildDir());
            QFile rf(record);
            if (rf.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
                QString o;
                for (auto it = written.cbegin(); it != written.cend(); ++it) o += it.value() + QLatin1Char('\t') + it.key() + QLatin1Char('\n');
                rf.write(o.toUtf8());
            }
        }
        if (converted) library.scan();

        // --- the Furnish catalogue icon (128 × 128, the base look, three-quarter view)
        bool iconOk = false;
        {
            const QImage icon = pieceIcon(128);
            if (!icon.isNull()) {
                const QString iconPath = addon + QStringLiteral("/materials/st_homeconstruct/ui/tools/living_") + id + QStringLiteral(".png");
                QDir().mkpath(QFileInfo(iconPath).absolutePath());
                iconOk = !icon.isNull() && icon.save(iconPath);
            }
        }

        // --- multiplayer: every client downloads the addon's materials and icons
        const int downloads = writeDownloadList(luaDir);
        writeAddonJson();

        const int fpW = out[4], fpD = out[5];
        PieceSettings ps = PieceSettings::current();
        cw->note(QStringLiteral("%1 triangles, %2 face%3, %4 collision piece%5%6 → <tt>addon/%7/%8</tt>")
                     .arg(QLocale().toString(out[0])).arg(out[1]).arg(out[1] == 1 ? QString() : QStringLiteral("s"))
                     .arg(out[2]).arg(out[2] == 1 ? QString() : QStringLiteral("s"))
                     .arg(ps.squares && ps.place != QStringLiteral("hang") && ps.place != QStringLiteral("surface")
                              ? QStringLiteral(", %1 × %2 squares").arg(fpW).arg(fpD) : QString())
                     .arg(project.name.toHtmlEscaped(), luaRel.toHtmlEscaped()));
        cw->note(QStringLiteral("%1 material%2 in <tt>materials/%3/</tt>%4")
                     .arg(keys.size()).arg(keys.size() == 1 ? QStringLiteral(" with its own VMT") : QStringLiteral("s with their own VMTs")).arg(vmtDir.toHtmlEscaped())
                     .arg(colors.isEmpty() ? QString() : QStringLiteral("; %1 color%2 use Towns & Cities' own tinted materials (no VTFs)")
                                                              .arg(colors.size()).arg(colors.size() == 1 ? QString() : QStringLiteral("s"))));
        cw->note(QStringLiteral("Multiplayer: <tt>%1/sv_bonk_downloads.lua</tt> sends %2 material and icon file%3 to every player who joins.")
                     .arg(luaDir.toHtmlEscaped()).arg(downloads).arg(downloads == 1 ? QString() : QStringLiteral("s")));
        if (!iconOk) cw->note(QStringLiteral("Couldn't draw the catalogue icon (no 3D view yet?): Furnish shows a blank tile until the next export."));
        if (physMode == 1) cw->note(QStringLiteral("Collision generated from the visual brushes (%1 piece%2).").arg(out[2]).arg(out[2] == 1 ? QString() : QStringLiteral("s")));
        if (physMode == 2) cw->note(QStringLiteral("Simplified collision generated from the visual brushes (%1 piece%2, detail size %3).")
                                        .arg(out[2]).arg(out[2] == 1 ? QString() : QStringLiteral("s")).arg(prefs.simplifyDetail));
        if (physMode < 0) cw->note(QStringLiteral("No collision: Towns & Cities gives it a box the size of the piece."));
        if (out[3] > 0) cw->note(QStringLiteral("Left %1 collision piece%2 out: thinner than half a unit.").arg(out[3]).arg(out[3] == 1 ? QString() : QStringLiteral("s")));
        if (out[6] > 0) cw->note(QStringLiteral("%1 face%2 without a texture: Towns & Cities paints them light gray.").arg(out[6]).arg(out[6] == 1 ? QString() : QStringLiteral("s")));
        if (converted) cw->note(QStringLiteral("Converted %1 texture%2 to VTF.").arg(converted).arg(converted == 1 ? QString() : QStringLiteral("s")));
        if (!kept.isEmpty()) cw->note(QStringLiteral("Kept your hand-edited %1 (delete it to let Bonk write it again).")
                                          .arg(kept.join(QStringLiteral(", ")).toHtmlEscaped()));
        if (!missing.isEmpty()) cw->note(QStringLiteral("%1 material%2 not in the project's textures, so they'll show as missing: %3%4")
                                             .arg(missing.size()).arg(missing.size() == 1 ? QString() : QStringLiteral("s"),
                                                  missing.mid(0, 6).join(QStringLiteral(", ")).toHtmlEscaped(),
                                                  missing.size() > 6 ? QStringLiteral(" and %1 more").arg(missing.size() - 6) : QString()));
        for (const QString &e : convertErr) cw->note(QStringLiteral("Couldn't convert %1").arg(e.toHtmlEscaped()));
        cw->finish(true, job.title);
        cw->show();
        cw->raise();
        statusBar()->showMessage(QStringLiteral("Exported %1 for Towns & Cities. Bonk!").arg(job.title), 6000);
        if (prefs.exportAfterCompile) exportToGMod(true);
    }

    /// <luaDir>/sv_bonk_downloads.lua: resource.AddSingleFile for every material,
    /// texture and icon in the addon (and resource.AddWorkshop once it's published),
    /// so every player who joins a server, late joiners too, gets them. Returns the file count.
    int writeDownloadList(const QString &luaDir) {
        const QString addon = project.addonDir();
        QStringList files;
        QDirIterator it(addon + QStringLiteral("/materials"), {QStringLiteral("*.vmt"), QStringLiteral("*.vtf"), QStringLiteral("*.png")},
                        QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) files << QDir(addon).relativeFilePath(it.next());
        files.sort();
        WorkshopProject wp;
        wp.load(project);
        QString o = QStringLiteral("-- Written by %1 on every export: change the project in Bonk, not this file.\n"
                                   "-- Multiplayer: every player who joins (late joiners too) downloads these, so\n"
                                   "-- the pieces in this addon show their own materials and catalogue icons.\n"
                                   "if not SERVER then return end\n").arg(QString::fromUtf8(kAppName));
        if (!wp.id.trimmed().isEmpty())
            o += QStringLiteral("resource.AddWorkshop( \"%1\" )   -- the published addon: clients subscribed through the server get all of it\n").arg(wp.id.trimmed());
        o += QStringLiteral("for _, f in ipairs( {\n");
        for (const QString &f : files) {
            QString e = f;
            e.replace(QLatin1Char('\\'), QStringLiteral("\\\\"));
            e.replace(QLatin1Char('"'), QStringLiteral("\\\""));
            o += QStringLiteral("\t\"%1\",\n").arg(e);
        }
        o += QStringLiteral("} ) do resource.AddSingleFile( f ) end\n");
        const QString path = addon + QLatin1Char('/') + luaDir + QStringLiteral("/sv_bonk_downloads.lua");
        QDir().mkpath(QFileInfo(path).absolutePath());
        QFile f(path);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) f.write(o.toUtf8());
        return files.size();
    }

    /// addon.json for the Workshop (gmad), if there isn't one.
    void writeAddonJson() {
        const QString path = project.addonDir() + QStringLiteral("/addon.json");
        if (QFileInfo::exists(path)) return;
        QFile f(path);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return;
        QString t = project.name;
        t.replace(QLatin1Char('"'), QLatin1Char('\''));
        f.write(QStringLiteral("{\n\t\"title\": \"%1\",\n\t\"type\": \"ServerContent\",\n\t\"tags\": [\"build\", \"roleplay\"],\n"
                               "\t\"ignore\": [\"*.psd\", \"*.bonkmat\", \"*.txt\"]\n}\n").arg(t).toUtf8());
    }

    /// File → Export to GMod Addons Folder: copy addon/<project> to garrysmod/addons/<project>.
    /// `afterCompile`: the automatic export, which replaces Bonk's own earlier export without asking.
    void exportToGMod(bool afterCompile) {
        if (!project.isOpen()) {
            QMessageBox::information(this, QStringLiteral("Export"), QStringLiteral("Open a project first: it's the project's addon folder that gets exported."));
            return;
        }
        SteamFind sf;
        sf.detect();
        if (sf.addonsDir().isEmpty() || !QFileInfo(sf.addonsDir()).isDir()) {
            gmodMissing(QStringLiteral("Couldn't find Garry's Mod's garrysmod/addons folder. Choose the Garry's Mod folder in Settings → Garry's Mod."));
            return;
        }
        const QString src = project.addonDir();
        QStringList models;
        {
            QDirIterator it(src + QStringLiteral("/lua/st_homeconstruct"), {QStringLiteral("sh_bk_*.lua")}, QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext()) {
                QString n = QFileInfo(it.next()).completeBaseName();
                models << QStringLiteral("sthc:living_") + n.mid(3);
            }
        }
        if (models.isEmpty()) {
            QMessageBox box(QMessageBox::Information, QStringLiteral("Nothing exported yet"),
                            QStringLiteral("The project's addon folder has no Towns & Cities pieces yet."), QMessageBox::Cancel, this);
            QPushButton *cb = box.addButton(QStringLiteral("Export to Towns && Cities"), QMessageBox::AcceptRole);
            box.exec();
            if (box.clickedButton() == cb) compileModel();
            return;
        }
        const QString name = project.name.trimmed();
        if (name.isEmpty() || name.contains(QLatin1Char('/')) || name == QStringLiteral(".") || name == QStringLiteral("..")) return;
        const QString dest = sf.addonsDir() + QLatin1Char('/') + name;
        const QString marker = dest + QStringLiteral("/.bonk-export");
        if (QFileInfo::exists(dest)) {
            const bool ours = QFileInfo::exists(marker);
            if (!(afterCompile && ours) && !qEnvironmentVariableIsSet("BONK_ASSUME_YES")) {
                QMessageBox box(QMessageBox::Question, QStringLiteral("Replace addon?"),
                                ours ? QStringLiteral("<b>garrysmod/addons/%1</b> is already there from an earlier export. Replace it with this one?")
                                           .arg(name.toHtmlEscaped())
                                     : QStringLiteral("<b>garrysmod/addons/%1</b> already exists, and Bonk didn't make it. Replacing it "
                                                      "deletes everything in that folder.").arg(name.toHtmlEscaped()),
                                QMessageBox::NoButton, this);
                QPushButton *rb = box.addButton(QStringLiteral("Replace"), QMessageBox::DestructiveRole);
                box.addButton(QMessageBox::Cancel);
                box.setDefaultButton(QMessageBox::Cancel);
                box.exec();
                if (box.clickedButton() != rb) return;
            }
            QDir(dest).removeRecursively();
        }
        QStringList errors;
        const int n = copyTree(src, dest, &errors);
        QFile mk(marker);
        if (mk.open(QIODevice::WriteOnly | QIODevice::Text))
            mk.write(QStringLiteral("Exported by %1 from %2\n").arg(QString::fromUtf8(kAppName), project.file).toUtf8());
        int vmts = 0, vtfs = 0;
        QDirIterator it(dest, QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString f = it.next();
            vmts += f.endsWith(QStringLiteral(".vmt"));
            vtfs += f.endsWith(QStringLiteral(".vtf"));
        }
        const QString summary = QStringLiteral("Copied <b>%1</b> to <tt>%2</tt>:<ul><li>%3 piece%4: %5</li><li>%6 material%7 (VMT), %8 texture%9 (VTF)</li><li>%10 files in all</li></ul>"
                                               "Restart Garry's Mod (or change map) to pick up new pieces; they're in Build Mode → Furnish → "
                                               "Towns &amp; Cities, under the room you chose.%11")
                                    .arg(name.toHtmlEscaped(), tildePath(dest).toHtmlEscaped())
                                    .arg(models.size()).arg(models.size() == 1 ? QString() : QStringLiteral("s"))
                                    .arg(models.join(QStringLiteral(", ")).toHtmlEscaped())
                                    .arg(vmts).arg(vmts == 1 ? QString() : QStringLiteral("s"))
                                    .arg(vtfs).arg(vtfs == 1 ? QString() : QStringLiteral("s"))
                                    .arg(n)
                                    .arg(errors.isEmpty() ? QString() : QStringLiteral("<br><br><b>Problems:</b> ") + errors.join(QStringLiteral("; ")).toHtmlEscaped());
        if (prefs.launchGmod && errors.isEmpty() && !qEnvironmentVariableIsSet("BONK_SCREENSHOT")) startGmod();
        if (afterCompile) {
            compileWindow()->note(QStringLiteral("Exported to <tt>%1</tt> (%2 files).%3").arg(tildePath(dest).toHtmlEscaped()).arg(n)
                                      .arg(prefs.launchGmod ? QStringLiteral(" Starting Garry's Mod.") : QString()));
            compileWin->finish(true, QStringLiteral("%1, copied to GMod").arg(job.title));
            return;
        }
        statusBar()->showMessage(QStringLiteral("Copied %1 to garrysmod/addons. Bonk!").arg(name), 6000);
        if (qEnvironmentVariableIsSet("BONK_ASSUME_YES")) return;
        QMessageBox box(errors.isEmpty() ? QMessageBox::Information : QMessageBox::Warning, QStringLiteral("Copied to Garry's Mod"), summary,
                        QMessageBox::Ok, this);
        QPushButton *ob = box.addButton(QStringLiteral("Open Folder"), QMessageBox::ActionRole);
        box.exec();
        if (box.clickedButton() == ob) QDesktopServices::openUrl(QUrl::fromLocalFile(dest));
    }

    // ---------------------------------------------------------------- texture files

    QStringList clipKeys; // texture clipboard (material names)
    bool clipCut = false;

    /// Textures the project's other models use and the open one doesn't
    /// (cached until a model file changes).
    QSet<QString> otherModelKeys() {
        static QString stamp;
        static QSet<QString> cachedOthers;
        QString now;
        const QStringList files = otherModels();
        for (const QString &f : files) now += f + QString::number(QFileInfo(f).lastModified().toMSecsSinceEpoch());
        if (now != stamp) {
            stamp = now;
            cachedOthers.clear();
            static const QRegularExpression re(QStringLiteral("\"mat\"\\s+\"([^\"]*)\""));
            for (const QString &f : files) {
                QFile fl(f);
                if (!fl.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
                for (auto it = re.globalMatch(QString::fromUtf8(fl.readAll())); it.hasNext();) cachedOthers.insert(it.next().captured(1));
            }
        }
        QSet<QString> out = cachedOthers;
        for (const QString &m : QString::fromUtf8(bonk_used_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) out.remove(m);
        return out;
    }

    /// Model files in this project other than the open one.
    QStringList otherModels(bool includeOpen = false) const {
        QStringList out;
        if (!project.isOpen()) return out;
        QDirIterator it(project.modelsDir(), {QStringLiteral("*.bpmdl")}, QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString f = QFileInfo(it.next()).absoluteFilePath();
            if (includeOpen || f != filePath) out << f;
        }
        return out;
    }

    static QRegularExpression matLine(const QString &key) {
        return QRegularExpression(QStringLiteral("(\"mat\"\\s+\")%1(\")").arg(QRegularExpression::escape(key)));
    }

    /// Faces using a texture in the other models: (models, faces).
    QPair<int, int> otherUsage(const QString &key) const {
        int models = 0, faces = 0;
        const QRegularExpression re = matLine(key);
        for (const QString &f : otherModels()) {
            QFile fl(f);
            if (!fl.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
            const QString t = QString::fromUtf8(fl.readAll());
            int n = 0;
            auto it = re.globalMatch(t);
            while (it.hasNext()) {
                it.next();
                ++n;
            }
            if (n) {
                ++models;
                faces += n;
            }
        }
        return {models, faces};
    }

    /// A texture's name changed: update this model (one undo step) and the
    /// other models in the project. Returns how many other models changed.
    int renameRefs(const QString &oldKey, const QString &newKey) {
        QByteArray o = oldKey.toUtf8(), n = newKey.toUtf8();
        bonk_rename_material(o.constData(), n.constData());
        int changed = 0;
        const QRegularExpression re = matLine(oldKey);
        const QString ov = QStringLiteral("\"material_override\"\t\"") + oldKey + QLatin1Char('|');
        // the open model's file too, so it's right on disk even if you don't save
        for (const QString &f : otherModels(true)) {
            QFile fl(f);
            if (!fl.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
            QString t = QString::fromUtf8(fl.readAll());
            fl.close();
            QString t2 = t;
            t2.replace(re, QStringLiteral("\\1") + newKey + QStringLiteral("\\2"));
            t2.replace(ov, QStringLiteral("\"material_override\"\t\"") + newKey + QLatin1Char('|'));
            if (t2 != t) {
                QFile w(f);
                if (w.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
                    w.write(t2.toUtf8());
                    if (f != filePath) ++changed;
                }
            }
        }
        return changed;
    }

    static QString keyForRel(const QString &rel) {
        const QFileInfo fi(rel);
        const QString noext = rel.left(rel.size() - fi.suffix().size() - 1);
        return cleanGamePath(noext);
    }

    static bool moveFile(const QString &from, const QString &to) {
        if (!QFileInfo::exists(from)) return true;
        QDir().mkpath(QFileInfo(to).absolutePath());
        if (QFile::rename(from, to)) return true;
        return QFile::copy(from, to) && QFile::remove(from);
    }

    /// Move or rename one texture (image, its .bonkmat, its original, its VTF)
    /// to `newRel` under assets/Textures. Returns an error, or "".
    QString relocate(const TexEntry &e, const QString &newRel, int *otherModelsChanged) {
        const QString root = project.texturesDir();
        const QString dst = root + QLatin1Char('/') + newRel;
        if (QFileInfo(dst).absoluteFilePath() == QFileInfo(e.file).absoluteFilePath()) return QString();
        const QString newKey = keyForRel(newRel);
        if (QFileInfo::exists(dst) || (newKey != e.key && library.find(newKey)))
            return QStringLiteral("%1 already exists").arg(newRel);
        if (!moveFile(e.file, dst)) return QStringLiteral("Couldn't move %1").arg(e.rel);
        moveFile(MatProps::sidecarFor(e.file), MatProps::sidecarFor(dst));
        moveFile(project.originalsDir() + QLatin1Char('/') + e.rel, project.originalsDir() + QLatin1Char('/') + newRel);
        moveFile(library.vtfPath(e.key), library.vtfPath(newKey));
        if (newKey != e.key) *otherModelsChanged += renameRefs(e.key, newKey);
        return QString();
    }

    QString uniqueRel(const QString &rel) const {
        const QString root = project.texturesDir();
        if (!QFileInfo::exists(root + QLatin1Char('/') + rel) && !library.find(keyForRel(rel))) return rel;
        QFileInfo fi(rel);
        const QString dir = rel.contains(QLatin1Char('/')) ? rel.section(QLatin1Char('/'), 0, -2) + QLatin1Char('/') : QString();
        for (int n = 1;; ++n) {
            QString c = dir + fi.completeBaseName() + (n == 1 ? QStringLiteral("_copy") : QStringLiteral("_copy%1").arg(n)) + QLatin1Char('.') + fi.suffix();
            if (!QFileInfo::exists(root + QLatin1Char('/') + c) && !library.find(keyForRel(c))) return c;
        }
    }

    QString pickFolder(const QString &title) {
        QStringList groups = library.groups();
        groups.prepend(QStringLiteral("(top level)"));
        bool ok = false;
        QString g = QInputDialog::getItem(this, title, QStringLiteral("Folder (type a new name to make one):"), groups, 0, true, &ok);
        if (!ok) return QStringLiteral("\x01");
        return g == QStringLiteral("(top level)") ? QString() : cleanGamePath(g);
    }

    void textureFileOp(const QString &op, const QStringList &keys, const QString &arg) {
        if (!ensureProject()) return;
        if (op == QStringLiteral("reflections")) {
            reflections(keys.value(0));
            return;
        }
        const QString root = project.texturesDir();
        int others = 0;
        QStringList errors;
        auto finish = [&](const QString &msg) {
            library.scan();
            picker->canPaste = !clipKeys.isEmpty();
            if (!errors.isEmpty()) QMessageBox::warning(this, QStringLiteral("Textures"), errors.join(QLatin1Char('\n')));
            QString m = msg;
            if (others) m += QStringLiteral(" (updated %1 other model%2)").arg(others).arg(others == 1 ? QString() : QStringLiteral("s"));
            if (!m.isEmpty()) statusBar()->showMessage(m, 5000);
            handle(F_R3D | F_R2D | F_TOOL);
        };
        if (op == QStringLiteral("cut") || op == QStringLiteral("copy")) {
            clipKeys = keys;
            clipCut = op == QStringLiteral("cut");
            picker->canPaste = true;
            statusBar()->showMessage(QStringLiteral("%1 %2: open a folder and Paste (Ctrl+V)").arg(clipCut ? QStringLiteral("Cut") : QStringLiteral("Copied"), keys.join(QStringLiteral(", "))), 4000);
            return;
        }
        if (op == QStringLiteral("paste") || op == QStringLiteral("move") || op == QStringLiteral("moveto")) {
            QString dest = arg;
            QStringList list = op == QStringLiteral("paste") ? clipKeys : keys;
            bool copying = op == QStringLiteral("paste") && !clipCut;
            if (op == QStringLiteral("moveto")) {
                dest = pickFolder(QStringLiteral("Move to folder"));
                if (dest == QStringLiteral("\x01")) return;
            }
            QDir().mkpath(root + (dest.isEmpty() ? QString() : QLatin1Char('/') + dest));
            int n = 0;
            for (const QString &k : list) {
                const TexEntry *e = library.find(k);
                if (!e) continue;
                const TexEntry entry = *e;
                QString rel = (dest.isEmpty() ? QString() : dest + QLatin1Char('/')) + QFileInfo(entry.rel).fileName();
                if (copying) {
                    rel = uniqueRel(rel);
                    const QString dst = root + QLatin1Char('/') + rel;
                    if (!QFile::copy(entry.file, dst)) { errors << QStringLiteral("Couldn't copy %1").arg(entry.rel); continue; }
                    if (QFileInfo::exists(MatProps::sidecarFor(entry.file))) QFile::copy(MatProps::sidecarFor(entry.file), MatProps::sidecarFor(dst));
                    ++n;
                } else {
                    QString err = relocate(entry, rel, &others);
                    if (err.isEmpty()) ++n;
                    else errors << err;
                }
            }
            if (op == QStringLiteral("paste") && clipCut) clipKeys.clear();
            finish(QStringLiteral("%1 %2 texture%3 to %4").arg(copying ? QStringLiteral("Copied") : QStringLiteral("Moved")).arg(n)
                       .arg(n == 1 ? QString() : QStringLiteral("s")).arg(dest.isEmpty() ? QStringLiteral("the top level") : dest));
            return;
        }
        if (op == QStringLiteral("rename") && !keys.isEmpty()) {
            const TexEntry *e = library.find(keys.first());
            if (!e) return;
            const TexEntry entry = *e;
            bool ok = false;
            QString nm = QInputDialog::getText(this, QStringLiteral("Rename texture"), QStringLiteral("New name:"), QLineEdit::Normal,
                                               QFileInfo(entry.rel).completeBaseName(), &ok).trimmed();
            if (!ok || nm.isEmpty()) return;
            nm.replace(QLatin1Char('/'), QLatin1Char('_'));
            const QString dirPart = entry.rel.contains(QLatin1Char('/')) ? entry.rel.section(QLatin1Char('/'), 0, -2) + QLatin1Char('/') : QString();
            const QString err = relocate(entry, dirPart + nm + QLatin1Char('.') + QFileInfo(entry.rel).suffix(), &others);
            if (!err.isEmpty()) errors << err;
            finish(err.isEmpty() ? QStringLiteral("Renamed to %1").arg(nm) : QString());
            return;
        }
        if (op == QStringLiteral("delete")) {
            int here = 0;
            QPair<int, int> there{0, 0};
            for (const QString &k : keys) {
                here += bonk_material_usage(k.toUtf8().constData());
                auto u = otherUsage(k);
                there.first += u.first;
                there.second += u.second;
            }
            QString usage = here || there.second ? QStringLiteral("\n\nUsed on %1 face%2 in this model%3. Those faces will show it as missing.")
                                                       .arg(here).arg(here == 1 ? QString() : QStringLiteral("s"))
                                                       .arg(there.first ? QStringLiteral(" and %1 face(s) in %2 other model(s)").arg(there.second).arg(there.first) : QString())
                                                 : QString();
            if (QMessageBox::question(this, QStringLiteral("Delete texture"),
                    QStringLiteral("Move %1 to the Trash (with its properties and VTF)?%2").arg(keys.join(QStringLiteral(", ")), usage)) != QMessageBox::Yes)
                return;
            for (const QString &k : keys) {
                const TexEntry *e = library.find(k);
                if (!e) continue;
                const TexEntry entry = *e;
                if (!QFile::moveToTrash(entry.file)) errors << QStringLiteral("Couldn't move %1 to the Trash").arg(entry.rel);
                if (QFileInfo::exists(MatProps::sidecarFor(entry.file))) QFile::moveToTrash(MatProps::sidecarFor(entry.file));
                if (QFileInfo::exists(library.vtfPath(k))) QFile::moveToTrash(library.vtfPath(k));
            }
            finish(QStringLiteral("Moved to the Trash"));
            return;
        }
        if (op == QStringLiteral("newfolder")) {
            bool ok = false;
            QString nm = QInputDialog::getText(this, QStringLiteral("New folder"), QStringLiteral("Folder name:"), QLineEdit::Normal, QString(), &ok);
            nm = cleanGamePath(nm).replace(QLatin1Char('/'), QLatin1Char('_'));
            if (!ok || nm.isEmpty()) return;
            const QString rel = arg.isEmpty() ? nm : arg + QLatin1Char('/') + nm;
            QDir().mkpath(root + QLatin1Char('/') + rel);
            finish(QStringLiteral("Made folder %1").arg(rel));
            return;
        }
        if (op == QStringLiteral("renamefolder") || op == QStringLiteral("deletefolder")) {
            const QString folder = arg;
            std::vector<TexEntry> inside;
            for (const TexEntry &e : library.entries)
                if (e.group == folder || e.group.startsWith(folder + QLatin1Char('/'))) inside.push_back(e);
            if (op == QStringLiteral("deletefolder")) {
                int here = 0, there = 0;
                for (const TexEntry &e : inside) {
                    here += bonk_material_usage(e.key.toUtf8().constData());
                    there += otherUsage(e.key).second;
                }
                if (QMessageBox::question(this, QStringLiteral("Delete folder"),
                        QStringLiteral("Move %1/ and its %2 texture(s) to the Trash?%3").arg(folder).arg(inside.size())
                            .arg(here + there ? QStringLiteral("\n\nThey're used on %1 face(s) in your models.").arg(here + there) : QString())) != QMessageBox::Yes)
                    return;
                for (const TexEntry &e : inside)
                    if (QFileInfo::exists(library.vtfPath(e.key))) QFile::moveToTrash(library.vtfPath(e.key));
                if (!QFile::moveToTrash(root + QLatin1Char('/') + folder)) errors << QStringLiteral("Couldn't move %1 to the Trash").arg(folder);
                if (picker->folder() == folder || picker->folder().startsWith(folder + QLatin1Char('/'))) picker->enter(QString());
                finish(QStringLiteral("Moved %1/ to the Trash").arg(folder));
                return;
            }
            bool ok = false;
            QString nm = QInputDialog::getText(this, QStringLiteral("Rename folder"), QStringLiteral("New name:"), QLineEdit::Normal, folder.section(QLatin1Char('/'), -1), &ok);
            nm = cleanGamePath(nm).replace(QLatin1Char('/'), QLatin1Char('_'));
            if (!ok || nm.isEmpty()) return;
            const QString parent = folder.contains(QLatin1Char('/')) ? folder.section(QLatin1Char('/'), 0, -2) + QLatin1Char('/') : QString();
            const QString nf = parent + nm;
            if (QFileInfo::exists(root + QLatin1Char('/') + nf)) {
                QMessageBox::warning(this, QStringLiteral("Rename folder"), QStringLiteral("%1 already exists").arg(nf));
                return;
            }
            // move the whole folder (anything else you keep in it comes along)
            if (!QDir(root).rename(folder, nf)) {
                QMessageBox::warning(this, QStringLiteral("Rename folder"), QStringLiteral("Couldn't rename %1").arg(folder));
                return;
            }
            if (QFileInfo::exists(project.originalsDir() + QLatin1Char('/') + folder)) QDir(project.originalsDir()).rename(folder, nf);
            const QString vtfRoot = project.addonDir() + QLatin1Char('/') + project.texturePool;
            if (QFileInfo::exists(vtfRoot + QLatin1Char('/') + cleanGamePath(folder))) {
                QDir().mkpath(QFileInfo(vtfRoot + QLatin1Char('/') + nf).absolutePath());
                QDir(vtfRoot).rename(cleanGamePath(folder), cleanGamePath(nf));
            }
            for (const TexEntry &e : inside) {
                const QString newKey = keyForRel(nf + e.rel.mid(folder.size()));
                if (newKey != e.key) others += renameRefs(e.key, newKey);
            }
            if (picker->folder() == folder) picker->enter(nf);
            finish(QStringLiteral("Renamed %1/ to %2/").arg(folder, nf));
            return;
        }
        if (op == QStringLiteral("colour")) {
            QColor c = QColorDialog::getColor(QColor(QSettings().value("picker/lastColour", "#d06030").toString()), this, QStringLiteral("New color texture"));
            if (!c.isValid()) return;
            QSettings().setValue("picker/lastColour", c.name());
            const QString key = colorKey(c);
            if (key.isEmpty()) return;
            QByteArray kb = key.toUtf8();
            bonk_set_current_material(kb.constData());
            if (bonk_tool() != 6) command(CMD_TOOL_FACE);
            picker->enter(QStringLiteral("colors"));
            statusBar()->showMessage(QStringLiteral("Color %1 is ready: right-click faces to paint it").arg(key), 5000);
            handle(F_TOOL);
            return;
        }
    }

    /// The project's colour swatch for `c` (colors/<hex>), made if it's new; an existing
    /// swatch of the same colour is reused even if it was renamed. Empty if it couldn't be saved.
    QString colorKey(const QColor &c) {
        const QString root = project.texturesDir();
        const QString hex = c.name().mid(1).toLower();
        const QString rel = QStringLiteral("colors/") + hex + QStringLiteral(".png");
        const QString path = root + QLatin1Char('/') + rel;
        QString key = QStringLiteral("colors/") + hex;
        for (const TexEntry &e : library.entries) {
            if (!e.group.startsWith(QStringLiteral("colors"))) continue;
            QImage im(e.file);
            if (im.width() == 16 && im.height() == 16 && im.pixelColor(0, 0).rgb() == c.rgb()) {
                key = e.key;
                break;
            }
        }
        if (!library.find(key)) {
            QDir().mkpath(QFileInfo(path).absolutePath());
            QImage img(16, 16, QImage::Format_RGB32);
            img.fill(c);
            if (!img.save(path)) {
                QMessageBox::warning(this, QStringLiteral("Color"), QStringLiteral("Couldn't save %1").arg(rel));
                return QString();
            }
            library.forget({path});
            library.scan();
        }
        return key;
    }

    /// Material Properties for a project texture.
    // ------------------------------------------- Towns & Cities' own textures

    /// The Towns & Cities addon: the folder chosen in the picker, else the one
    /// in Garry's Mod's addons with materials/st_homeconstruct in it.
    static bool isTcAddon(const QString &dir) {
        return !dir.isEmpty() && (QFileInfo::exists(dir + QStringLiteral("/materials/st_homeconstruct")) ||
                                  (dir.endsWith(QStringLiteral(".gma"), Qt::CaseInsensitive) && QFileInfo(dir).isFile()));
    }
    QString findTcAddon() const {
        const QString env = qEnvironmentVariable("BONK_TC_ADDON");
        if (isTcAddon(env)) return env;
        const QString chosen = QSettings().value("tc/addon").toString();
        if (isTcAddon(chosen)) return chosen;
        SteamFind sf;
        sf.detect();
        const QString addons = sf.addonsDir();
        if (addons.isEmpty()) return QString();
        QStringList found;
        for (const QString &d : QDir(addons).entryList(QDir::Dirs | QDir::NoDotAndDotDot))
            if (isTcAddon(addons + QLatin1Char('/') + d)) found << addons + QLatin1Char('/') + d;
        // the real one before copies of it (its lua is the biggest tell)
        for (const QString &d : found)
            if (QFileInfo::exists(d + QStringLiteral("/lua/st_homeconstruct"))) return d;
        return found.value(0);
    }

    void loadLinkedInUse() {
        if (library.linked.empty()) return;
        const QString used = QString::fromUtf8(bonk_used_materials());
        if (used == linkedUsedSeen) return;
        linkedUsedSeen = used;
        bool any = false;
        for (const QString &k : used.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const TexEntry *e = library.find(k);
            if (e && e->linked) any |= library.ensureLoaded(k);
        }
        if (any) {
            syncTextureAlpha();
            repaintAll();
        }
    }
    QString linkedUsedSeen;
    bool tcSynced = false;

    /// The picker's Towns & Cities view. sync: once a session, bring the
    /// pictures up to date with the addon; refresh: now; find: choose the folder.
    void tcTextures(const QString &op) {
        if (op == QStringLiteral("sync") && tcSynced) return;
        if (op == QStringLiteral("find")) {
            const QString start = QSettings().value("tc/addon").toString();
            const QString dir = QFileDialog::getExistingDirectory(this, QStringLiteral("The Towns & Cities addon folder (it has lua and materials in it)"),
                                                                  start.isEmpty() ? QDir::homePath() : start);
            if (dir.isEmpty()) return;
            if (!isTcAddon(dir)) {
                QMessageBox::information(this, QStringLiteral("Towns & Cities textures"),
                                         QStringLiteral("That folder has no <b>materials/st_homeconstruct</b> in it.<br><br>"
                                                        "Choose the addon's own folder, for example <i>garrysmod/addons/st_homeconstruct</i>."));
                return;
            }
            QSettings().setValue("tc/addon", dir);
        }
        tcSynced = true;
        const QString addon = findTcAddon();
        if (addon.isEmpty()) {
            picker->tcNote = QStringLiteral("Bonk couldn't find the Towns & Cities addon in Garry's Mod's addons folder.");
            library.scanLinked();
            picker->rebuild();
            return;
        }
        MatSource src;
        if (!src.open(addon)) {
            picker->tcNote = QStringLiteral("%1: %2").arg(tildePath(addon), src.error);
            library.scanLinked();
            picker->rebuild();
            return;
        }
        // every material whose texture is in the addon itself (the ones that
        // borrow a Workshop pack's textures aren't the addon's to hand out)
        struct Item { QString key, base, bump; SourceVmt vmt; };
        std::vector<Item> items, todo;
        int borrowed = 0;
        for (const QString &key : src.materials()) {
            if (!key.contains(QStringLiteral("st_homeconstruct/")) || key.contains(QStringLiteral("/ui/"))) continue;
            const SourceVmt vmt = SourceVmt::load(src, key);
            if (!vmt.ok) continue;
            const QString base = SourceVmt::clean(vmt.params.value(QStringLiteral("$basetexture")));
            if (base.isEmpty()) continue;
            if (!src.has(base + QStringLiteral(".vtf"))) {
                ++borrowed;
                continue;
            }
            const QString bump = SourceVmt::clean(vmt.params.value(QStringLiteral("$bumpmap"), vmt.params.value(QStringLiteral("$normalmap"))));
            items.push_back({key, base, bump, vmt});
        }
        const QString root = TextureLibrary::linkCache();
        QSet<QString> keep;
        for (const Item &it : items) {
            keep.insert(it.key);
            const QFileInfo png(root + QLatin1Char('/') + it.key + QStringLiteral(".png"));
            const QDateTime newest = std::max(src.modified(it.key + QStringLiteral(".vmt")), src.modified(it.base + QStringLiteral(".vtf")));
            if (!png.exists() || png.lastModified() < newest || !QFileInfo::exists(TextureLibrary::linkInfo(it.key)) ||
                !QFileInfo::exists(TextureLibrary::linkThumb(it.key)))
                todo.push_back(it);
        }
        QStringList problems;
        if (!todo.empty()) {
            QProgressDialog prog(QStringLiteral("Reading Towns & Cities' textures…"), QStringLiteral("Stop"), 0, int(todo.size()), this);
            prog.setWindowModality(Qt::WindowModal);
            prog.setMinimumDuration(400);
            for (size_t i = 0; i < todo.size(); ++i) {
                const Item &it = todo[i];
                prog.setValue(int(i));
                if (i % 8 == 0) QCoreApplication::processEvents();
                if (prog.wasCanceled()) break;
                const QByteArray data = src.read(it.base + QStringLiteral(".vtf"));
                int w = 0, h = 0;
                const uchar *px = bonk_vtf_decode(reinterpret_cast<const uchar *>(data.constData()), size_t(data.size()), &w, &h);
                if (!px) {
                    problems << QStringLiteral("%1: %2").arg(it.key, QString::fromUtf8(bonk_last_error()));
                    keep.remove(it.key);
                    continue;
                }
                const QImage img = QImage(px, w, h, w * 4, QImage::Format_RGBA8888).copy();
                const QString png = root + QLatin1Char('/') + it.key + QStringLiteral(".png");
                QDir().mkpath(QFileInfo(png).absolutePath());
                QDir().mkpath(QFileInfo(TextureLibrary::linkThumb(it.key)).absolutePath());
                if (!img.save(png, "PNG") ||
                    !img.scaled(192, 192, Qt::KeepAspectRatio, Qt::SmoothTransformation).save(TextureLibrary::linkThumb(it.key), "PNG")) {
                    problems << QStringLiteral("%1: couldn't write its picture").arg(it.key);
                    keep.remove(it.key);
                    continue;
                }
                writeIfChanged(TextureLibrary::linkInfo(it.key), QStringLiteral("%1\n%2\n%3 %4\n").arg(it.base, it.bump).arg(w).arg(h).toUtf8());
                // its look in the game (shine, see-through…) as the starting material properties
                if (!QFileInfo::exists(MatProps::sidecarFor(png))) {
                    const MatProps mp_ = it.vmt.props();
                    if (!mp_.isDefault()) mp_.saveSidecar(png);
                }
            }
            prog.setValue(int(todo.size()));
        }
        // textures the addon no longer has
        if (QFileInfo::exists(root)) {
            QDirIterator old(root, {QStringLiteral("*.link")}, QDir::Files, QDirIterator::Subdirectories);
            QStringList gone;
            while (old.hasNext()) {
                const QString f = old.next();
                const QString key = QDir(root).relativeFilePath(f).chopped(5);
                if (!keep.contains(key)) gone << key;
            }
            for (const QString &key : gone) {
                QFile::remove(TextureLibrary::linkInfo(key));
                QFile::remove(root + QLatin1Char('/') + key + QStringLiteral(".png"));
                QFile::remove(TextureLibrary::linkThumb(key));
            }
        }
        picker->tcNote = items.empty() ? QStringLiteral("%1 has no textures of its own.").arg(tildePath(addon)) : QString();
        library.scanLinked();
        linkedUsedSeen.clear();
        picker->rebuild();
        QString msg = QStringLiteral("Towns & Cities: %1 textures from %2").arg(library.linked.size()).arg(tildePath(addon));
        if (!todo.empty()) msg += QStringLiteral(" (%1 read just now)").arg(todo.size() - size_t(problems.size()));
        if (borrowed) msg += QStringLiteral("; %1 that borrow a Workshop pack's textures are left out").arg(borrowed);
        if (!problems.isEmpty()) msg += QStringLiteral("; couldn't read %1: %2").arg(problems.size()).arg(problems.first());
        statusBar()->showMessage(msg, 9000);
    }

    void materialProperties(const QString &key) {
        const TexEntry *e = library.find(key);
        if (!e) return;
        if (key.startsWith(QStringLiteral("colors/"))) {
            colorFinish(key, e->file);
            return;
        }
        QStringList keys;
        for (const TexEntry &x : library.entries) keys << x.key;
        MaterialDialog d(this, key, e->file, project.texturePool, keys, true);
        d.fileFor = [this](const QString &k) { const TexEntry *t = library.find(k); return t ? t->file : QString(); };
        d.maskWritten = [this](const QString &f) { maskWritten(f); };
        if (e->linked) d.setLink(e->gameTex, e->gameBump);
        if (d.exec() == QDialog::Accepted) {
            library.scan(); // badges
            syncTextureAlpha();
            handle(0);
            linkTouch();
        }
    }

    // ------------------------------------------------------------ Bonk Link

    /// File → Link to Garry's Mod: the piece goes live in the game as it's
    /// edited (STHC Bonk Link, a companion addon kept apart from STHC), and
    /// F8 swaps between Bonk and the game.
    struct Link {
        bool on = false;
        QString gmod, data, mats, slug; // garrysmod/, its data/bonk_link, materials/bonk_link/<project>
        quint64 seenPrint = 0;
        qint64 changedAt = 0;           // ms: an edit not pushed yet
        QString lastText, matSig, lastToBonk;
        QStringList problems; // textures the last push couldn't send
        QByteArray iconSig;
        int matRev = 0, iconRev = 0, stamp = 0;
        bool fresh = false;              // the addon was just installed: GMod needs a restart
        QTimer *timer = nullptr;
        QLabel *badge = nullptr;
        QAction *action = nullptr;
    } link;

    void setLinked(bool on) {
        if (on == link.on) return;
        if (on) {
            if (!ensureProject()) { link.action->setChecked(false); return; }
            SteamFind sf;
            sf.detect();
            if (sf.gmodDir.isEmpty()) {
                link.action->setChecked(false);
                gmodMissing(QStringLiteral("Couldn't find Garry's Mod. Choose the Garry's Mod folder in Settings → Garry's Mod, then link again."));
                return;
            }
            link.gmod = sf.gmodDir + QStringLiteral("/garrysmod");
            const QByteArray ad = rustPath(link.gmod + QStringLiteral("/addons/sthc_bonk_link"));
            const int r = bonk_link_install(ad.constData());
            if (r < 0) {
                link.action->setChecked(false);
                QMessageBox::warning(this, QStringLiteral("Link to Garry's Mod"), QString::fromUtf8(bonk_last_error()));
                return;
            }
            link.fresh = r == 1;
            link.slug = tcSlug(project.name).isEmpty() ? QStringLiteral("project") : tcSlug(project.name);
            link.data = link.gmod + QStringLiteral("/data/bonk_link");
            link.mats = link.gmod + QStringLiteral("/materials/bonk_link/") + link.slug;
            QDir().mkpath(link.data + QStringLiteral("/pieces"));
            QDir(link.mats).removeRecursively(); // a fresh start: last session's live files
            link.matSig.clear();
            link.iconSig.clear();
            link.lastText.clear();
            link.seenPrint = 0;
            link.lastToBonk = readSmall(link.data + QStringLiteral("/to_bonk.txt"));
            link.on = true;
            link.action->setChecked(true);
            livePush();
            link.timer->start(250);
            if (!qEnvironmentVariableIsSet("BONK_ASSUME_YES")) QMessageBox::information(this, QStringLiteral("Linked to Garry's Mod"),
                link.fresh ? QStringLiteral("<p>Bonk installed <b>STHC Bonk Link</b> in garrysmod/addons. It's a small companion to Towns &amp; Cities, "
                                            "kept apart from it, only for making pieces.</p><p><b>Restart Garry's Mod once</b> so it loads, then start a "
                                            "single-player game. Your piece is in Furnish under its category and changes as you edit it.</p>"
                                            "<p><b>F8</b> swaps between Bonk and the game, in both.</p>")
                           : QStringLiteral("<p>Start (or keep playing) a single-player game with Towns &amp; Cities. Your piece is in Furnish under its "
                                            "category and changes as you edit it.</p><p><b>F8</b> swaps between Bonk and the game, in both.</p>"));
        } else {
            link.on = false;
            link.timer->stop();
            QFile::remove(link.data + QStringLiteral("/stamp.txt")); // the game stops reading
            link.action->setChecked(false);
        }
        updateLinkBadge();
    }

    static QString readSmall(const QString &path) {
        QFile f(path);
        return f.open(QIODevice::ReadOnly) ? QString::fromUtf8(f.read(4096)).trimmed() : QString();
    }
    static bool writeIfChanged(const QString &path, const QByteArray &data) {
        QFile r(path);
        if (r.open(QIODevice::ReadOnly) && r.readAll() == data) return false;
        r.close();
        QDir().mkpath(QFileInfo(path).absolutePath());
        QSaveFile f(path);
        if (!f.open(QIODevice::WriteOnly)) return false;
        f.write(data);
        return f.commit();
    }

    /// Every 250 ms while linked: push edits (after a short pause), notice F8 in the game, show the game's state.
    void linkTick() {
        if (!link.on) return;
        const quint64 fp = bonk_doc_fingerprint();
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        if (fp != link.seenPrint) {
            link.seenPrint = fp;
            link.changedAt = now;
        }
        if (link.changedAt && now - link.changedAt > 400 && !(QGuiApplication::mouseButtons() & Qt::LeftButton)) livePush();
        const QString tb = readSmall(link.data + QStringLiteral("/to_bonk.txt"));
        if (!tb.isEmpty() && tb != link.lastToBonk) {
            link.lastToBonk = tb;
            bringBonkForward();
        }
        static int n = 0;
        if (++n % 8 == 0) updateLinkBadge();
    }

    /// Something outside the model changed (a colour's finish, material properties): push again.
    void linkTouch() {
        if (link.on) link.changedAt = QDateTime::currentMSecsSinceEpoch() - 1000;
    }

    void updateLinkBadge() {
        if (!link.badge) return;
        if (!link.on) { link.badge->hide(); return; }
        const QJsonObject g = QJsonDocument::fromJson(readSmall(link.data + QStringLiteral("/game.txt")).toUtf8()).object();
        const bool live = !g.isEmpty() && QDateTime::currentSecsSinceEpoch() - qint64(g.value(QStringLiteral("time")).toDouble()) < 8;
        link.badge->setText(live ? QStringLiteral("  ● GMod linked · %1 · F8 to switch  ").arg(g.value(QStringLiteral("map")).toString())
                                 : link.fresh ? QStringLiteral("  ○ GMod: restart it once, then start a single-player game  ")
                                              : QStringLiteral("  ○ GMod: waiting for a single-player game  "));
        link.badge->setStyleSheet(QStringLiteral("QLabel{color:%1;font-weight:bold}").arg(live ? tc::Mint.name() : tc::Amber.name()));
        link.badge->show();
    }

    /// The piece as it is now, into garrysmod/ for STHC Bonk Link: its materials
    /// (a new folder whenever they change, so the game never draws a stale one),
    /// its icon, and the piece table. Colours need no files.
    void livePush() {
        link.changedAt = 0;
        if (!link.on || !project.isOpen()) return;
        const QString id = pieceId();
        QStringList clear, colors, finishes, textures;
        for (const QString &key : QString::fromUtf8(bonk_used_materials()).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const MatProps mp_ = propsFor(key);
            QColor c;
            if (swatchColor(key, &c)) {
                colors << key + QLatin1Char('\t') + c.name();
                if (!mp_.finish.isEmpty()) finishes << key + QLatin1Char('\t') + mp_.finish;
            } else {
                if (mp_.transparency == 2) clear << key;
                textures << key;
            }
        }
        // the materials' fingerprint: their VMTs and their images
        QString sig;
        QStringList images;
        for (const QString &key : textures) {
            const MatProps mp_ = propsFor(key);
            sig += mp_.vmt(key, QStringLiteral("@")) + QLatin1Char('\n');
            images << key << mp_.extraTextures();
        }
        images.removeDuplicates();
        for (const QString &k : images)
            if (const TexEntry *e = library.find(k)) sig += k + QString::number(QFileInfo(e->file).lastModified().toMSecsSinceEpoch()) + QLatin1Char('\n');
        if (sig != link.matSig) {
            link.matSig = sig;
            ++link.matRev;
            const QString pool = QStringLiteral("bonk_link/%1/m%2").arg(link.slug).arg(link.matRev);
            const QString dir = link.gmod + QStringLiteral("/materials/") + pool;
            link.problems.clear();
            for (const QString &k : images) {
                const TexEntry *e = library.find(k);
                if (!e) {
                    link.problems << QStringLiteral("%1: not in the texture library").arg(k);
                    continue;
                }
                if (e->linked) continue; // Towns & Cities' own: already in the game
                if (!e->converted) {
                    const QString err = library.convert(*e);
                    if (!err.isEmpty()) {
                        link.problems << QStringLiteral("%1: %2").arg(k, err);
                        continue;
                    }
                    library.scan();
                }
                const TexEntry *e2 = library.find(k);
                const QString to = dir + QLatin1Char('/') + k + QStringLiteral(".vtf");
                QDir().mkpath(QFileInfo(to).absolutePath());
                QFile::remove(to);
                if (!e2 || e2->vtf.isEmpty() || !QFileInfo::exists(e2->vtf)) link.problems << QStringLiteral("%1: no VTF was made").arg(k);
                else if (!QFile::copy(e2->vtf, to)) link.problems << QStringLiteral("%1: couldn't copy its VTF into Garry's Mod").arg(k);
            }
            // a VMT typed by hand names the export's texture folder: point it at the live one
            QString exportPool = project.texturePool;
            if (exportPool.startsWith(QStringLiteral("materials/"))) exportPool.remove(0, 10);
            while (exportPool.endsWith(QLatin1Char('/'))) exportPool.chop(1);
            for (const QString &k : textures) {
                QString text = propsFor(k).vmt(k, pool);
                if (!propsFor(k).custom.trimmed().isEmpty() && !exportPool.isEmpty())
                    text.replace(QRegularExpression(QStringLiteral("([\"\\s])") + QRegularExpression::escape(exportPool) + QStringLiteral("(?=[/\\\\])"),
                                                    QRegularExpression::CaseInsensitiveOption),
                                 QStringLiteral("\\1") + pool);
                if (!text.contains(QStringLiteral("$model"))) {
                    const int at = text.indexOf(QStringLiteral("{\n"));
                    if (at >= 0) text.insert(at + 2, QStringLiteral("\t\"$model\" \"1\"\n"));
                }
                writeIfChanged(dir + QStringLiteral("/pieces/") + id + QLatin1Char('/') + QString::fromUtf8(bonk_tc_flat(k.toUtf8().constData())) + QStringLiteral(".vmt"), text.toUtf8());
            }
            writeIfChanged(dir + QStringLiteral("/pieces/") + id + QStringLiteral("/bonk_hidden.vmt"),
                           QByteArrayLiteral("\"VertexLitGeneric\"\n{\n\t\"$basetexture\" \"tools/toolsnodraw\"\n\t\"$no_draw\" \"1\"\n\t\"$translucent\" \"1\"\n\t\"$alpha\" \"0\"\n}\n"));
            // keep this folder and the one before it (the game may still be drawing it)
            for (const QString &old : QDir(link.mats).entryList({QStringLiteral("m*")}, QDir::Dirs | QDir::NoDotAndDotDot)) {
                const int r = old.mid(1).toInt();
                if (r > 0 && r < link.matRev - 1) QDir(link.mats + QLatin1Char('/') + old).removeRecursively();
            }
        }
        // the piece table
        const QString vmtDir = QStringLiteral("bonk_link/%1/m%2/pieces/%3").arg(link.slug).arg(link.matRev).arg(id);
        const QString tmp = project.buildDir() + QStringLiteral("/live_piece.lua");
        QDir().mkpath(project.buildDir());
        QString pretty = modelStem();
        pretty.replace(QLatin1Char('_'), QLatin1Char(' '));
        if (!pretty.isEmpty()) pretty[0] = pretty[0].toUpper();
        const QString name = PieceSettings::current().name.isEmpty() ? pretty : PieceSettings::current().name;
        const QByteArray idB = id.toUtf8(), nameB = name.toUtf8(), vdB = vmtDir.toUtf8(), clB = clear.join(QLatin1Char('\n')).toUtf8(),
                         coB = colors.join(QLatin1Char('\n')).toUtf8(), fiB = finishes.join(QLatin1Char('\n')).toUtf8(), lpB = rustPath(tmp);
        int out[7] = {0};
        bonk_set_simplify_detail(float(prefs.simplifyDetail));
        const int phys = bonk_collision_pieces() > 0 ? 0 : 1; // no collision layer yet: the visual brushes stand in
        if (!bonk_tc_export(idB.constData(), nameB.constData(), vdB.constData(), clB.constData(), coB.constData(), fiB.constData(), phys,
                            float(prefs.simplifyDetail), lpB.constData(), out)) {
            statusBar()->showMessage(QStringLiteral("GMod link: %1").arg(QString::fromUtf8(bonk_last_error())), 5000);
            return;
        }
        // the icon (a new name when it changes: the game keeps pictures it has loaded)
        const QImage icon = pieceIcon(128);
        QByteArray png;
        {
            QBuffer b(&png);
            b.open(QIODevice::WriteOnly);
            icon.save(&b, "PNG");
        }
        if (png != link.iconSig) {
            link.iconSig = png;
            ++link.iconRev;
            const QString idir = link.mats + QStringLiteral("/icons");
            for (const QString &old : QDir(idir).entryList({id + QStringLiteral("_*.png")}, QDir::Files)) QFile::remove(idir + QLatin1Char('/') + old);
            writeIfChanged(idir + QStringLiteral("/%1_%2.png").arg(id).arg(link.iconRev), png);
        }
        const QByteArray iconB = QStringLiteral("bonk_link/%1/icons/%2_%3.png").arg(link.slug, id).arg(link.iconRev).toUtf8();
        const char *lit = bonk_link_literal(lpB.constData(), iconB.constData());
        if (!lit) return;
        const QString text = QString::fromUtf8(lit);
        if (text == link.lastText) return;
        link.lastText = text;
        writeIfChanged(link.data + QStringLiteral("/pieces/") + id + QStringLiteral(".txt"), text.toUtf8());
        writeIfChanged(link.data + QStringLiteral("/stamp.txt"), QByteArray::number(++link.stamp) + ' ' + QByteArray::number(QDateTime::currentMSecsSinceEpoch()));
        if (!link.problems.isEmpty())
            statusBar()->showMessage(QStringLiteral("Sent %1 to Garry's Mod, but some textures won't show there: %2").arg(name, link.problems.join(QStringLiteral("; "))), 12000);
        else
            statusBar()->showMessage(QStringLiteral("Sent %1 to Garry's Mod").arg(name), 1500);
    }

    /// F8: push the latest, then bring Garry's Mod forward.
    void switchToGame() {
        if (!link.on) {
            statusBar()->showMessage(QStringLiteral("Link to Garry's Mod first (File menu), then F8 swaps between Bonk and the game"), 5000);
            return;
        }
        livePush();
        if (!raiseGameWindow())
            statusBar()->showMessage(QStringLiteral("Couldn't find Garry's Mod's window. Is the game running?") +
#ifdef Q_OS_WIN
                                     QString(),
#else
                                     QStringLiteral(" (Bonk uses wmctrl or xdotool to switch windows on Linux; on Wayland switch with Alt+Tab)"),
#endif
                                     6000);
    }

#ifdef Q_OS_WIN
    static void forceForeground(HWND h) {
        if (IsIconic(h)) ShowWindow(h, SW_RESTORE);
        const DWORD fg = GetWindowThreadProcessId(GetForegroundWindow(), nullptr), me = GetCurrentThreadId();
        if (fg != me) AttachThreadInput(fg, me, TRUE);
        BringWindowToTop(h);
        SetForegroundWindow(h);
        SetFocus(h);
        if (fg != me) AttachThreadInput(fg, me, FALSE);
    }
#endif

    bool raiseGameWindow() {
#ifdef Q_OS_WIN
        // Source games' windows are class Valve001
        HWND h = FindWindowW(L"Valve001", nullptr);
        if (!h) return false;
        forceForeground(h);
        return true;
#else
        for (const QStringList &cmd : {QStringList{QStringLiteral("wmctrl"), QStringLiteral("-a"), QStringLiteral("Garry's Mod")},
                                       QStringList{QStringLiteral("xdotool"), QStringLiteral("search"), QStringLiteral("--name"), QStringLiteral("^Garry's Mod"), QStringLiteral("windowactivate")}}) {
            QProcess p;
            p.start(cmd.first(), cmd.mid(1));
            if (p.waitForFinished(1500) && p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0) return true;
        }
        return false;
#endif
    }

    /// F8 in the game: Bonk comes forward.
    void bringBonkForward() {
        if (isMinimized()) showNormal();
        raise();
        activateWindow();
#ifdef Q_OS_WIN
        forceForeground(HWND(winId()));
#else
        QProcess::startDetached(QStringLiteral("wmctrl"), {QStringLiteral("-i"), QStringLiteral("-a"), QStringLiteral("0x%1").arg(quint64(winId()), 0, 16)});
#endif
        statusBar()->showMessage(QStringLiteral("Back from Garry's Mod"), 1500);
    }

    /// A reflection mask Bonk (re)wrote: drop its old VTF so the next compile converts the new one.
    void maskWritten(const QString &file) {
        library.scan();
        for (const TexEntry &t : library.entries)
            if (QFileInfo(t.file) == QFileInfo(file) && !t.vtf.isEmpty() && QFileInfo::exists(t.vtf)) QFile::remove(t.vtf);
        library.scan();
    }

    /// Texture Picker → Reflections…: switch reflections on with a look and a few
    /// sliders; Bonk writes the VMT lines and, if asked, the mask.
    void reflections(const QString &key) {
        const TexEntry *e = library.find(key);
        if (!e || key.startsWith(QStringLiteral("colors/"))) return;
        if (e->linked) {
            statusBar()->showMessage(QStringLiteral("%1 is Towns & Cities' own texture: set its reflections in Material Properties").arg(key), 6000);
            return;
        }
        const QByteArray kb = key.toUtf8();
        const QString ov = QString::fromUtf8(bonk_mat_override(kb.constData()));
        const QString file = e->file;
        MatProps p = ov.isEmpty() ? MatProps::loadSidecar(file) : MatProps::parse(ov);
        ReflectionsDialog d(this, key, file, p, [this](const QString &k) { const TexEntry *t = library.find(k); return t ? t->file : QString(); });
        QStringList keys;
        for (const TexEntry &x : library.entries) keys << x.key;
        d.setMaskChoices(keys);
        if (d.exec() != QDialog::Accepted) return;
        if (!ov.isEmpty()) {
            const QByteArray pb = d.props.serialize().toUtf8();
            bonk_set_mat_override(kb.constData(), pb.constData());
        } else {
            d.props.saveSidecar(file);
        }
        if (!d.maskFile.isEmpty()) maskWritten(d.maskFile);
        else library.scan();
        statusBar()->showMessage(d.props.envmap ? QStringLiteral("%1 reflects now (%2%%): compile to see it in Towns & Cities").arg(key).arg(int(std::lround(d.props.envTint * 100)))
                                                : QStringLiteral("%1 doesn't reflect").arg(key), 6000);
        handle(0);
        linkTouch();
    }

    /// Material Properties on a colour: which of Towns & Cities' own materials it tints.
    void colorFinish(const QString &key, const QString &imageFile) {
        const QByteArray kb = key.toUtf8();
        const QString ov = QString::fromUtf8(bonk_mat_override(kb.constData()));
        MatProps p = ov.isEmpty() ? MatProps::loadSidecar(imageFile) : MatProps::parse(ov);
        QColor c;
        swatchColor(key, &c);
        ColorFinishDialog d(this, c, p.finish, !ov.isEmpty(), bonk_material_usage(kb.constData()));
        const int r = d.exec();
        if (d.selectFaces) {
            const int n = bonk_select_faces_with(kb.constData());
            statusBar()->showMessage(QStringLiteral("Selected %1 face%2 using %3").arg(n).arg(n == 1 ? QString() : QStringLiteral("s"), key), 5000);
            handle(F_TOOL);
            return;
        }
        if (r != QDialog::Accepted) return;
        // a new colour: its own swatch, on this model's faces that used the old one
        QString target = key, file = imageFile;
        if (d.colour.rgb() != c.rgb()) {
            target = colorKey(d.colour);
            if (target.isEmpty()) return;
            const QByteArray tb = target.toUtf8();
            bonk_replace_material(kb.constData(), tb.constData(), 0);
            bonk_set_current_material(tb.constData());
            if (const TexEntry *e = library.find(target)) file = e->file;
        }
        const QByteArray tb = target.toUtf8();
        MatProps q = target == key ? p : (d.modelOnly() ? MatProps::parse(QString::fromUtf8(bonk_mat_override(tb.constData()))) : MatProps::loadSidecar(file));
        q.finish = d.finish == QStringLiteral("paint") ? QString() : d.finish;
        if (d.modelOnly()) {
            const QByteArray pb = q.serialize().toUtf8();
            bonk_set_mat_override(tb.constData(), pb.constData());
        } else {
            bonk_set_mat_override(tb.constData(), "");
            q.saveSidecar(file);
        }
        library.scan();
        if (target != key) statusBar()->showMessage(QStringLiteral("Recolored this model's %1 faces to %2").arg(key, target), 5000);
        handle(0);
        linkTouch();
    }

    // ---------------------------------------------------------- animations

    /// Texture Picker → Import Animation…: frames from several images (name
    /// order), one sprite sheet, or a GIF, saved as one strip image (frames
    /// stacked top to bottom) plus its frame count. Compiling turns it into a
    /// multi-frame VTF with an AnimatedTexture proxy.
    void importAnimation(QStringList files = QStringList()) {
        if (!ensureProject()) return;
        if (files.isEmpty())
            files = QFileDialog::getOpenFileNames(this, QStringLiteral("Import animation: pick the frames, a sprite sheet or a GIF"),
                                                  QSettings().value("files/importDir", QDir::homePath()).toString(),
                                                  QStringLiteral("Images (*.png *.jpg *.jpeg *.gif *.PNG *.JPG *.JPEG *.GIF)"));
        if (files.isEmpty()) return;
        QSettings().setValue("files/importDir", QFileInfo(files.first()).absolutePath());
        QList<QImage> frames;
        double fps = 10.0;
        const bool assume = qEnvironmentVariableIsSet("BONK_ASSUME_YES");
        if (files.size() == 1 && files.first().endsWith(QStringLiteral(".gif"), Qt::CaseInsensitive)) {
            QImageReader r(files.first());
            int delays = 0, n = 0;
            while (r.canRead()) {
                QImage im = r.read();
                if (im.isNull()) break;
                frames << im;
                if (r.nextImageDelay() > 0) { delays += r.nextImageDelay(); ++n; }
            }
            if (n) fps = std::clamp(1000.0 * n / delays, 1.0, 60.0);
            if (frames.isEmpty()) {
                QMessageBox::warning(this, QStringLiteral("Import animation"), QStringLiteral("Couldn't read the GIF's frames: %1").arg(r.errorString()));
                return;
            }
        } else if (files.size() == 1) {
            // one image: a sprite sheet. Guess the grid from square frames, then ask.
            QImage sheet(files.first());
            if (sheet.isNull()) return;
            int cols = 1, rows = 1;
            if (sheet.width() > sheet.height() && sheet.width() % sheet.height() == 0) cols = sheet.width() / sheet.height();
            else if (sheet.height() > sheet.width() && sheet.height() % sheet.width() == 0) rows = sheet.height() / sheet.width();
            if (!assume) {
                QDialog d(this);
                d.setWindowTitle(QStringLiteral("Sprite sheet"));
                auto *f = new QFormLayout(&d);
                auto *c = new QSpinBox;
                auto *r = new QSpinBox;
                auto *cnt = new QSpinBox;
                c->setRange(1, 64);
                r->setRange(1, 64);
                cnt->setRange(1, 4096);
                c->setValue(cols);
                r->setValue(rows);
                cnt->setValue(cols * rows);
                f->addRow(new QLabel(QStringLiteral("%1 is %2 × %3. How is it divided? Frames go left to right, then top to bottom.")
                                         .arg(QFileInfo(files.first()).fileName()).arg(sheet.width()).arg(sheet.height())));
                f->addRow(QStringLiteral("Columns"), c);
                f->addRow(QStringLiteral("Rows"), r);
                f->addRow(QStringLiteral("Frames used"), cnt);
                QObject::connect(c, &QSpinBox::valueChanged, &d, [c, r, cnt] { cnt->setValue(c->value() * r->value()); });
                QObject::connect(r, &QSpinBox::valueChanged, &d, [c, r, cnt] { cnt->setValue(c->value() * r->value()); });
                auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
                f->addRow(bb);
                QObject::connect(bb, &QDialogButtonBox::accepted, &d, &QDialog::accept);
                QObject::connect(bb, &QDialogButtonBox::rejected, &d, &QDialog::reject);
                if (d.exec() != QDialog::Accepted) return;
                cols = c->value();
                rows = r->value();
                const int used = cnt->value();
                const int fw = sheet.width() / cols, fh = sheet.height() / rows;
                for (int i = 0; i < std::min(used, cols * rows); ++i) frames << sheet.copy((i % cols) * fw, (i / cols) * fh, fw, fh);
            } else {
                const int fw = sheet.width() / cols, fh = sheet.height() / rows;
                for (int i = 0; i < cols * rows; ++i) frames << sheet.copy((i % cols) * fw, (i / cols) * fh, fw, fh);
            }
        } else {
            // several images: their frames, in natural name order (frame2 before frame10)
            QCollator col;
            col.setNumericMode(true);
            std::sort(files.begin(), files.end(), [&col](const QString &a, const QString &b) { return col.compare(QFileInfo(a).fileName(), QFileInfo(b).fileName()) < 0; });
            for (const QString &f : files) {
                QImage im(f);
                if (im.isNull()) {
                    QMessageBox::warning(this, QStringLiteral("Import animation"), QStringLiteral("Couldn't read %1").arg(QFileInfo(f).fileName()));
                    return;
                }
                frames << im;
            }
        }
        if (frames.size() < 2) {
            QMessageBox::information(this, QStringLiteral("Import animation"), QStringLiteral("An animation needs at least two frames."));
            return;
        }
        // every frame the same power-of-two size, and the strip no taller than GL likes
        QSize fs = resizeTarget(frames.first().size());
        while (fs.height() * frames.size() > 16384 && fs.height() > 4) fs = QSize(std::max(4, fs.width() / 2), fs.height() / 2);
        QImage strip(fs.width(), fs.height() * int(frames.size()), QImage::Format_ARGB32);
        strip.fill(Qt::transparent);
        {
            QPainter q(&strip);
            for (int i = 0; i < frames.size(); ++i)
                q.drawImage(QRect(0, i * fs.height(), fs.width(), fs.height()), frames[i].scaled(fs, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        }
        // its name
        QString base = QFileInfo(files.first()).completeBaseName();
        static const QRegularExpression trail(QStringLiteral("[_\\-\\s]*\\d+$"));
        if (files.size() > 1) base.remove(trail);
        if (base.isEmpty()) base = QStringLiteral("animation");
        QString name = base;
        if (!assume) {
            bool ok = false;
            name = QInputDialog::getText(this, QStringLiteral("Import animation"),
                                         QStringLiteral("%1 frames of %2 × %3. Name it:").arg(frames.size()).arg(fs.width()).arg(fs.height()),
                                         QLineEdit::Normal, base, &ok);
            if (!ok || name.trimmed().isEmpty()) return;
        }
        const QString folder = picker ? picker->folder() : QString();
        const QString dir = project.texturesDir() + (folder.isEmpty() ? QString() : QLatin1Char('/') + folder);
        QDir().mkpath(dir);
        QString path = dir + QLatin1Char('/') + cleanProjectName(name) + QStringLiteral(".png");
        for (int n = 2; QFileInfo::exists(path); ++n) path = dir + QLatin1Char('/') + cleanProjectName(name) + QStringLiteral("_%1.png").arg(n);
        library.pauseScans(true);
        MatProps mp;
        mp.frames = int(frames.size());
        mp.fps = std::round(fps * 10.0) / 10.0;
        if (!strip.save(path) || !mp.saveSidecar(path)) {
            library.pauseScans(false);
            QMessageBox::warning(this, QStringLiteral("Import animation"), QStringLiteral("Couldn't save %1").arg(path));
            return;
        }
        library.markAsked({path});
        library.pauseScans(false);
        syncTextureAlpha();
        handle(F_R3D | F_TOOL);
        statusBar()->showMessage(QStringLiteral("Imported a %1-frame animation (%2 fps): %3. Material Properties → Animation changes its speed.")
                                     .arg(frames.size()).arg(mp.fps).arg(QDir(project.texturesDir()).relativeFilePath(path)), 8000);
    }

    /// Offer to resize images that are over 4096 or not powers of two.
    void offerResize(const QStringList &rels) {
        QString list;
        for (const QString &r : rels) {
            QImageReader rd(project.texturesDir() + QLatin1Char('/') + r);
            QSize s = rd.size(), t = resizeTarget(s);
            list += QStringLiteral("<li><tt>%1</tt>: %2×%3 → %4×%5</li>").arg(r.toHtmlEscaped()).arg(s.width()).arg(s.height()).arg(t.width()).arg(t.height());
        }
        bool yes = !qEnvironmentVariableIsEmpty("BONK_ASSUME_YES");
        if (!yes) {
            QMessageBox box(QMessageBox::Question, QStringLiteral("Resize for Source?"),
                            QStringLiteral("Source textures need power-of-two sizes (up to 4096):"
                                           "<ul>%1</ul>The originals are moved to <b>assets/Original Textures</b>.").arg(list),
                            QMessageBox::NoButton, this);
            QPushButton *rb = box.addButton(QStringLiteral("Resize"), QMessageBox::AcceptRole);
            box.addButton(QStringLiteral("Not Now"), QMessageBox::RejectRole);
            box.setDefaultButton(rb);
            box.exec();
            yes = box.clickedButton() == rb;
        }
        if (!yes) return;
        QStringList errs;
        for (const QString &r : rels) {
            QString e;
            if (!library.resize(r, &e)) errs << e;
        }
        if (!errs.isEmpty()) QMessageBox::warning(this, QStringLiteral("Resize"), errs.join(QLatin1Char('\n')));
        library.scan();
        statusBar()->showMessage(QStringLiteral("Resized %1 texture%2; originals are in assets/Original Textures.")
                                 .arg(rels.size() - errs.size()).arg(rels.size() - errs.size() == 1 ? QString() : QStringLiteral("s")), 5000);
    }

    /// Returns false if the user canceled.
    bool maybeSave() {
        if (!bonk_is_dirty()) return true;
        if (qEnvironmentVariableIsSet("BONK_SCREENSHOT")) return true; // developer screenshots: never stop to ask
        auto r = QMessageBox::warning(this, QStringLiteral("Unsaved changes"),
                                      QStringLiteral("This model has unsaved changes. Save them first?"),
                                      QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
        if (r == QMessageBox::Save) return save();
        return r == QMessageBox::Discard;
    }

    void configure() {
        auto refresh = [this] {
            prefs.apply();
            library.askResize = prefs.askResize;
            picker->applyOnClick = prefs.applyOnClick;
            if (panel && panel->layoutMode() != prefs.toolLayout) panel->setLayoutMode(prefs.toolLayout);
            if (budget) {
                budget->limits = BudgetLimits{prefs.budTris, prefs.budVerts, prefs.budMats, prefs.budPieces};
                budget->update_();
            }
            applyToolKeys();
            syncTool();
            repaintAll();
        };
        SettingsDialog dlg(prefs, refresh, this);
        dlg.exec();
        refresh();
        if (prefs.rememberBisect) QSettings().setValue("tools/bisectMode", bonk_bisect_delete());
    }

protected:
    void changeEvent(QEvent *e) override {
        if (e->type() == QEvent::ActivationChange && !isActiveWindow() && pinView > 0) {
            handle(bonk_focus_lost(pinView)); // place what's being sized / cloned / rotated
        }
        if (e->type() == QEvent::ActivationChange && !isActiveWindow() && captured) {
            bonk_command(CMD_RELEASE_CAPTURE);
            setCapture(false);
            handle(F_R3D | F_R2D);
        }
        QMainWindow::changeEvent(e);
    }
    void closeEvent(QCloseEvent *e) override {
        if (link.on) QFile::remove(link.data + QStringLiteral("/stamp.txt")); // the game stops reading; what's live stays until the map changes
        if (captured) {
            bonk_command(CMD_RELEASE_CAPTURE);
            setCapture(false);
        }
        if (maybeSave()) {
            QSettings st;
            st.setValue("window/geometry", saveGeometry());
            st.setValue("window/layout", saveState(kLayoutVersion));
            e->accept();
        } else {
            e->ignore();
        }
    }

private:
    QTimer timer;
    QElapsedTimer clock;
};

Viewport::Viewport(int id_, MainWindow *mw_) : id(id_), mw(mw_) {
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setMinimumSize(120, 90);
    setAcceptDrops(true); // prefabs from the Prefabs tab
}

void Viewport::dragEnterEvent(QDragEnterEvent *e) {
    if (e->mimeData()->hasFormat(kPrefabMime)) e->acceptProposedAction();
    else e->ignore();
}

void Viewport::dragMoveEvent(QDragMoveEvent *e) {
    if (e->mimeData()->hasFormat(kPrefabMime)) e->acceptProposedAction();
    else e->ignore();
}

void Viewport::dropEvent(QDropEvent *e) {
    if (!e->mimeData()->hasFormat(kPrefabMime)) return e->ignore();
    e->acceptProposedAction();
    const QString file = QString::fromUtf8(e->mimeData()->data(kPrefabMime));
    const QPointF at = e->position();
    QTimer::singleShot(0, mw, [m = mw, file, v = id, at] { m->dropPrefab(file, v, at); });
}

void Viewport::paintGL() {
    labels.clear();
    bonk_view_paint(id, float(width()), float(height()), float(devicePixelRatioF()), &Viewport::textCb, this);
    QPainter p(this);
    paintOverlay(p);
}

/// Everything Qt draws over the GL picture: labels, flashes, the hold hint.
void Viewport::paintOverlay(QPainter &p) {
    p.setRenderHint(QPainter::TextAntialiasing);
    QFont f = uiPt(font(), 9.0);
    p.setFont(f);
    QFontMetrics fm(f);
    bool light = mw->prefs.lightBg();
    QColor strong = light ? QColor(0, 0, 0) : QColor(255, 255, 255);
    QColor soft = light ? QColor(60, 60, 60) : QColor(200, 200, 200);
    QColor shadow = light ? QColor(255, 255, 255, 160) : QColor(0, 0, 0, 200);
    // View name, top-left like Hammer. Highlight the focused view.
    p.setPen(hasFocus() ? strong : soft);
    p.drawText(6, 4 + fm.ascent(), QString::fromLatin1(kViewNames[id]));
    for (const Label &l : labels) {
        int w = fm.horizontalAdvance(l.s);
        float x = l.align == 1 ? l.x - w / 2.0f : (l.align == 2 ? l.x - w : l.x);
        p.setPen(shadow);
        p.drawText(QPointF(x + 1, l.y + 1), l.s);
        p.setPen(l.c);
        p.drawText(QPointF(x, l.y), l.s);
    }
    // the held cursor's stand-in (MainWindow::syncPin hides the real one)
    if (mw->pinView == id) {
        const QCursor c = cursor();
        const QPixmap pm = c.pixmap();
        if (!pm.isNull()) {
            const QSizeF sz = pm.deviceIndependentSize();
            p.drawPixmap(QRectF(QPointF(mw->pinLocal - c.hotSpot()), sz), pm, QRectF(pm.rect()));
        } else {
            p.save();
            p.setRenderHint(QPainter::Antialiasing);
            p.translate(mw->pinLocal - QPoint(1, 1));
            p.setPen(QPen(Qt::black, 1.2));
            p.setBrush(Qt::white);
            p.drawPolygon(QPolygonF({QPointF(1, 1), QPointF(1, 17), QPointF(5.5, 13), QPointF(8.5, 19.5), QPointF(11, 18.5), QPointF(8, 12), QPointF(13.5, 12)}));
            p.restore();
        }
    }
    // big outlined label in the top-right corner (Alt+wheel grid size, "Project saved!")
    auto cornerLabel = [&](const QString &t, double alpha) {
        QFont gf = font();
        gf.setBold(true);
        gf = uiPt(gf, gCompact ? 13 : 16);
        p.setFont(gf);
        QFontMetrics gm(gf);
        QRect r(width() - gm.horizontalAdvance(t) - 26, 8, gm.horizontalAdvance(t) + 16, gm.height() + 8);
        QColor sh = shadow, fg = strong;
        sh.setAlphaF(sh.alphaF() * alpha);
        fg.setAlphaF(alpha);
        p.setPen(sh);
        for (QPoint o : {QPoint(1, 1), QPoint(-1, 1), QPoint(1, -1), QPoint(-1, -1), QPoint(2, 2)}) p.drawText(r.translated(o), Qt::AlignCenter, t);
        p.setPen(fg);
        p.drawText(r, Qt::AlignCenter, t);
        p.setFont(f);
    };
    if (gridFlash.isValid() && gridFlash.elapsed() < 900)
        cornerLabel(QStringLiteral("Grid %1").arg(double(bonk_grid())), 1.0); // no dimming: just the label
    // Saved: a dark tint blinks over every view and fades out
    if (mw->saveFlash.isValid() && mw->saveFlash.elapsed() < 1400) {
        const double t = mw->saveFlash.elapsed() / 1400.0;
        const double tint = t < 0.12 ? t / 0.12 : 1.0 - (t - 0.12) / 0.88;
        p.fillRect(rect(), QColor(0, 0, 0, int(110 * std::clamp(tint, 0.0, 1.0))));
        if (id == 0) cornerLabel(QStringLiteral("Project saved!"), std::clamp(1.0 - std::max(0.0, t - 0.6) / 0.4, 0.0, 1.0));
    }
    // Mouse 4 / 5 switched tools: the tool's icon by the cursor, fading out
    if (toolFlash.isValid() && toolFlash.elapsed() < 700) {
        const double t = toolFlash.elapsed() / 700.0;
        QString ic = toolIconPath(toolFlashIcon);
        if (!ic.isEmpty()) {
            const int sz = 30;
            QRectF r(toolFlashAt.x() + 14, toolFlashAt.y() - sz - 6 - 10 * t, sz, sz);
            p.setOpacity(1.0 - t);
            p.setPen(Qt::NoPen);
            p.setBrush(palette().color(QPalette::Highlight));
            p.setRenderHint(QPainter::Antialiasing);
            p.drawRoundedRect(r.adjusted(-4, -4, 4, 4), 6, 6);
            p.drawPixmap(r.toRect(), QIcon(ic).pixmap(QSize(sz, sz), devicePixelRatioF()));
            p.setOpacity(1.0);
        }
    }
    // What the held key is doing: bottom-left of this view, with a slim bar along the bottom
    {
        int hint[2] = {-1, 0};
        const QString h = QString::fromUtf8(bonk_hold_hint(hint));
        if (hint[0] == id && !h.isEmpty()) {
            static const QColor cols[6] = {QColor(), QColor(70, 140, 230), QColor(80, 180, 110), QColor(220, 140, 50), QColor(200, 90, 200), QColor(130, 130, 150)};
            const QColor accent = cols[std::clamp(hint[1], 0, 5)];
            QFont hf = font();
            hf = uiPt(hf, gCompact ? 8.5 : 9.5);
            p.setFont(hf);
            QFontMetrics hm(hf);
            const int bar = 3, pad = 6;
            QString text = hm.elidedText(h, Qt::ElideRight, width() - 24);
            QRect r(8, height() - bar - hm.height() - 2 * pad - 6, hm.horizontalAdvance(text) + 2 * pad, hm.height() + 2 * pad);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0, 0, 0, 170));
            p.drawRoundedRect(r, 5, 5);
            p.fillRect(QRect(0, height() - bar, width(), bar), accent);
            p.setPen(Qt::white);
            p.drawText(r, Qt::AlignCenter, text);
            p.setFont(f);
            p.setBrush(Qt::NoBrush); // or the focus frame below fills the whole view with it
        }
    }
    if (id == 0 && bonk_editing_collision()) {
        // editing the physics hull: say so, loudly
        QFont bf = font();
        bf.setBold(true);
        bf = uiPt(bf, gCompact ? 8.5 : 9.5);
        p.setFont(bf);
        const int bh = QFontMetrics(bf).height() + 8;
        p.fillRect(QRect(0, 0, width(), bh), QColor(242, 140, 40, 225));
        p.setPen(QColor(40, 20, 0));
        p.drawText(QRect(8, 0, width() - 16, bh), Qt::AlignVCenter | Qt::AlignHCenter,
                   QStringLiteral("You are editing the collision model"));
        p.setFont(f);
    }
    if (hasFocus()) {
        p.setPen(light ? QColor(70, 70, 140) : QColor(90, 90, 120));
        p.setBrush(Qt::NoBrush);
        p.drawRect(0, 0, width() - 1, height() - 1);
    }
}

void Viewport::mousePressEvent(QMouseEvent *e) {
    if (!mw->captured) setFocus(Qt::MouseFocusReason);
    if (e->button() == Qt::BackButton || e->button() == Qt::ForwardButton) {
        mw->quickTool(this, e->button() == Qt::ForwardButton, e->position());
        e->accept();
        return;
    }
    QPointF p = mw->pinView == id ? mw->pinVirt : e->position();
    mw->handle(bonk_mouse(id, 0, p.x(), p.y(), int(e->button()), modsOf(e->modifiers())), this);
}

void Viewport::mouseReleaseEvent(QMouseEvent *e) {
    if (e->button() == Qt::BackButton || e->button() == Qt::ForwardButton) return;
    QPointF p = mw->pinView == id ? mw->pinVirt : e->position();
    mw->handle(bonk_mouse(id, 1, p.x(), p.y(), int(e->button()), modsOf(e->modifiers())), this);
}

void Viewport::mouseMoveEvent(QMouseEvent *e) {
    if (mw->captured && id == 0) {
        const QPointF d = relDelta(e->position(), center);
        if (d.isNull()) return;
        mw->handle(bonk_mouse_delta(float(d.x()), float(d.y())));
        return;
    }
    if (mw->pinView == id) {
        // Pinned: read the movement, feed the virtual position.
        const QPointF d = relDelta(e->position(), mw->pinLocal);
        if (d.isNull()) return;
        mw->pinVirt += d;
        mw->handle(bonk_mouse(id, 2, float(mw->pinVirt.x()), float(mw->pinVirt.y()), int(e->buttons()), modsOf(e->modifiers())), this);
        return;
    }
    QPointF p = e->position();
    mw->handle(bonk_mouse(id, 2, p.x(), p.y(), int(e->buttons()), modsOf(e->modifiers())), this);
}

void Viewport::wheelEvent(QWheelEvent *e) {
    QPointF p = e->position();
    if (e->modifiers() & Qt::AltModifier) {
        // Alt+wheel: grid size (wheel up = bigger). Qt turns Alt+wheel into a
        // sideways scroll, so read whichever axis moved.
        int d = e->angleDelta().y() ? e->angleDelta().y() : e->angleDelta().x();
        wheelAcc += d;
        while (std::abs(wheelAcc) >= 120) {
            const bool up = wheelAcc > 0;
            wheelAcc += up ? -120 : 120;
            mw->handle(bonk_command(up ? CMD_GRID_LARGER : CMD_GRID_SMALLER), this);
        }
        gridFlash.start();
        update();
        QTimer::singleShot(950, this, [this] { update(); });
        e->accept();
        return;
    }
    float delta = e->angleDelta().y() / 120.0f;
    if (delta != 0.0f) mw->handle(bonk_wheel(id, p.x(), p.y(), delta), this);
    e->accept();
}

void Viewport::keyPressEvent(QKeyEvent *e) {
    // Shift+Z: 3D view fills the area; F4: 3D view full screen (any view)
    if (!e->isAutoRepeat() && !mw->captured && ((e->key() == Qt::Key_Z && e->modifiers() == Qt::ShiftModifier) || e->key() == Qt::Key_F4)
        && !(e->modifiers() & (Qt::ControlModifier | Qt::AltModifier))) {
        if (e->key() == Qt::Key_F4) mw->toggleFull3d();
        else mw->toggleExpand3d();
        e->accept();
        return;
    }
    // Shift+A in a 2D view: Axis Lock on / off (in the 3D view Shift+A flies)
    if (id != 0 && e->key() == Qt::Key_A && !e->isAutoRepeat() && (e->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::ShiftModifier)) == Qt::ShiftModifier
        && !mw->captured && mw->prefs.advanced) {
        mw->command(CMD_TOGGLE_AXIS_LOCK);
        int o[4] = {0, 1, 1, 0};
        bonk_selection_options(o);
        mw->statusBar()->showMessage(o[2] ? QStringLiteral("Axis Lock on (Shift+A)") : QStringLiteral("Axis Lock off (Shift+A)"), 3000);
        e->accept();
        return;
    }
    // Auto-repeat presses are forwarded (arrow-key nudging repeats while held).
    mw->handle(bonk_key(id, e->key(), 1, modsOf(e->modifiers()), e->isAutoRepeat() ? 1 : 0), this);
    e->accept();
}

void Viewport::keyReleaseEvent(QKeyEvent *e) {
    if (e->isAutoRepeat()) { e->accept(); return; }
    mw->handle(bonk_key(id, e->key(), 0, modsOf(e->modifiers()), 0), this);
    e->accept();
}

void Viewport::focusOutEvent(QFocusEvent *e) {
    if (!mw->captured) mw->handle(bonk_focus_lost(id));
    update();
    QOpenGLWidget::focusOutEvent(e);
}

void Viewport::enterEvent(QEnterEvent *e) {
    // Hammer-style: the view under the mouse takes keyboard focus.
    if (!mw->captured && QApplication::activeWindow() == mw) {
        setFocus(Qt::MouseFocusReason);
        for (Viewport *v : mw->views) v->update();
    }
    QOpenGLWidget::enterEvent(e);
}

MainWindow::MainWindow() {
    resize(1400, 900);
    prefs.load();
    prefs.apply();

    for (int i = 0; i < 4; ++i) views[i] = new Viewport(i, this);

    // Hammer layout: camera | top / front | side
    auto *topRow = rowTop = new QSplitter(Qt::Horizontal);
    topRow->addWidget(views[0]);
    topRow->addWidget(views[1]);
    auto *bottomRow = rowBottom = new QSplitter(Qt::Horizontal);
    bottomRow->addWidget(views[2]);
    bottomRow->addWidget(views[3]);
    auto *cols = new QSplitter(Qt::Vertical);
    cols->addWidget(topRow);
    cols->addWidget(bottomRow);
    for (QSplitter *s : {topRow, bottomRow, cols}) {
        s->setHandleWidth(3);
        s->setChildrenCollapsible(false);
    }
    // Keep the two rows' columns aligned, like Hammer's linked splitters.
    QObject::connect(topRow, &QSplitter::splitterMoved, bottomRow, [topRow, bottomRow] { bottomRow->setSizes(topRow->sizes()); });
    QObject::connect(bottomRow, &QSplitter::splitterMoved, topRow, [topRow, bottomRow] { topRow->setSizes(bottomRow->sizes()); });
    setCentralWidget(cols);

    // Panels are docks: drag a title bar to another edge, stack them as tabs,
    // or float them. Window → Reset Layout puts them back.
    panel = new ToolPanel([this](int c) { command(c); }, [this] { paintTool(); }, prefs.toolLayout);
    panel->repaint = [this](unsigned f) { handle(f); };
    panel->layoutChosen = [this](int m) {
        prefs.toolLayout = m;
        QSettings().setValue("tools/layout", m);
        syncTool();
    };
    layers = new LayersPane;
    layers->changed = [this](unsigned f) { handle(f | F_R3D | F_R2D); };
    layers->toggleCollisionLook = [this] { command(CMD_TOGGLE_COLLISION_SOLID); };
    layers->newCollision = [this] { newCollisionLayer(); };
    picker = new TexturePicker(&library);
    picker->changed = [this](unsigned f) { handle(f | F_R3D | F_R2D); };
    picker->importReq = [this] { importTextures(); };
    picker->animReq = [this] { importAnimation(); };
    picker->dropped = [this](const QStringList &paths, const QString &g) { importPaths(paths, g, g.isEmpty()); };
    picker->switchToFace = [this] { command(CMD_TOOL_FACE); };
    picker->convertReq = [this](const QStringList &keys) { convertTextures(keys); };
    picker->otherModelKeys = [this] { return otherModelKeys(); };
    picker->propertiesReq = [this](const QString &key) { materialProperties(key); };
    picker->fileReq = [this](const QString &op, const QStringList &keys, const QString &arg) { textureFileOp(op, keys, arg); };
    picker->tcReq = [this](const QString &op) { tcTextures(op); };
    {
        // faces can come to use a Towns & Cities texture by many roads (a model
        // opened, a paste, a prefab): load the pictures of the ones in use
        auto *t = new QTimer(this);
        QObject::connect(t, &QTimer::timeout, this, [this] { loadLinkedInUse(); });
        t->start(700);
    }
    library.stale = [this](const QStringList &keys) { picker->showStale(keys); };
    picker->applyOnClick = prefs.applyOnClick;
    library.changed = [this] {
        picker->rebuild();
        syncTextureAlpha();
        repaintAll();
    };
    library.askResize = prefs.askResize;
    library.oversized = [this](const QStringList &r) { QTimer::singleShot(0, this, [this, r] { offerResize(r); }); };
    auto dock = [this](const QString &title, const char *name, QWidget *w) {
        auto *d = new QDockWidget(title, this);
        d->setObjectName(QString::fromLatin1(name));
        d->setWidget(w);
        d->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
        return d;
    };
    auto *toolScroll = new QWidget;
    {
        // same shade as the panel all the way down, however tall the dock is
        toolScroll->setAutoFillBackground(true);
        QPalette pal = toolScroll->palette();
        pal.setColor(QPalette::Window, pal.color(QPalette::Window).darker(112));
        toolScroll->setPalette(pal);
        auto *tl = new QVBoxLayout(toolScroll);
        tl->setContentsMargins(0, 0, 0, 0);
        tl->addWidget(panel);
        tl->addStretch(1);
    }
    toolsDock = dock(QStringLiteral("Tools"), "tools", toolScroll);
    // the picker scrolls when the dock is shorter than swatches + Face section
    auto *pickerScroll = new QScrollArea;
    pickerScroll->setWidget(picker);
    pickerScroll->setWidgetResizable(true);
    pickerScroll->setFrameShape(QFrame::NoFrame);
    pickerScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    pickerScroll->setMinimumWidth(std::max(gCompact ? 200 : 236, picker->minimumSizeHint().width() + pickerScroll->verticalScrollBar()->sizeHint().width() + 2));
    pickerDock = dock(QStringLiteral("Texture Picker"), "texturePicker", pickerScroll);
    layersDock = dock(QStringLiteral("Layers"), "layers", layers);
    {
        const QByteArray d = rustPath(tcPrefabDir());
        bonk_tc_prefabs_install(d.constData()); // the Towns & Cities windows and doors
    }
    prefabs = new PrefabsPane;
    prefabs->saveRequested = [this] { savePrefab(); };
    prefabs->placeRequested = [this](const PrefabInfo &p, int view, QPointF at) { placePrefab(p, view, at); };
    prefabs->renderThumb = [this](const PrefabInfo &p) { return prefabThumb(p); };
    prefabs->projectRoot = [this] { return projectPrefabDir(project); };
    prefabs->projectName = [this] { return project.name; };
    prefabsDock = dock(QStringLiteral("Prefabs"), "prefabs", prefabs);
    variants = new VariantsPane;
    variants->changed = [this](unsigned f) { handle(f); };
    variants->openPreview = [this] { openPreview(); };
    variantsDock = dock(QStringLiteral("Styles"), "variants", variants);
    budget = new BudgetBar;
    budget->changed = [this](unsigned f) { handle(f); };
    budgetDock = dock(QStringLiteral("Budget"), "budget", budget);
    setDockOptions(QMainWindow::AnimatedDocks | QMainWindow::AllowTabbedDocks | QMainWindow::AllowNestedDocks);
    setCorner(Qt::BottomLeftCorner, Qt::LeftDockWidgetArea);
    setCorner(Qt::BottomRightCorner, Qt::RightDockWidgetArea);
    // Default: Tools alone on the left; Texture Picker and Layers tabbed on
    // the right, the picker in front.
    addDockWidget(Qt::LeftDockWidgetArea, toolsDock);
    addDockWidget(Qt::RightDockWidgetArea, layersDock);
    addDockWidget(Qt::RightDockWidgetArea, pickerDock);
    addDockWidget(Qt::BottomDockWidgetArea, budgetDock); // under the viewports
    addDockWidget(Qt::RightDockWidgetArea, prefabsDock);
    addDockWidget(Qt::RightDockWidgetArea, variantsDock);
    tabifyDockWidget(layersDock, pickerDock);
    tabifyDockWidget(pickerDock, prefabsDock);
    tabifyDockWidget(prefabsDock, variantsDock);
    pickerDock->raise();
    const int sideW = gCompact ? lowOr(150, 124) : 190, rightW = gCompact ? lowOr(220, 190) : 270;
    resizeDocks({toolsDock, pickerDock}, {sideW, rightW}, Qt::Horizontal);
    QObject::connect(prefabsDock, &QDockWidget::visibilityChanged, this, [this](bool vis) {
        if (vis && !prefabsShown) {
            prefabsShown = true; // thumbnails are drawn the first time the tab is seen
            prefabs->refresh();
        }
    });
    for (QDockWidget *d : {toolsDock, pickerDock, layersDock})
        QObject::connect(d, &QDockWidget::visibilityChanged, this, [this, d](bool vis) {
            syncTool();
            if (picker) picker->refresh();
        });

    status = new QLabel;
    statusBar()->addWidget(status, 1);

    auto act = [this](QMenu *m, const QString &text, QKeySequence ks, int c) {
        QAction *a = m->addAction(text);
        if (!ks.isEmpty()) a->setShortcut(ks);
        QObject::connect(a, &QAction::triggered, this, [this, c] { command(c); });
        return a;
    };
    auto fn = [this](QMenu *m, const QString &text, QKeySequence ks, std::function<void()> f) {
        QAction *a = m->addAction(text);
        if (!ks.isEmpty()) a->setShortcut(ks);
        QObject::connect(a, &QAction::triggered, this, [f] { f(); });
        return a;
    };

    QMenu *file = menuBar()->addMenu(QStringLiteral("&File"));
    bonkmode::addMenu(file, this, [this] { return filePath; }); // Mode ▸ Propper / Towns & Cities, then the rest
    fn(file, QStringLiteral("New &Project…"), QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_N), [this] { newProject(); });
    fn(file, QStringLiteral("Open P&roject…"), QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_O), [this] { openProject(); });
    recentMenu = file->addMenu(QStringLiteral("Recent Projects"));
    projectSettingsAct = fn(file, QStringLiteral("Project Se&ttings…"), QKeySequence(), [this] { projectSettings(); });
    closeProjectAct = fn(file, QStringLiteral("&Close Project"), QKeySequence(), [this] { closeProject(); });
    fn(file, QStringLiteral("Start Screen…"), QKeySequence(), [this] { startScreen(); });
    file->addSeparator();
    fn(file, QStringLiteral("&New Model"), QKeySequence::New, [this] { newModel(); });
    fn(file, QStringLiteral("&Open Model…"), QKeySequence::Open, [this] { open(); });
    recentModelsMenu = file->addMenu(QStringLiteral("Recent &Models"));
    fn(file, QStringLiteral("Reopen &Last Model"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_O), [this] { reopenLast(); });
    rebuildRecentModels();
    fn(file, QStringLiteral("&Save"), QKeySequence::Save, [this] { save(); });
    fn(file, QStringLiteral("Save &As…"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S), [this] { saveAs(); });
    fn(file, QStringLiteral("&Piece Properties…"), QKeySequence(Qt::CTRL | Qt::Key_P), [this] { modelProperties(); });
    file->addSeparator();
    importVmfAct = fn(file, QStringLiteral("&Import VMF…"), QKeySequence(Qt::CTRL | Qt::Key_I), [this] { importVmf(); });
    fn(file, QStringLiteral("Import Source &Textures…"), QKeySequence(), [this] { importSourceTextures(); });
    file->addSeparator();
    fn(file, QStringLiteral("&Export to Towns && Cities"), QKeySequence(Qt::Key_F9), [this] { compileModel(); });
    fn(file, QStringLiteral("&Copy to GMod Addons Folder…"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_E), [this] { exportToGMod(false); });
    fn(file, QStringLiteral("Manage &Workshop…"), QKeySequence(), [this] { manageWorkshop(); });
    link.action = file->addAction(QStringLiteral("&Link to Garry's Mod (live)"));
    link.action->setCheckable(true);
    link.action->setToolTip(QStringLiteral("The piece updates in a running Garry's Mod as you edit it (STHC Bonk Link). F8 swaps between Bonk and the game."));
    QObject::connect(link.action, &QAction::toggled, this, [this](bool on) { setLinked(on); });
    fn(file, QStringLiteral("Switch to Garry's Mod"), QKeySequence(Qt::Key_F8), [this] { switchToGame(); });
    link.timer = new QTimer(this);
    QObject::connect(link.timer, &QTimer::timeout, this, [this] { linkTick(); });
    link.badge = new QLabel;
    link.badge->hide();
    statusBar()->addPermanentWidget(link.badge);
    fn(file, QStringLiteral("Start &Garry's Mod"), QKeySequence(), [this] { startGmod(); })
        ->setToolTip(QStringLiteral("Through Steam. Settings can start it after every export."));
    fn(file, QStringLiteral("Open A&ddon Folder"), QKeySequence(), [this] {
        if (project.isOpen()) QDesktopServices::openUrl(QUrl::fromLocalFile(project.addonDir()));
    });
    file->addSeparator();
    fn(file, QStringLiteral("&Quit"), QKeySequence::Quit, [this] { close(); });

    QMenu *edit = menuBar()->addMenu(QStringLiteral("&Edit"));
    act(edit, QStringLiteral("&Undo"), QKeySequence::Undo, CMD_UNDO);
    QAction *redo = act(edit, QStringLiteral("&Redo"), QKeySequence(), CMD_REDO);
    redo->setShortcuts({QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Z), QKeySequence(Qt::CTRL | Qt::Key_Y)});
    edit->addSeparator();
    fn(edit, QStringLiteral("Cu&t"), QKeySequence::Cut, [this] { copySelection(true); });
    fn(edit, QStringLiteral("&Copy"), QKeySequence::Copy, [this] { copySelection(false); });
    fn(edit, QStringLiteral("&Paste"), QKeySequence::Paste, [this] { pasteClipboard(false); })
        ->setToolTip(QStringLiteral("Paste in the same spot it was copied from (works across models and projects)"));
    fn(edit, QStringLiteral("Paste Under the &Mouse"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_V), [this] { pasteClipboard(true); });
    savePrefabAct = fn(edit, QStringLiteral("Save Selection as Pre&fab…"), QKeySequence(), [this] { savePrefab(); });
    act(edit, QStringLiteral("&Delete"), QKeySequence::Delete, CMD_DELETE);
    act(edit, QStringLiteral("Select &All"), QKeySequence::SelectAll, CMD_SELECT_ALL);
    edit->addSeparator();
    act(edit, QStringLiteral("&Quantize to Grid (straightens rotation to 45°)"), QKeySequence(Qt::ALT | Qt::Key_Q), CMD_QUANTIZE);
    edit->addSeparator();
    act(edit, QStringLiteral("&Group"), QKeySequence(Qt::CTRL | Qt::Key_G), CMD_GROUP);
    act(edit, QStringLiteral("U&ngroup"), QKeySequence(Qt::CTRL | Qt::Key_U), CMD_UNGROUP);
    edit->addSeparator();
    act(edit, QStringLiteral("&Join Brushes"), QKeySequence(Qt::Key_J), CMD_JOIN)
        ->setToolTip(QStringLiteral("One convex brush from the selection (hull, or exact only: Settings → Editing)"));
    act(edit, QStringLiteral("Join Brushes (&Hull)"), QKeySequence(), CMD_JOIN_HULL);
    act(edit, QStringLiteral("Join Brushes (E&xact Only)"), QKeySequence(), CMD_JOIN_EXACT);
    ignoreGroupsAct = act(edit, QStringLiteral("&Ignore Groups"), QKeySequence(Qt::Key_I), CMD_IGNORE_GROUPS);
    ignoreGroupsAct->setShortcuts({QKeySequence(Qt::Key_I), QKeySequence(Qt::CTRL | Qt::Key_W)});
    act(edit, QStringLiteral("&Box Select (again: instant / select + Enter)"), QKeySequence(Qt::SHIFT | Qt::Key_B), CMD_TOGGLE_SEL_BOX_MODE);
    ignoreGroupsAct->setCheckable(true);
    edit->addSeparator();
    act(edit, QStringLiteral("&Deselect (D in a 2D view)"), QKeySequence(Qt::CTRL | Qt::Key_D), CMD_DESELECT);
    // single keys are handled by the views (they need to know which view the mouse is in)
    act(edit, QStringLiteral("&Hide Selection / Show Hidden\tH"), QKeySequence(), CMD_HIDE_TOGGLE);
    act(edit, QStringLiteral("&Mirror Horizontally\t,"), QKeySequence(), CMD_MIRROR_H);
    act(edit, QStringLiteral("Mirror &Vertically\t."), QKeySequence(), CMD_MIRROR_V);
    edit->addSeparator();
    fn(edit, QStringLiteral("Set &Layer Name…"), QKeySequence(Qt::Key_F2), [this] { if (layers) layers->renameCurrent(); });
    fn(edit, QStringLiteral("&Tidy Nested Groups"), QKeySequence(), [this] {
        const int n = bonk_tidy_groups();
        handle(F_R3D | F_R2D);
        statusBar()->showMessage(n ? QStringLiteral("Removed %1 group%2 that only wrapped another group (Ctrl+Z undoes it)").arg(n).arg(n == 1 ? QString() : QStringLiteral("s"))
                                   : QStringLiteral("No wrapper groups to remove."), 6000);
    })->setToolTip(QStringLiteral("Dissolve groups that hold nothing but one other group (common in Hammer maps)"));

    QMenu *view = menuBar()->addMenu(QStringLiteral("&View"));
    act(view, QStringLiteral("Smaller Grid"), QKeySequence(Qt::Key_BracketLeft), CMD_GRID_SMALLER);
    act(view, QStringLiteral("Larger Grid"), QKeySequence(Qt::Key_BracketRight), CMD_GRID_LARGER);
    view->addSeparator();
    act(view, QStringLiteral("Center 2D Views on Selection"), QKeySequence(Qt::CTRL | Qt::Key_E), CMD_CENTER_2D);
    view->addSeparator();
    showMannequins = act(view, QStringLiteral("Show &Measurement Buddies"), QKeySequence(), CMD_TOGGLE_MANNEQUINS);
    showMannequins->setCheckable(true);
    showTcGrid = act(view, QStringLiteral("Show Towns && Cities &Grid"), QKeySequence(), CMD_TOGGLE_TC_GRID);
    showTcGrid->setCheckable(true);
    nodraw2dAct = fn(view, QStringLiteral("Show &Nodraw in 2D Views"), QKeySequence(), [this] {
        prefs.nd2d = !prefs.nd2d;
        QSettings().setValue("nodraw/show2d", prefs.nd2d);
        prefs.apply();
        syncTool();
        repaintAll();
    });
    nodraw2dAct->setCheckable(true);
    edges3dAct = fn(view, QStringLiteral("Show &Edges in 3D"), QKeySequence(), [this] {
        bonk_set_show_edges(!bonk_show_edges());
        QSettings().setValue("view/edges3d", bool(bonk_show_edges()));
        syncTool();
        repaintAll();
    });
    edges3dAct->setCheckable(true);
    bonk_set_show_edges(QSettings().value("view/edges3d", true).toBool());
    QMenu *look = view->addMenu(QStringLiteral("&Collision Look"));
    lookMenuAct = look->menuAction();
    auto *lookGroup = new QActionGroup(this);
    lookGhost = fn(look, QStringLiteral("&Ghosted (orange glass)"), QKeySequence(), [this] { if (prefs.collisionSolid) command(CMD_TOGGLE_COLLISION_SOLID); });
    lookSolid = fn(look, QStringLiteral("&Solid (each piece its own color)"), QKeySequence(), [this] { if (!prefs.collisionSolid) command(CMD_TOGGLE_COLLISION_SOLID); });
    for (QAction *a : {lookGhost, lookSolid}) {
        a->setCheckable(true);
        lookGroup->addAction(a);
    }
    view->addSeparator();
    {
        // 3D field of view: [75 ▲▼], up to 120 unless unlocked
        auto *w = new QWidget;
        auto *h = new QHBoxLayout(w);
        h->setContentsMargins(28, 2, 8, 2);
        h->addWidget(new QLabel(QStringLiteral("3D field of view")));
        fovSpin = new QSpinBox;
        fovSpin->setRange(30, prefs.fovUnlocked ? 170 : 120);
        fovSpin->setSuffix(QStringLiteral("°"));
        fovSpin->setValue(prefs.fov);
        fovSpin->setToolTip(QStringLiteral("How wide the 3D view sees (Hammer uses 75–90). Up to 120 unless unlocked below."));
        h->addWidget(fovSpin);
        auto *wa = new QWidgetAction(this);
        wa->setDefaultWidget(w);
        view->addAction(wa);
        QObject::connect(fovSpin, &QSpinBox::valueChanged, this, [this](int val) {
            prefs.fov = val;
            QSettings().setValue("view/fov", val);
            bonk_set_fov(float(val));
            views[0]->update();
        });
        QAction *unlock = fn(view, QStringLiteral("Unlock Field of View Above 120°"), QKeySequence(), [this] {
            prefs.fovUnlocked = !prefs.fovUnlocked;
            QSettings().setValue("view/fovUnlocked", prefs.fovUnlocked);
            fovSpin->setMaximum(prefs.fovUnlocked ? 170 : 120); // locking again pulls it back to 120
        });
        unlock->setCheckable(true);
        unlock->setChecked(prefs.fovUnlocked);
        fn(view, QStringLiteral("Reset Field of View"), QKeySequence(), [this] { fovSpin->setValue(75); });
        view->addSeparator();
        fn(view, QStringLiteral("&Model Preview…"), QKeySequence(Qt::Key_F7), [this] { openPreview(); });
        // also on the window itself, so they work with the menu bar hidden (F4)
        addAction(fn(view, QStringLiteral("E&xpand 3D View"), QKeySequence(Qt::SHIFT | Qt::Key_Z), [this] { toggleExpand3d(); }));
        addAction(fn(view, QStringLiteral("3D View &Full Screen"), QKeySequence(Qt::Key_F4), [this] { toggleFull3d(); }));
    }

    QMenu *tools = menuBar()->addMenu(QStringLiteral("&Tools"));
    toolSelect = act(tools, QStringLiteral("&Selection Tool"), QKeySequence(), CMD_TOOL_SELECT);
    toolBlock = act(tools, QStringLiteral("&Block Tool"), QKeySequence(), CMD_TOOL_BLOCK);
    toolVertex = act(tools, QStringLiteral("&Vertex Tool"), QKeySequence(), CMD_TOOL_VERTEX);
    toolBisect = act(tools, QStringLiteral("B&isect Tool"), QKeySequence(), CMD_TOOL_BISECT);
    tools->addSeparator();
    toolMannequin = act(tools, QStringLiteral("Place Scale &Mannequin"), QKeySequence(), CMD_TOOL_MANNEQUIN);
    act(tools, QStringLiteral("Place &Car (HL2 jeep size)"), QKeySequence(), CMD_TOOL_CAR);
    act(tools, QStringLiteral("Draw Reference &Walls (Towns && Cities)"), QKeySequence(), CMD_TOOL_WALL);
    tools->addSeparator();
    toolOrigin = act(tools, QStringLiteral("&Origin Tool"), QKeySequence(), CMD_TOOL_ORIGIN);
    toolFace = fn(tools, QStringLiteral("&Paint Tool (with the Texture Picker)"), QKeySequence(), [this] { paintTool(); });
    act(tools, QStringLiteral("Origin to Selection &Bottom-Center"), QKeySequence(), CMD_ORIGIN_TO_SEL_BOTTOM);
    act(tools, QStringLiteral("Origin to Selection Ce&ntre"), QKeySequence(), CMD_ORIGIN_TO_SEL_CENTER);
    tools->addSeparator();
    act(tools, QStringLiteral("&Create Block"), QKeySequence(), CMD_CREATE_BLOCK);
    act(tools, QStringLiteral("&Apply Bisect Cut"), QKeySequence(), CMD_BISECT_APPLY);
    tools->addSeparator();
    fn(tools, QStringLiteral("New Collision &Layer…"), QKeySequence(), [this] { newCollisionLayer(); });
    tools->addSeparator();
    fn(tools, QStringLiteral("Find &Overlapping Brushes…"), QKeySequence(), [this] { findOverlaps(); })
        ->setIcon(QIcon(toolIconPath(QStringLiteral("overlap"))));
    fn(tools, QStringLiteral("Find Missing &Textures…"), QKeySequence(), [this] { findMissingTextures(true); });
    tools->addSeparator();
    auto *group = new QActionGroup(this);
    for (QAction *a : {toolSelect, toolBlock, toolVertex, toolBisect, toolMannequin, toolOrigin, toolFace}) {
        a->setCheckable(true);
        group->addAction(a);
    }
    applyToolKeys();

    QMenu *window = menuBar()->addMenu(QStringLiteral("&Window"));
    for (QDockWidget *d : {toolsDock, pickerDock, layersDock, prefabsDock, variantsDock, budgetDock}) window->addAction(d->toggleViewAction());
    window->addSeparator();
    fn(window, QStringLiteral("&Reset Layout"), QKeySequence(), [this] {
        restoreState(defaultLayout, kLayoutVersion);
        for (QDockWidget *d : {toolsDock, pickerDock, layersDock, prefabsDock, variantsDock, budgetDock}) d->show();
        pickerDock->raise();
        resizeDocks({toolsDock, pickerDock}, {gCompact ? lowOr(150, 124) : 190, gCompact ? lowOr(220, 190) : 270}, Qt::Horizontal);
    });

    QMenu *settings = menuBar()->addMenu(QStringLiteral("&Settings"));
    fn(settings, QStringLiteral("&Configure Bonk!…"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Comma), [this] { configure(); });

    QMenu *help = menuBar()->addMenu(QStringLiteral("&Help"));
    fn(help, QStringLiteral("Bonk! &Guide"), QKeySequence(Qt::Key_F1), [this] { openGuide(contextPage()); });
    fn(help, QStringLiteral("&Cheat Sheet"), QKeySequence(), [this] { openGuide(QStringLiteral("cheat")); });
    help->addSeparator();
    fn(help, QStringLiteral("&About Bonk!"), QKeySequence(), [this] { AboutDialog(this).exec(); });

    // Restore the Bisect mode if the user asked for it to be remembered.
    if (prefs.rememberBisect)
        bonk_command(prefs.bisectMode == 2 ? CMD_BISECT_MODE_DELETE_LARGER : prefs.bisectMode == 1 ? CMD_BISECT_MODE_DELETE : CMD_BISECT_MODE_SPLIT);

    // Camera fly timer
    clock.start();
    QObject::connect(&timer, &QTimer::timeout, this, [this] {
        float dt = clock.restart() / 1000.0f;
        unsigned f = bonk_tick(dt);
        if (f) handle(f);
        if (saveFlash.isValid() && saveFlash.elapsed() < 1500) repaintAll();
    });
    timer.start(8);

    // Remember the default layout for Reset Layout, then restore the user's.
    defaultLayout = saveState(kLayoutVersion);
    {
        QSettings st;
        restoreGeometry(st.value("window/geometry").toByteArray());
        const bool restored = restoreState(st.value("window/layout").toByteArray(), kLayoutVersion);
        // layouts saved before the Prefabs tab existed: put it beside Layers
        if (restored && !st.value("window/prefabsPlaced", false).toBool()) {
            tabifyDockWidget(layersDock, prefabsDock);
            prefabsDock->show();
            pickerDock->raise();
        }
        st.setValue("window/prefabsPlaced", true);
        if (restored && !st.value("window/variantsPlaced", false).toBool()) { // and the Variants tab beside it
            tabifyDockWidget(prefabsDock, variantsDock);
            variantsDock->show();
            pickerDock->raise();
        }
        st.setValue("window/variantsPlaced", true);
    }
    rebuildRecentMenu();
    library.setProject(&project);

    syncTool();
    status->setText(QString::fromUtf8(bonk_status()));
    updateTitle();
}

// ------------------------------------------------------------------ Towns & Cities look


/// The whole app in Towns & Cities' colours, the same on Linux and Windows:
/// Fusion draws every widget itself, so the desktop theme doesn't leak in.
void applyTcTheme(QApplication &app) {
    QPalette p;
    p.setColor(QPalette::Window, tc::Panel);
    p.setColor(QPalette::WindowText, tc::Text);
    p.setColor(QPalette::Base, tc::Field);
    p.setColor(QPalette::AlternateBase, tc::Base);
    p.setColor(QPalette::Text, tc::Text);
    p.setColor(QPalette::PlaceholderText, tc::Dim);
    p.setColor(QPalette::Button, tc::Button);
    p.setColor(QPalette::ButtonText, tc::Text);
    p.setColor(QPalette::BrightText, Qt::white);
    p.setColor(QPalette::Highlight, tc::Amber);
    p.setColor(QPalette::HighlightedText, tc::AmberInk);
    p.setColor(QPalette::Link, tc::Mint);
    p.setColor(QPalette::LinkVisited, tc::Mint);
    p.setColor(QPalette::ToolTipBase, tc::Base);
    p.setColor(QPalette::ToolTipText, tc::Text);
    p.setColor(QPalette::Light, tc::Hover);
    p.setColor(QPalette::Midlight, tc::Edge);
    p.setColor(QPalette::Mid, tc::Edge);
    p.setColor(QPalette::Dark, tc::Base);
    p.setColor(QPalette::Shadow, QColor(10, 15, 18));
    for (auto r : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        p.setColor(QPalette::Disabled, r, QColor(tc::Dim.red(), tc::Dim.green(), tc::Dim.blue(), 120));
    p.setColor(QPalette::Disabled, QPalette::Button, tc::Disabled);
    p.setColor(QPalette::Disabled, QPalette::Highlight, tc::Edge);
    app.setPalette(p);
    auto hex = [](const QColor &c) { return c.name(); };
    // the few pictures a style sheet needs (arrows, the check mark), written once per run
    const QString art = QDir::tempPath() + QStringLiteral("/bonk-tc-theme");
    QDir().mkpath(art);
    auto svg = [&](const QString &name, const QString &body) {
        QFile f(art + QLatin1Char('/') + name + QStringLiteral(".svg"));
        if (f.open(QIODevice::WriteOnly))
            f.write(QStringLiteral("<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 12 12' width='12' height='12'>%1</svg>").arg(body).toUtf8());
    };
    svg(QStringLiteral("down"), QStringLiteral("<path d='M2.5 4.5 L6 8 L9.5 4.5' fill='none' stroke='%1' stroke-width='1.8' stroke-linecap='round' stroke-linejoin='round'/>").arg(hex(tc::Text)));
    svg(QStringLiteral("up"), QStringLiteral("<path d='M2.5 7.5 L6 4 L9.5 7.5' fill='none' stroke='%1' stroke-width='1.8' stroke-linecap='round' stroke-linejoin='round'/>").arg(hex(tc::Text)));
    svg(QStringLiteral("check"), QStringLiteral("<path d='M2.5 6.2 L5 8.6 L9.6 3.4' fill='none' stroke='%1' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'/>").arg(hex(tc::AmberInk)));
    svg(QStringLiteral("dot"), QStringLiteral("<circle cx='6' cy='6' r='2.8' fill='%1'/>").arg(hex(tc::AmberInk)));
    QString css = QStringLiteral(R"(
QToolTip { background: %1; color: %2; border: 1px solid %3; border-radius: 6px; padding: 5px 7px; }
QPushButton { background: %4; color: %2; border: 1px solid %3; border-radius: 6px; padding: 5px 14px; min-height: 18px; }
QPushButton:hover { background: %5; }
QPushButton:pressed, QPushButton:checked { background: %6; color: %7; border-color: %6; }
QPushButton:default { border: 2px solid %6; }
QPushButton:disabled { background: %8; color: %9; border-color: %8; }
QToolButton { border-radius: 6px; padding: 3px; }
QToolButton:hover { background: %5; }
QToolButton:checked { background: %6; color: %7; }
QLineEdit, QPlainTextEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox {
    background: %10; color: %2; border: 1px solid %3; border-radius: 6px; padding: 4px 7px;
    selection-background-color: %6; selection-color: %7; }
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border: 1px solid %6; }
QComboBox { background: %4; padding-right: 22px; }
QComboBox:hover { background: %5; }
QComboBox::drop-down { border: none; width: 22px; }
QComboBox::down-arrow { image: url(ART/down.svg); width: 12px; height: 12px; }
QSpinBox::up-button, QDoubleSpinBox::up-button, QSpinBox::down-button, QDoubleSpinBox::down-button { border: none; width: 18px; background: transparent; }
QSpinBox::up-arrow, QDoubleSpinBox::up-arrow { image: url(ART/up.svg); width: 10px; height: 10px; }
QSpinBox::down-arrow, QDoubleSpinBox::down-arrow { image: url(ART/down.svg); width: 10px; height: 10px; }
QSpinBox, QDoubleSpinBox { padding-right: 20px; }
QComboBox QAbstractItemView { background: %1; border: 1px solid %3; selection-background-color: %6; selection-color: %7; outline: 0; }
QCheckBox::indicator, QRadioButton::indicator { width: 15px; height: 15px; border: 1px solid %3; background: %10; }
QCheckBox::indicator { border-radius: 4px; }
QRadioButton::indicator { border-radius: 8px; }
QCheckBox::indicator:checked { background: %6; border-color: %6; image: url(ART/check.svg); }
QRadioButton::indicator:checked { background: %6; border-color: %6; image: url(ART/dot.svg); }
QCheckBox::indicator:hover, QRadioButton::indicator:hover { border-color: %6; }
QMenuBar { background: %1; color: %2; }
QMenuBar::item { padding: 4px 9px; background: transparent; border-radius: 5px; }
QMenuBar::item:selected { background: %5; }
QMenu { background: %1; color: %2; border: 1px solid %3; border-radius: 8px; padding: 5px; }
QMenu::item { padding: 5px 22px 5px 22px; border-radius: 5px; }
QMenu::item:selected { background: %6; color: %7; }
QMenu::item:disabled { color: %9; }
QMenu::separator { height: 1px; background: %3; margin: 4px 8px; }
QTabWidget::pane { border: 1px solid %3; border-radius: 8px; top: -1px; background: %11; }
QTabBar::tab { background: %1; color: %9; padding: 6px 14px; border: 1px solid %3; border-bottom: none;
    border-top-left-radius: 8px; border-top-right-radius: 8px; margin-right: 2px; }
QTabBar::tab:hover { background: %5; color: %2; }
QTabBar::tab:selected { background: %11; color: %2; border-top: 2px solid %6; }
QDockWidget { color: %2; titlebar-close-icon: none; }
QDockWidget::title { background: %1; padding: 5px 8px; text-align: left; }
QGroupBox { border: 1px solid %3; border-radius: 8px; margin-top: 12px; padding-top: 6px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: %6; }
QScrollBar:vertical { background: transparent; width: 11px; margin: 2px; }
QScrollBar:horizontal { background: transparent; height: 11px; margin: 2px; }
QScrollBar::handle { background: %4; border-radius: 4px; min-height: 24px; min-width: 24px; }
QScrollBar::handle:hover { background: %5; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
QSlider::groove:horizontal { height: 5px; background: %10; border-radius: 2px; }
QSlider::sub-page:horizontal { background: %6; border-radius: 2px; }
QSlider::handle:horizontal { background: %2; width: 14px; height: 14px; margin: -5px 0; border-radius: 7px; }
QProgressBar { background: %10; border: 1px solid %3; border-radius: 6px; text-align: center; color: %2; }
QProgressBar::chunk { background: %6; border-radius: 5px; }
QListView, QTreeView, QTableView, QListWidget, QTreeWidget, QTableWidget {
    background: %10; alternate-background-color: %1; border: 1px solid %3; border-radius: 8px;
    selection-background-color: %6; selection-color: %7; outline: 0; }
QHeaderView::section { background: %1; color: %9; border: none; border-bottom: 1px solid %3; padding: 4px 6px; }
QStatusBar { background: %1; color: %9; }
QSplitter::handle { background: %1; }
QMainWindow::separator { background: %1; width: 4px; height: 4px; }
)")
                      .arg(hex(tc::Base), hex(tc::Text), hex(tc::Edge), hex(tc::Button), hex(tc::Hover), hex(tc::Amber), hex(tc::AmberInk),
                           hex(tc::Disabled), hex(tc::Dim))
                      .arg(hex(tc::Field), hex(tc::Panel));
    css.replace(QStringLiteral("ART/"), art + QLatin1Char('/'));
    app.setStyleSheet(css);
}

#ifdef Q_OS_WIN
/// Windows: give every window a dark slate title bar (Windows 11 colours it; 10 gets dark mode).
class TcTitleBars : public QObject {
public:
    bool eventFilter(QObject *o, QEvent *e) override {
        if (e->type() == QEvent::Show) {
            auto *w = qobject_cast<QWidget *>(o);
            if (w && w->isWindow()) {
                const HWND h = reinterpret_cast<HWND>(w->winId());
                const BOOL dark = TRUE;
                DwmSetWindowAttribute(h, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark, sizeof(dark));
                const COLORREF cap = RGB(tc::Base.red(), tc::Base.green(), tc::Base.blue());
                const COLORREF txt = RGB(tc::Text.red(), tc::Text.green(), tc::Text.blue());
                const COLORREF edge = RGB(tc::Amber.red(), tc::Amber.green(), tc::Amber.blue());
                DwmSetWindowAttribute(h, 35 /* DWMWA_CAPTION_COLOR */, &cap, sizeof(cap));
                DwmSetWindowAttribute(h, 36 /* DWMWA_TEXT_COLOR */, &txt, sizeof(txt));
                DwmSetWindowAttribute(h, 34 /* DWMWA_BORDER_COLOR */, &edge, sizeof(edge));
            }
        }
        return false;
    }
};
#endif

class NoAltMenuStyle : public QProxyStyle {
public:
    explicit NoAltMenuStyle(QStyle *base) : QProxyStyle(base) {}
    int styleHint(StyleHint hint, const QStyleOption *opt, const QWidget *w, QStyleHintReturn *ret) const override {
        if (hint == QStyle::SH_MenuBar_AltKeyNavigation) return 0;
        return QProxyStyle::styleHint(hint, opt, w, ret);
    }
};

} // namespace

extern "C" void bonk_crash_report(int signal);
extern "C" const char *bonk_crash_log_path();

namespace {
/// Fatal signals: write the crash log (with a backtrace), then die as usual.
void onFatalSignal(int sig) {
    static volatile sig_atomic_t inside = 0;
    if (!inside) {
        inside = 1;
        bonk_crash_report(sig);
    }
    signal(sig, SIG_DFL);
    raise(sig);
}
} // namespace

// ------------------------------------------------------------------ Spawnlist Creator

/// The app id when running as a Flatpak or an AppImage (their desktop files
/// and icon carry it), "" for a build from source.
static QString packagedId() {
    if (!qEnvironmentVariableIsEmpty("FLATPAK_ID")) return qEnvironmentVariable("FLATPAK_ID");
    if (!qEnvironmentVariableIsEmpty("APPIMAGE")) return QStringLiteral("io.github.ffseestevanli_oss.bonk");
    return QString();
}

/// The standalone Spawnlist Creator: Bonk's Spawnlist Editor on any addon
/// folder (one with models/ and materials/), spawn icons drawn off screen.
/// Its own settings for each addon are kept in ~/.local/share/bonk/spawnlist-creator,
/// so nothing but the finished spawnlist is written into the addon.
static int runSpawnlistCreator(QString arg) {
    QApplication::setApplicationDisplayName(QStringLiteral("Bonk! Spawnlist Creator"));
    QApplication::setDesktopFileName(packagedId().isEmpty() ? QStringLiteral("bonk-spawnlist") : packagedId() + QStringLiteral(".SpawnlistCreator"));
    QSettings st;
    auto hasModels = [](const QString &d) {
        for (const QString &e : QDir(d).entryList(QDir::Dirs | QDir::NoDotAndDotDot))
            if (e.compare(QStringLiteral("models"), Qt::CaseInsensitive) == 0) return true;
        return false;
    };
    const bool dev = qEnvironmentVariableIsSet("BONK_SCREENSHOT");
    const QString title = QStringLiteral("Bonk! Spawnlist Creator");
    auto isFile = [](const QString &a) { return a.endsWith(QStringLiteral(".spnlst"), Qt::CaseInsensitive); };
    auto pickAddon = [&](QString addon) -> QString {
        while (addon.isEmpty() || !hasModels(addon)) {
            if (dev) return QString();
            if (!addon.isEmpty())
                QMessageBox::information(nullptr, title, QStringLiteral("%1 has no models folder. Pick an addon folder: the one with models/ and materials/ in it.")
                                                             .arg(tildePath(addon).toHtmlEscaped()));
            addon = QFileDialog::getExistingDirectory(nullptr, QStringLiteral("Bonk! Spawnlist Creator — choose an addon folder"),
                                                      st.value("creator/lastAddon", QDir::homePath()).toString());
            if (addon.isEmpty()) return QString();
        }
        return QFileInfo(addon).canonicalFilePath();
    };
    // Where Beta 5 and 6 kept an addon's working copy, before spawnlists had folders.
    auto legacyState = [](const QString &addon) {
        const QString name = QFileInfo(addon).fileName();
        return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/bonk/spawnlist-creator/") + spawnSlug(name) +
               QLatin1Char('-') + QString::number(qHash(addon), 16);
    };
    // A new spawnlist for an addon folder: its own folder in Spawnlist/, named
    // (asked, unless `name` is given), with the .spnlst written straight away.
    auto newSpawnlist = [&](const QString &addon, QString name) -> QString {
        const bool asked = name.isEmpty();
        if (asked) name = QFileInfo(addon).fileName();
        for (;;) {
            if (asked && !dev) {
                bool ok = false;
                name = QInputDialog::getText(nullptr, title, QStringLiteral("Name for the new spawnlist (it gets its own folder in %1):").arg(tildePath(spnlstDir())),
                                             QLineEdit::Normal, name, &ok);
                if (!ok || name.trimmed().isEmpty()) return QString();
            }
            const QString f = spnFileFor(name);
            if (!QFileInfo::exists(f)) break;
            QString other;
            readSpnlst(f, &other, nullptr, nullptr);
            if (QFileInfo(other).canonicalFilePath() == addon) return f; // that addon's spawnlist already: open it
            if (!asked || dev) { name += QStringLiteral(" 2"); continue; }
            QMessageBox::information(nullptr, title, QStringLiteral("There's already a spawnlist called %1 (for %2). Pick another name.")
                                                         .arg(spnName(name).toHtmlEscaped(), tildePath(other).toHtmlEscaped()));
        }
        const QString f = spnFileFor(name);
        Spawnlists start;
        Project old;
        old.file = legacyState(addon) + QStringLiteral("/x.bonkpj");
        start.load(old); // work from an earlier version, if there is any
        QString err;
        if (!writeSpnlst(f, addon, start, &err)) {
            if (!dev) QMessageBox::warning(nullptr, title, QStringLiteral("Couldn't create %1: %2").arg(tildePath(f), err));
            return QString();
        }
        return f;
    };
    // nothing given: open a spawnlist, or start one for an addon folder
    if (arg.isEmpty() && !dev) {
        QMessageBox box(QMessageBox::Question, title, QStringLiteral("<b>Bonk! Spawnlist Creator</b>"), QMessageBox::Cancel);
        box.setInformativeText(QStringLiteral("Open a spawnlist you saved, or start a new one for an addon folder (the one with models/ and materials/)."));
        QPushButton *openB = box.addButton(QStringLiteral("Open Spawnlist…"), QMessageBox::AcceptRole);
        QPushButton *newB = box.addButton(QStringLiteral("New for an Addon Folder…"), QMessageBox::AcceptRole);
        box.setDefaultButton(newB);
        box.exec();
        if (box.clickedButton() == openB) {
            QDir().mkpath(spnlstDir());
            arg = QFileDialog::getOpenFileName(nullptr, QStringLiteral("Open Spawnlist"), spnlstDir(), QStringLiteral("Bonk spawnlists (*.spnlst)"));
            if (arg.isEmpty()) return 0;
        } else if (box.clickedButton() == newB) {
            const QString addon = pickAddon(QString());
            if (addon.isEmpty()) return 0;
            st.setValue("creator/lastAddon", addon);
            arg = newSpawnlist(addon, QString());
            if (arg.isEmpty()) return 0;
        } else {
            return 0;
        }
    }
    for (;;) {
    // an addon folder (bonk --spawnlist <folder>): its spawnlist, named after it
    if (!isFile(arg)) {
        const QString addon = pickAddon(arg);
        if (addon.isEmpty()) return dev ? 1 : 0;
        st.setValue("creator/lastAddon", addon);
        arg = newSpawnlist(addon, QFileInfo(addon).fileName());
        if (arg.isEmpty()) return 1;
    }
    // a .spnlst left loose in Spawnlist/ (Beta 6): into its own folder
    if (QFileInfo(arg).absolutePath() == QFileInfo(spnlstDir()).absoluteFilePath()) {
        const QString to = spnFileFor(QFileInfo(arg).completeBaseName());
        if (!QFileInfo::exists(to)) {
            QDir().mkpath(QFileInfo(to).absolutePath());
            if (QFile::rename(arg, to)) arg = to;
        }
    }
    QString addon, file = QFileInfo(arg).absoluteFilePath();
    Spawnlists fromFile;
    {
        QString err;
        if (!readSpnlst(file, &addon, &fromFile, &err)) {
            if (!dev) QMessageBox::warning(nullptr, title, QStringLiteral("Couldn't open %1: %2").arg(tildePath(file), err));
            return 1;
        }
    }
    if (!hasModels(addon)) { // the addon folder moved: find it again
        if (dev) return 1;
        QMessageBox::information(nullptr, title, QStringLiteral("This spawnlist is for %1, which isn't there any more. Pick the addon folder.")
                                                     .arg(tildePath(addon).toHtmlEscaped()));
        addon = pickAddon(QString());
        if (addon.isEmpty()) return 0;
    }
    addon = QFileInfo(addon).canonicalFilePath();
    st.setValue("creator/lastAddon", addon);
    // the working copy sits next to the spawnlist file, in its folder
    Project pj;
    spnProject(pj, file, addon);
    fromFile.save(pj); // the editor opens on the file's spawnlists
    // GL off screen for the spawn icons
    QOffscreenSurface surface;
    surface.setFormat(QSurfaceFormat::defaultFormat());
    surface.create();
    QOpenGLContext ctx;
    ctx.setFormat(QSurfaceFormat::defaultFormat());
    const bool gl = ctx.create() && ctx.makeCurrent(&surface);
    static QOpenGLContext *sCtx = nullptr;
    sCtx = gl ? &ctx : nullptr;
    if (gl) {
        bonk_view_init(0, [](const char *n) -> const void * { return sCtx ? reinterpret_cast<const void *>(sCtx->getProcAddress(n)) : nullptr; });
        ctx.doneCurrent();
    }
    ThumbRenderer render = [&](const QString &src, const ThumbCam &cam, int w, int h) -> QImage {
        if (qEnvironmentVariableIsSet("BONK_SHOT_THUMBS")) { // developer aid: no GL here, thumbnails drawn elsewhere
            QImage img(qEnvironmentVariable("BONK_SHOT_THUMBS") + QLatin1Char('/') + QFileInfo(src).completeBaseName() + QStringLiteral(".png"));
            return img.isNull() ? img : img.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        }
        if (!gl || !ctx.makeCurrent(&surface)) return QImage();
        const double up = std::min(2.0, 1024.0 / std::max(w, h));
        const int sw = std::max(1, int(w * up)), sh = std::max(1, int(h * up));
        QOpenGLFramebufferObjectFormat fmt;
        fmt.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
        QImage out;
        {
            QOpenGLFramebufferObject fbo(sw, sh, fmt);
            if (fbo.isValid() && fbo.bind()) {
                ctx.functions()->glViewport(0, 0, sw, sh);
                ThumbCam c = cam;
                if (c.dist <= 0) c = fitCam(src, c, double(w) / h);
                const QByteArray p = rustPath(src);
                if (bonk_render_thumb(0, p.constData(), float(c.yaw), float(c.pitch), float(std::max(1.0, c.dist)), float(c.tx), float(c.ty), float(c.tz),
                                      float(c.fov), sw, sh) == 0)
                    out = fbo.toImage(true).convertToFormat(QImage::Format_ARGB32);
                fbo.release();
            }
        }
        ctx.doneCurrent();
        return out.isNull() ? out : out.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    };
    SpawnlistDialog d(nullptr, pj, render, [](const QString &) {});
    d.setStandalone(addon);
    d.setFile(file);
    if (dev) {
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_SELECT")) {
            const QStringList a = qEnvironmentVariable("BONK_SPAWNLIST_SELECT").split(QLatin1Char(','));
            d.select(a.value(0).toInt(), a.value(1, QStringLiteral("-1")).toInt());
        }
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_ADDONS")) d.devPickModels();
        if (qEnvironmentVariableIsSet("BONK_SPAWNLIST_BADGEALL")) d.devBadgeAll(qEnvironmentVariable("BONK_SPAWNLIST_BADGEALL"));
        if (qEnvironmentVariableIsSet("BONK_CREATOR_WRITE")) d.devWrite();
        if (qEnvironmentVariableIsSet("BONK_SPNLST_SAVE")) d.saveFile(true);
        d.show();
        for (int i = 0; i < 5; ++i) QApplication::processEvents();
        d.grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".creator.png"));
        return 0;
    }
    d.exec();
    if (d.reopen.isEmpty()) return 0;
    arg = d.reopen; // Open… picked a spawnlist for another addon
    }
}

extern "C" int bonk_qt_run_tc(int *argc, char **argv) {
    bonk_set_tc_mode(1); // the front arrow, the Towns & Cities grid
#ifdef _WIN32
    for (int sig : {SIGSEGV, SIGABRT, SIGFPE, SIGILL}) signal(sig, onFatalSignal);
#else
    for (int sig : {SIGSEGV, SIGABRT, SIGBUS, SIGFPE, SIGILL}) signal(sig, onFatalSignal);
#endif
    // Mouselook needs cursor warping, which native Wayland does not allow for
    // ordinary windows. Under a Wayland session (e.g. Plasma 6) run through
    // XWayland unless the user picked a platform or set BONK_WAYLAND=1.
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM") && !qEnvironmentVariableIsEmpty("WAYLAND_DISPLAY") &&
        !qEnvironmentVariableIsEmpty("DISPLAY") && qEnvironmentVariableIsEmpty("BONK_WAYLAND")) {
        qputenv("QT_QPA_PLATFORM", "xcb");
    }

    QSurfaceFormat fmt;
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setDepthBufferSize(24);
    fmt.setSamples(4);
    QSurfaceFormat::setDefaultFormat(fmt);

    QApplication app(*argc, argv);
    {
        // Interface size: compact on screens under 1440p unless Settings says otherwise.
        QSettings st(QStringLiteral("bonk"), QStringLiteral("bonk"));
        int d = st.value("view/density", 0).toInt();
        if (qEnvironmentVariable("BONK_DENSITY") == QStringLiteral("compact") || qEnvironmentVariable("BONK_DENSITY") == QStringLiteral("lowres")) d = 1;
        if (qEnvironmentVariable("BONK_DENSITY") == QStringLiteral("regular")) d = 2;
        QScreen *sc = QGuiApplication::primaryScreen();
        const int physH = sc ? int(sc->geometry().height() * sc->devicePixelRatio()) : 1080;
        gCompact = d == 1 || (d == 0 && physH < 1440);
        gLowRes = d == 1;
        gLowPx = st.value("view/lowPx", 6).toInt();
        if (qEnvironmentVariableIsSet("BONK_LOWPX")) gLowPx = qEnvironmentVariable("BONK_LOWPX").toInt();
        {
            int n = 0;
            const unsigned char *data = bonk_pixel_font(&n);
            const int id = QFontDatabase::addApplicationFontFromData(QByteArray(reinterpret_cast<const char *>(data), n));
            const QStringList fam = id >= 0 ? QFontDatabase::applicationFontFamilies(id) : QStringList();
            if (!fam.isEmpty()) gPixelFamily = fam.first();
        }
        if (gLowRes) {
            QFont f = QApplication::font();
            if (!gPixelFamily.isEmpty()) {
                gPixelFont = true;
                f = QFont(gPixelFamily);
                f.setHintingPreference(QFont::PreferNoHinting);
            }
            gLowPx = gPixelFont ? std::clamp((gLowPx + 3) / 6 * 6, 6, 18) : std::clamp(gLowPx, 6, 11);
            f.setPixelSize(gLowPx);
            f.setStyleStrategy(QFont::StyleStrategy(QFont::NoAntialias | QFont::PreferMatch));
            QApplication::setFont(f);
        } else if (gCompact) {
            QFont f = QApplication::font();
            if (f.pointSizeF() > 0) f.setPointSizeF(std::max(7.5, f.pointSizeF() - 1.0));
            QApplication::setFont(f);
        }
    }
    QApplication::setOrganizationName(QStringLiteral("bonk"));
    QApplication::setApplicationName(QStringLiteral("bonk-tc")); // its own settings: regular Bonk! keeps its own
    QApplication::setApplicationDisplayName(QString::fromUtf8(kAppName));
    QGuiApplication::setDesktopFileName(QStringLiteral("bonk"));
    // Window icon: the SVG installed next to the binary, else the icon theme.
    QString iconPath = QCoreApplication::applicationDirPath() + QStringLiteral("/bonk.svg");
#ifdef BONK_ASSET_DIR
    if (!QFileInfo::exists(iconPath)) iconPath = QStringLiteral(BONK_ASSET_DIR "/bonk.svg");
#endif
    QIcon icon = QFileInfo::exists(iconPath) ? QIcon(iconPath) : QIcon::fromTheme(QStringLiteral("bonk"));
    if (!icon.isNull()) QApplication::setWindowIcon(icon);
    // Alt is the "no snapping" modifier, so it must not jump into the menu bar
    // when released after a drag.
    // Towns & Cities' look everywhere: Fusion under it, so Linux and Windows match.
    app.setStyle(new NoAltMenuStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    applyTcTheme(app);
#ifdef Q_OS_WIN
    app.installEventFilter(new TcTitleBars);
#endif

    // bonk --spawnlist [addon folder] (or the bonk-spawnlist launcher): just the Spawnlist Creator
    {
        bool creator = QFileInfo(QString::fromLocal8Bit(argv[0])).fileName().startsWith(QStringLiteral("bonk-spawnlist"));
        // the Spawnlist Creator's own AppImage sets this (its AppRun hook)
        if (qEnvironmentVariable("BONK_SPAWNLIST_APP") == QStringLiteral("1")) {
            creator = true;
            qunsetenv("BONK_SPAWNLIST_APP");
        }
        QString addon;
        for (int i = 1; i < *argc; ++i) {
            const QString a = QString::fromLocal8Bit(argv[i]);
            if (a == QStringLiteral("--spawnlist")) creator = true;
            else if (creator && !a.startsWith(QLatin1Char('-'))) addon = a;
        }
        if (creator) return runSpawnlistCreator(addon);
    }

    if (!packagedId().isEmpty()) QApplication::setDesktopFileName(packagedId());
    MainWindow w;
    w.show();

    // Crashed last time? Point at the log so it can be sent along.
    {
        const QString log = QString::fromUtf8(bonk_crash_log_path());
        const QFileInfo fi(log);
        QSettings st;
        const qint64 seen = st.value("crash/seen", 0).toLongLong();
        if (fi.exists() && fi.lastModified().toSecsSinceEpoch() > seen) {
            st.setValue("crash/seen", fi.lastModified().toSecsSinceEpoch());
            if (seen > 0 && qEnvironmentVariableIsEmpty("BONK_SCREENSHOT") && qEnvironmentVariableIsEmpty("BONK_DIALOG_SHOT"))
                QTimer::singleShot(600, &w, [&w, log] {
                    QMessageBox box(QMessageBox::Warning, QStringLiteral("Bonk! crashed last time"),
                                    QStringLiteral("Sorry about that. Bonk wrote down where it happened in <tt>%1</tt>.<br><br>"
                                                   "Sending that file along with what you were doing helps get it fixed.").arg(tildePath(log).toHtmlEscaped()),
                                    QMessageBox::Ok, &w);
                    QPushButton *open = box.addButton(QStringLiteral("Open Folder"), QMessageBox::ActionRole);
                    box.exec();
                    if (box.clickedButton() == open) QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(log).absolutePath()));
                });
        } else if (!fi.exists() && seen == 0) {
            st.setValue("crash/seen", 1); // armed: the next crash gets mentioned
        }
    }

    // Open a model or project given on the command line (e.g. double-clicked in Dolphin).
    const QStringList args = QCoreApplication::arguments();
    bool opened = false;
    for (int i = 1; i < args.size(); ++i) {
        if (!args[i].startsWith(QLatin1Char('-'))) {
            opened = w.loadFile(args[i]);
            break;
        }
    }
    const bool devShot = !qEnvironmentVariableIsEmpty("BONK_SCREENSHOT") || !qEnvironmentVariableIsEmpty("BONK_DIALOG_SHOT") ||
                         !qEnvironmentVariableIsEmpty("BONK_SETTINGS_SHOT") || !qEnvironmentVariableIsEmpty("BONK_NO_START");
    if (!opened && !devShot && w.prefs.startScreen) QTimer::singleShot(0, &w, [&w] { w.startScreen(); });

    // Developer aid: BONK_SCREENSHOT=out.png grabs the window after startup and quits.
    // BONK_SHOT_SCRIPT=commands runs first: "tool:N", "mat:name", "texture" (toggle picker)
    const QString shot = qEnvironmentVariable("BONK_SCREENSHOT");
    if (!shot.isEmpty() && qEnvironmentVariableIsSet("BONK_GRAB_MODALS")) { // grab and close each message box that pops up
        auto *mt = new QTimer(&w);
        QObject::connect(mt, &QTimer::timeout, &w, [shot] {
            static int n = 0;
            if (auto *m = qobject_cast<QMessageBox *>(QApplication::activeModalWidget())) {
                m->grab().save(shot + QStringLiteral(".modal%1.png").arg(++n));
                const QString pick = qEnvironmentVariable("BONK_GRAB_MODALS");
                for (QAbstractButton *b : m->buttons())
                    if (b->text().remove(QLatin1Char('&')) == pick) { b->click(); return; }
                m->reject();
            }
        });
        mt->start(300);
    }
    if (!shot.isEmpty()) {
        QTimer::singleShot(1500, &w, [&w, shot] {
            for (const QString &c : qEnvironmentVariable("BONK_SHOT_SCRIPT").split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
                if (c.startsWith(QStringLiteral("cmd:"))) w.command(c.mid(4).toInt());
                else if (c.startsWith(QStringLiteral("hover:"))) { // hover:view,x,y
                    const QStringList a = c.mid(6).split(QLatin1Char(','));
                    const int v = a.value(0).toInt();
                    w.handle(bonk_mouse(v, 2, a.value(1).toFloat(), a.value(2).toFloat(), 0, 0), w.views[v]);
                } else if (c.startsWith(QStringLiteral("keydown:")) || c.startsWith(QStringLiteral("keyup:"))) { // keydown:view,qtkey
                    const bool down = c.startsWith(QStringLiteral("keydown:"));
                    const QStringList a = c.mid(down ? 8 : 6).split(QLatin1Char(','));
                    const int v = a.value(0).toInt();
                    w.handle(bonk_key(v, a.value(1).toInt(0, 0), down, 0, 0), w.views[v]);
                } else if (c.startsWith(QStringLiteral("drag:"))) { // drag:view,x1,y1,x2,y2[,mods]: press, move, release (left button)
                    const QStringList a = c.mid(5).split(QLatin1Char(','));
                    // [,r] right button, [,hold] right button left held down (to see the preview)
                    const int v = a.value(0).toInt(), md = a.value(5).toInt(), bt = a.value(6).isEmpty() ? 1 : 2;
                    w.handle(bonk_mouse(v, 0, a.value(1).toFloat(), a.value(2).toFloat(), bt, md), w.views[v]);
                    w.handle(bonk_mouse(v, 2, a.value(3).toFloat(), a.value(4).toFloat(), 0, md), w.views[v]);
                    if (a.value(6) != QStringLiteral("hold")) w.handle(bonk_mouse(v, 1, a.value(3).toFloat(), a.value(4).toFloat(), bt, md), w.views[v]);
                } else if (c == QStringLiteral("link")) { // link:  BONK_GMOD=<GarrysMod folder>
                    QSettings().setValue("gmod/path", qEnvironmentVariable("BONK_GMOD"));
                    w.link.action->setChecked(true);
                } else if (c == QStringLiteral("livepush")) {
                    w.livePush();
                } else if (c.startsWith(QStringLiteral("move:"))) { // move:view,x,y — a real mouse move event (pinning included)
                    const QStringList a = c.mid(5).split(QLatin1Char(','));
                    Viewport *vp = w.views[a.value(0).toInt()];
                    const QPointF at(a.value(1).toDouble(), a.value(2).toDouble());
                    QMouseEvent me(QEvent::MouseMove, at, vp->mapToGlobal(at), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
                    QApplication::sendEvent(vp, &me);
                } else if (c == QStringLiteral("selbounds")) {
                    float b[6] = {0, 0, 0, 0, 0, 0};
                    if (bonk_debug_sel_bounds(b)) fprintf(stderr, "selbounds %.1f %.1f %.1f %.1f %.1f %.1f\n", b[0], b[1], b[2], b[3], b[4], b[5]);
                    else fprintf(stderr, "selbounds none\n");
                } else if (c == QStringLiteral("copy")) w.copySelection(false);
                else if (c == QStringLiteral("paste") || c == QStringLiteral("pastem")) w.pasteClipboard(c.endsWith(QLatin1Char('m')));
                else if (c == QStringLiteral("overlaps")) w.findOverlaps();
                else if (c.startsWith(QStringLiteral("mass:"))) bonk_set_mass(c.mid(5).toFloat());
                else if (c == QStringLiteral("savefab")) w.savePrefab();
                else if (c == QStringLiteral("workshop")) w.manageWorkshop();
                else if (c.startsWith(QStringLiteral("wsthumb:"))) { QString e; saveWorkshopJpg(QImage(c.mid(8)), WorkshopProject::thumbPath(w.project), &e); }
                else if (c == QStringLiteral("prefabs")) { w.prefabsDock->show(); w.prefabsDock->raise(); }
                else if (c.startsWith(QStringLiteral("skinop:"))) { // skinop:<op>:<index>:<text>
                    const QStringList a = c.split(QLatin1Char(':'));
                    const QByteArray t = a.value(3).toUtf8();
                    w.handle(bonk_skin_op(a.value(1).toInt(), a.value(2).toInt(), t.constData()));
                } else if (c.startsWith(QStringLiteral("bgop:"))) { // bgop:<op>:<group id>:<text>:<text2>
                    const QStringList a = c.split(QLatin1Char(':'));
                    const QByteArray t = a.value(3).toUtf8(), t2 = a.value(4).toUtf8();
                    w.handle(bonk_bodygroup_op(a.value(1).toInt(), a.value(2).toInt(), t.constData(), t2.constData()));
                } else if (c.startsWith(QStringLiteral("lods:"))) { const QByteArray t = c.mid(5).toUtf8(); w.handle(bonk_set_lods(t.constData())); }
                else if (c == QStringLiteral("variants")) { w.variantsDock->show(); w.variantsDock->raise(); w.variants->refresh(true); }
                else if (c.startsWith(QStringLiteral("placefab:"))) { // placefab:<name>:<view>:<x>:<y>
                    const QStringList a = c.split(QLatin1Char(':'));
                    for (const QString &root : {sharedPrefabDir(), tcPrefabDir(), projectPrefabDir(w.project)})
                        for (const PrefabInfo &pf : listPrefabs(root, root != projectPrefabDir(w.project)))
                            if (pf.name == a.value(1)) w.dropPrefab(pf.file, a.value(2, QStringLiteral("-1")).toInt(), QPointF(a.value(3).toDouble(), a.value(4).toDouble()));
                }
                else if (c == QStringLiteral("spawnlist")) w.openSpawnlists();
                else if (c == QStringLiteral("importsource")) w.importSourceTextures(); // with BONK_IMPORT_GAME / BONK_IMPORT_SEARCH
                else if (c == QStringLiteral("spawnwrite")) w.writeSpawnlistQuiet();
                else if (c == QStringLiteral("coldlg")) { auto *d = new CollisionDialog(&w, w.prefs.simplifyDetail, false, w.prefs.advanced); d->setAttribute(Qt::WA_DeleteOnClose); d->show(); }
                else if (c.startsWith(QStringLiteral("anim:"))) w.importAnimation(c.mid(5).split(QLatin1Char('|')));
                else if (c.startsWith(QStringLiteral("selusing:"))) { QByteArray k = c.mid(9).toUtf8(); bonk_select_faces_with(k.constData()); w.handle(F_R3D | F_R2D | F_TOOL); }
                else if (c == QStringLiteral("convertall")) { if (w.picker->convertReq) w.picker->convertReq({}); }
                else if (c.startsWith(QStringLiteral("matdlg:"))) { // matdlg:key:tab
                    const QString key = c.section(QLatin1Char(':'), 1, 1);
                    const TexEntry *e = w.library.find(key);
                    if (e) {
                        QStringList keys;
                        for (const TexEntry &x : w.library.entries) keys << x.key;
                        auto *d = new MaterialDialog(&w, key, e->file, w.project.texturePool, keys, true);
                        d->setAttribute(Qt::WA_DeleteOnClose);
                        if (e->linked) d->setLink(e->gameTex, e->gameBump);
                        d->findChild<QTabWidget *>()->setCurrentIndex(c.section(QLatin1Char(':'), 2, 2).toInt());
                        d->show();
                    }
                }
                else if (c.startsWith(QStringLiteral("select:"))) { QByteArray b = c.mid(7).toUtf8(); w.handle(bonk_select_ids(b.constData())); }
                else if (c == QStringLiteral("current")) w.layers->debugCurrent();
                else if (c.startsWith(QStringLiteral("fold:"))) w.layers->debugFold(c.mid(5).toInt());
                else if (c.startsWith(QStringLiteral("clipfile:"))) { // clipfile:path: put a file's text on the clipboard
                    QFile cf(c.mid(9));
                    if (cf.open(QIODevice::ReadOnly)) QApplication::clipboard()->setText(QString::fromUtf8(cf.readAll()));
                } else if (c.startsWith(QStringLiteral("clipsave:"))) { // clipsave:path
                    QFile cf(c.mid(9));
                    if (cf.open(QIODevice::WriteOnly)) cf.write(QApplication::clipboard()->text().toUtf8());
                }
                else if (c.startsWith(QStringLiteral("shape:"))) bonk_set_block_shape(c.mid(6).section(QLatin1Char(','), 0, 0).toInt(), c.mid(6).section(QLatin1Char(','), 1, 1).toInt());
                else if (c == QStringLiteral("saveflash")) {
                    w.saveFlash.start();
                } else if (c.startsWith(QStringLiteral("toolflash:"))) w.quickTool(w.views[1], c.endsWith(QLatin1Char('5')), QPointF(220, 160));
                else if (c.startsWith(QStringLiteral("mat:"))) {
                    QByteArray m = c.mid(4).toUtf8();
                    bonk_set_current_material(m.constData());
                    w.handle(F_TOOL);
                } else if (c.startsWith(QStringLiteral("apply:"))) {
                    QByteArray m = c.mid(6).toUtf8();
                    bonk_apply_material(m.constData());
                    w.handle(F_R3D | F_R2D | F_TOOL);
                } else if (c == QStringLiteral("texture")) w.toggleTexture();
                else if (c.startsWith(QStringLiteral("tc"))) { // tc or tc:<folder>: the picker's Towns & Cities view (BONK_TC_ADDON=<addon folder>)
                    w.picker->showTc(c.mid(3));
                }
                else if (c == QStringLiteral("convert")) w.convertTextures({});
                else if (c == QStringLiteral("layers")) w.layersDock->raise();
                else if (c.startsWith(QStringLiteral("vmf:"))) {
                    w.importVmf(c.mid(4));
                    fprintf(stderr, "IMPORT %s\n", qPrintable(w.lastImportSummary));
                } else if (c.startsWith(QStringLiteral("srcimport:"))) { // srcimport:path|all
                    MatSource src;
                    if (src.open(c.mid(10).section(QLatin1Char('|'), 0, 0)))
                        w.runSourceImport(src, w.modelMaterials(), c.section(QLatin1Char('|'), 1) == QStringLiteral("all"));
                    else fprintf(stderr, "SRC ERROR %s\n", qPrintable(src.error));
                    fprintf(stderr, "IMPORT %s\n", qPrintable(w.lastImportSummary));
                } else if (c.startsWith(QStringLiteral("show:"))) { // show:<layer id>: click its Show box
                    QElapsedTimer t;
                    t.start();
                    w.layers->clickShow(c.mid(5).toInt());
                    for (int i = 0; i < 20; ++i) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
                    fprintf(stderr, "SHOW toggle took %lld ms\n", (long long)t.elapsed());
                } else if (c.startsWith(QStringLiteral("groupclick:"))) {
                    w.layers->clickGroup(c.mid(11).toInt());
                    for (int i = 0; i < 20; ++i) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
                    fprintf(stderr, "status: %s\n", bonk_status());
                } else if (c == QStringLiteral("2d")) {
                    for (int i = 1; i < 4; ++i) bonk_view_resize(i, float(w.views[i]->width()), float(w.views[i]->height()));
                }
                else if (c.startsWith(QStringLiteral("guide:")) || c.startsWith(QStringLiteral("search:"))) {
                    w.openGuide(c.startsWith(QLatin1Char('g')) ? c.mid(6) : QStringLiteral("selecting"));
                    if (c.startsWith(QLatin1Char('s'))) w.guide->searchBox()->setText(c.mid(7));
                    for (int i = 0; i < 10; ++i) QCoreApplication::processEvents(QEventLoop::AllEvents, 30);
                    w.guide->grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".guide.png"));
                } else if (c == QStringLiteral("about")) {
                    auto *d = new AboutDialog(&w);
                    d->show();
                    for (int i = 0; i < 10; ++i) QCoreApplication::processEvents(QEventLoop::AllEvents, 30);
                    d->grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".about.png"));
                    fprintf(stderr, "%s\n", qPrintable(AboutDialog::systemInfoText()));
                }
                else if (c == QStringLiteral("compile") || c == QStringLiteral("export")) {
                    if (c == QStringLiteral("compile")) w.compileModel();
                    else w.exportToGMod(false);
                    QElapsedTimer t;
                    t.start();
                    QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
                    if (w.compileWin && w.compileWin->isVisible()) {
                        QCoreApplication::processEvents();
                        w.compileWin->grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".compile.png"));
                    }
                }
                else if (c.startsWith(QStringLiteral("fileop:"))) { // fileop:op|key,key|arg
                    const QStringList parts = c.mid(7).split(QLatin1Char('|'));
                    w.textureFileOp(parts.value(0), parts.value(1).split(QLatin1Char(','), Qt::SkipEmptyParts), parts.value(2));
                } else if (c.startsWith(QStringLiteral("enter:"))) w.picker->enter(c.mid(6));
                else if (c == QStringLiteral("addcol")) w.handle(bonk_layer_op(1, 0));
                else if (c == QStringLiteral("expand3d")) w.toggleExpand3d();
                else if (c == QStringLiteral("full3d")) w.toggleFull3d();
                else if (c.startsWith(QStringLiteral("selbox:"))) { // selbox:x0,y0,x1,y1 in the top view
                    const QStringList v = c.mid(7).split(QLatin1Char(','));
                    bonk_view_resize(1, float(w.views[1]->width()), float(w.views[1]->height()));
                    w.handle(bonk_mouse(1, 0, v[0].toFloat(), v[1].toFloat(), int(Qt::LeftButton), 0));
                    w.handle(bonk_mouse(1, 2, (v[0].toFloat() + v[2].toFloat()) / 2, (v[1].toFloat() + v[3].toFloat()) / 2, int(Qt::LeftButton), 0));
                    w.handle(bonk_mouse(1, 2, v[2].toFloat(), v[3].toFloat(), int(Qt::LeftButton), 0));
                    w.handle(bonk_mouse(1, 1, v[2].toFloat(), v[3].toFloat(), int(Qt::LeftButton), 0));
                }
                else if (c.startsWith(QStringLiteral("click3d:")) || c.startsWith(QStringLiteral("rclick3d:"))) {
                    const bool right = c.startsWith(QLatin1Char('r'));
                    const QStringList xy = c.section(QLatin1Char(':'), 1).split(QLatin1Char(','));
                    const int mods = xy.size() > 2 ? xy[2].toInt() : 0;
                    const int btn = right ? int(Qt::RightButton) : int(Qt::LeftButton);
                    bonk_view_resize(0, float(w.views[0]->width()), float(w.views[0]->height())); // no GL here: size it by hand
                    w.handle(bonk_mouse(0, 0, xy[0].toFloat(), xy[1].toFloat(), btn, mods));
                    w.handle(bonk_mouse(0, 1, xy[0].toFloat(), xy[1].toFloat(), btn, mods));
                }
                else if (c.startsWith(QStringLiteral("props:"))) {
                    const QString key = c.mid(6);
                    QTimer::singleShot(200, &w, [&w, key] { w.materialProperties(key); });
                    QTimer::singleShot(420, &w, [] {
                        for (QWidget *tl : QApplication::topLevelWidgets())
                            if (auto *d = dynamic_cast<MaterialDialog *>(tl)) {
                                d->grab().save(qEnvironmentVariable("BONK_SCREENSHOT") + QStringLiteral(".props.png"));
                                d->reject();
                            }
                    });
                }                else if (c.startsWith(QStringLiteral("drop:"))) // drop:path|group (same as a drop on the picker)
                    w.picker->dropped(c.mid(5).section(QLatin1Char('|'), 0, 0).split(QLatin1Char(',')), c.section(QLatin1Char('|'), 1));
                else if (c == QStringLiteral("tabright")) {
                    w.addDockWidget(Qt::RightDockWidgetArea, w.pickerDock);
                    w.tabifyDockWidget(w.layersDock, w.pickerDock);
                    w.pickerDock->raise();
                    w.resizeDocks({w.layersDock}, {300}, Qt::Horizontal);
                }
            }
            QTimer::singleShot(500, &w, [&w, shot] {
                for (Viewport *v : w.views) {
                    QRect r(v->mapTo(&w, QPoint(0, 0)), v->size());
                    fprintf(stderr, "view %d %d %d %d %d\n", v->id, r.x(), r.y(), r.width(), r.height());
                }
                QImage img = w.grab().toImage();
                if (qEnvironmentVariableIsSet("BONK_SHOT_OVERLAY")) { // offscreen has no GL: draw the Qt overlays on a dark view
                    QPainter q(&img);
                    for (Viewport *v : w.views) {
                        QRect r(v->mapTo(&w, QPoint(0, 0)), v->size());
                        q.save();
                        q.translate(r.topLeft());
                        q.setClipRect(QRect(QPoint(0, 0), r.size()));
                        if (qEnvironmentVariable("BONK_SHOT_OVERLAY") != QStringLiteral("keep")) q.fillRect(QRect(QPoint(0, 0), r.size()), QColor(18, 18, 22));
                        v->paintOverlay(q);
                        q.restore();
                    }
                }
                img.save(shot);
                for (QDialog *dlg : w.findChildren<QDialog *>())
                    if (dlg->isVisible()) dlg->grab().save(shot + QStringLiteral(".dialog.png"));
                QApplication::quit();
            });
        });
    }
    // Developer aid: BONK_DIALOG_SHOT=start|newproject|modelprops|settings:out.png
    const QString dshot = qEnvironmentVariable("BONK_DIALOG_SHOT");
    if (!dshot.isEmpty()) {
        QTimer::singleShot(800, &w, [&w, dshot] {
            const QString kind = dshot.section(QLatin1Char(':'), 0, 0), out = dshot.section(QLatin1Char(':'), 1);
            QDialog *d = nullptr;
            if (kind == QStringLiteral("start")) d = new StartScreen(&w);
            else if (kind == QStringLiteral("newproject")) {
                auto *pd = new ProjectDialog(&w);
                pd->findChild<QLineEdit *>()->setText(QStringLiteral("housepack"));
                d = pd;
            } else if (kind == QStringLiteral("modelprops") || kind == QStringLiteral("modelpropsadv")) {
                d = new ModelPropertiesDialog(&w, w.project, w.modelStem(), w.pieceIcon(144));
                if (kind.endsWith(QStringLiteral("adv")))
                    for (QToolButton *b : d->findChildren<QToolButton *>())
                        if (b->text().startsWith(QStringLiteral("Advanced"))) b->setChecked(true);
            }
            else if (kind == QStringLiteral("reflections")) {
                for (const TexEntry &t : w.library.entries)
                    if (!t.key.startsWith(QStringLiteral("colors/")) && !t.key.endsWith(QStringLiteral("_envmask"))) {
                        MatProps mp;
                        mp.envmap = true;
                        mp.envTint = 0.35;
                        mp.envContrast = 0.2;
                        mp.envSaturation = 0.8;
                        mp.envMask = 3;
                        mp.envAuto = 1;
                        auto *r = new ReflectionsDialog(&w, t.key, t.file, mp, nullptr);
                        r->setMaskChoices({});
                        d = r;
                        if (qEnvironmentVariableIsSet("BONK_REFL_SET")) { // press Set and print what it wrote
                            r->findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok)->click();
                            fprintf(stderr, "mask %s\n%s", qPrintable(r->maskFile), qPrintable(r->props.vmt(t.key, w.project.texturePool)));
                        }
                        break;
                    }
            } else if (kind == QStringLiteral("color"))
                d = new ColorFinishDialog(&w, QColor(0x00, 0xaa, 0xff), QStringLiteral("paint"), false, 6);
            else if (kind == QStringLiteral("matsource")) {
                QSettings().setValue("import/lastSource", qEnvironmentVariable("BONK_IMPORT_SOURCE"));
                d = new MaterialSourceDialog(&w, {QStringLiteral("custom/walls/brick_wall"), QStringLiteral("custom/floors/concrete"),
                                                  QStringLiteral("custom/metal/plate"), QStringLiteral("custom/missing/step")},
                                             QStringLiteral("Where are this map's materials? Point at the <b>materials</b> folder it used "
                                                            "(e.g. sourcemods/hl2/materials), the addon folder above one, or a Workshop <b>.gma</b>."));
            } else if (kind == QStringLiteral("visgroups"))
                d = new VisgroupDialog(&w, {{3, 2, QStringLiteral("Front wall")}, {4, 1, QStringLiteral("Roof")}, {5, 14, QStringLiteral("Props / Furniture")}}, 11);
            if (!d) { QApplication::quit(); return; }
            d->show();
            QTimer::singleShot(400, d, [d, out] {
                d->grab().save(out);
                QApplication::quit();
            });
        });
    }
    // Developer aid: BONK_SETTINGS_SHOT=out.png grabs the settings dialog.
    const QString sshot = qEnvironmentVariable("BONK_SETTINGS_SHOT");
    if (!sshot.isEmpty()) {
        QTimer::singleShot(800, &w, [&w, sshot] {
            Prefs p;
            p.load();
            SettingsDialog d(p, [] {}, &w);
            d.show();
            d.adjustSize();
            QTimer::singleShot(300, &d, [&d, sshot] {
                d.grab().save(sshot);
                if (auto *sa = d.findChild<QScrollArea *>()) sa->widget()->grab().save(sshot + QStringLiteral(".full.png"));
                QApplication::quit();
            });
            d.exec();
        });
    }
    return app.exec();
}
