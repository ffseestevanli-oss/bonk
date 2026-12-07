// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Steventechno and the Bonk! contributors
//
// The mask editor: which parts of a texture reflect, glow or shine.
// Shared by both interfaces (#included after the Qt headers).
//
// A mask is a grayscale image the size of the texture: white = full effect,
// black = none. It's kept next to the texture as <name>_mask_reflect.png,
// <name>_mask_glow.png or <name>_mask_shine.png (hidden from the Texture
// Picker) and written into the game when compiling: reflection as
// $envmapmask, glow as $selfillummask, shine in the base texture's alpha
// ($basemapalphaphongmask).
//
// Every tool adds to (or cuts from) one selection, and that selection is the
// mask: marquees (rectangle, ellipse, lasso), Pick Color, the magic wand,
// the brush and the eraser. A plain marquee / pick / wand starts over, Shift
// adds, Alt cuts out. Each action is a step in the History (Ctrl+Z / Ctrl+Shift+Z).

// Needs (included by the host files): QButtonGroup, QGroupBox, QListWidget, QPainterPath,
// QScrollArea, QShortcut, QSlider, QTabBar, QToolButton.

namespace masks {

enum Kind { Reflect = 0, Glow = 1, Shine = 2 };
inline const char *kindSuffix(int k) { return k == Glow ? "_mask_glow" : k == Shine ? "_mask_shine" : "_mask_reflect"; }
inline QString kindName(int k) { return k == Glow ? QStringLiteral("Glow") : k == Shine ? QStringLiteral("Shine") : QStringLiteral("Reflection"); }

/// The mask file for a texture image and a kind: next to it, same name + suffix.
inline QString fileFor(const QString &imageFile, int kind) {
    const QFileInfo fi(imageFile);
    return fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName() + QString::fromLatin1(kindSuffix(kind)) + QStringLiteral(".png");
}
/// The material key of a texture's mask ("walls/glass" → "walls/glass_mask_reflect").
inline QString keyFor(const QString &key, int kind) { return key + QString::fromLatin1(kindSuffix(kind)); }
/// Is this material key one of the masks (kept out of the Texture Picker)?
inline bool isMaskKey(const QString &key) {
    return key.endsWith(QStringLiteral("_mask_reflect")) || key.endsWith(QStringLiteral("_mask_glow")) || key.endsWith(QStringLiteral("_mask_shine"));
}

/// How far `c` is from `pick`, 0..1: hue and saturation count more than
/// brightness, so a shaded pane of blue glass still matches the blue and gray
/// frames don't.
inline double colorDistance(QRgb c, QRgb pick) {
    auto ycc = [](QRgb p, double o[3]) {
        const double r = qRed(p), g = qGreen(p), b = qBlue(p);
        o[0] = .299 * r + .587 * g + .114 * b;
        o[1] = (b - o[0]) * .564;
        o[2] = (r - o[0]) * .713;
    };
    double a[3], q[3];
    ycc(c, a);
    ycc(pick, q);
    return std::hypot((a[0] - q[0]) * .5, std::hypot((a[1] - q[1]) * 2.0, (a[2] - q[2]) * 2.0)) / 255.0;
}

/// 1 inside the tolerance, fading to 0 over the softness.
inline double colorMatch(double dist, double tol, double soft) {
    if (dist <= tol) return 1.0;
    if (soft <= 0 || dist >= tol + soft) return 0.0;
    return 1.0 - (dist - tol) / soft;
}

/// How a step changes the selection.
enum Mode { Replace, Add, Cut };

/// Combine `shape` (0..255 coverage) into `mask`.
inline void combine(QImage &mask, const QImage &shape, Mode mode) {
    for (int y = 0; y < mask.height(); ++y) {
        uchar *m = mask.scanLine(y);
        const uchar *s = shape.constScanLine(y);
        for (int x = 0; x < mask.width(); ++x) {
            if (mode == Replace) m[x] = s[x];
            else if (mode == Add) m[x] = std::max(m[x], s[x]);
            else m[x] = uchar(m[x] * (255 - s[x]) / 255);
        }
    }
}

inline QImage blank(QSize s) {
    QImage m(s, QImage::Format_Grayscale8);
    m.fill(0);
    return m;
}

/// The texture's pixels covered by a color pick.
inline QImage byColor(const QImage &tex, QRgb pick, double tol, double soft) {
    QImage out = blank(tex.size());
    for (int y = 0; y < tex.height(); ++y) {
        const QRgb *t = reinterpret_cast<const QRgb *>(tex.constScanLine(y));
        uchar *o = out.scanLine(y);
        for (int x = 0; x < tex.width(); ++x) o[x] = uchar(std::lround(255.0 * colorMatch(colorDistance(t[x], pick), tol, soft)));
    }
    return out;
}

/// Magic wand: the connected area of similar color around (x, y).
inline QImage wand(const QImage &tex, QPoint at, double tol) {
    QImage out = blank(tex.size());
    if (!tex.rect().contains(at)) return out;
    const QRgb pick = tex.pixel(at);
    std::vector<QPoint> stack{at};
    while (!stack.empty()) {
        const QPoint p = stack.back();
        stack.pop_back();
        if (!tex.rect().contains(p) || out.constScanLine(p.y())[p.x()]) continue;
        if (colorDistance(tex.pixel(p), pick) > tol) continue;
        out.scanLine(p.y())[p.x()] = 255;
        stack.push_back(p + QPoint(1, 0));
        stack.push_back(p + QPoint(-1, 0));
        stack.push_back(p + QPoint(0, 1));
        stack.push_back(p + QPoint(0, -1));
    }
    return out;
}

/// A filled shape (texture pixels), antialiased.
inline QImage shapeMask(QSize size, const QPainterPath &path) {
    QImage a(size, QImage::Format_ARGB32_Premultiplied);
    a.fill(Qt::transparent);
    {
        QPainter p(&a);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillPath(path, Qt::white);
    }
    QImage out = blank(size);
    for (int y = 0; y < size.height(); ++y) {
        const QRgb *s = reinterpret_cast<const QRgb *>(a.constScanLine(y));
        uchar *o = out.scanLine(y);
        for (int x = 0; x < size.width(); ++x) o[x] = uchar(qAlpha(s[x]));
    }
    return out;
}

/// One dab of a round brush onto `mask` (value 255 = brush, 0 = eraser).
inline void dab(QImage &mask, QPointF c, double radius, double strength, double hardness, int value) {
    const int x0 = std::max(0, int(std::floor(c.x() - radius))), x1 = std::min(mask.width() - 1, int(std::ceil(c.x() + radius)));
    const int y0 = std::max(0, int(std::floor(c.y() - radius))), y1 = std::min(mask.height() - 1, int(std::ceil(c.y() + radius)));
    const double hard = std::clamp(hardness, 0.0, 0.99);
    for (int y = y0; y <= y1; ++y) {
        uchar *m = mask.scanLine(y);
        for (int x = x0; x <= x1; ++x) {
            const double d = std::hypot(x + 0.5 - c.x(), y + 0.5 - c.y()) / std::max(0.5, radius);
            if (d >= 1.0) continue;
            const double a = strength * (d <= hard ? 1.0 : 1.0 - (d - hard) / (1.0 - hard));
            m[x] = uchar(std::lround(m[x] + (value - m[x]) * std::clamp(a, 0.0, 1.0)));
        }
    }
}

/// What the game would show, roughly: the texture with the effect where the
/// mask is (reflection: a sky gradient; glow: full bright; shine: a highlight).
inline QImage inGame(const QImage &tex, const QImage &mask, int kind, QSize size) {
    const QImage t = tex.scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_RGB32);
    const QImage m = mask.scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QImage out(size, QImage::Format_RGB32);
    for (int y = 0; y < size.height(); ++y) {
        const QRgb *s = reinterpret_cast<const QRgb *>(t.constScanLine(y));
        const uchar *k = m.constScanLine(y);
        QRgb *o = reinterpret_cast<QRgb *>(out.scanLine(y));
        for (int x = 0; x < size.width(); ++x) {
            const double a = k[x] / 255.0;
            double r = qRed(s[x]), g = qGreen(s[x]), b = qBlue(s[x]);
            const double shade = kind == Glow ? 0.45 : 1.0; // glow shows best in the dark
            r *= shade, g *= shade, b *= shade;
            if (kind == Reflect) {
                const double w = 0.5 + 0.5 * std::sin((x * 0.9 + y * 0.35) / std::max(4.0, size.width() / 18.0));
                const double e = a * (0.35 + 0.65 * w * w) * 0.8;
                r = r * (1 - e * 0.6) + (200 + 40 * w) * e * 0.75;
                g = g * (1 - e * 0.6) + (215 + 30 * w) * e * 0.75;
                b = b * (1 - e * 0.6) + (235 + 20 * w) * e * 0.75;
            } else if (kind == Glow) {
                r = r + (qRed(s[x]) * 1.15 - r) * a;
                g = g + (qGreen(s[x]) * 1.15 - g) * a;
                b = b + (qBlue(s[x]) * 1.15 - b) * a;
            } else {
                const double cx = x - size.width() * 0.62, cy = y - size.height() * 0.38;
                const double hl = std::exp(-(cx * cx + cy * cy) / (2.0 * std::pow(size.width() * 0.22, 2)));
                r += 180 * hl * a, g += 180 * hl * a, b += 180 * hl * a;
            }
            o[x] = qRgb(std::clamp(int(r), 0, 255), std::clamp(int(g), 0, 255), std::clamp(int(b), 0, 255));
        }
    }
    return out;
}

// ------------------------------------------------------------------ the canvas

enum Tool { Rect, Ellipse, Lasso, Pick, Brush, Eraser, Wand };

class Canvas : public QWidget {
public:
    QImage tex;                // the texture (ARGB32)
    const QImage *mask = nullptr;
    int view = 2;              // 0 texture, 1 mask, 2 overlay
    double zoom = 1.0;         // screen px per texture px
    Tool tool = Rect;
    // the drag in progress (texture coordinates)
    bool dragging = false;
    QPointF from, to;
    QPolygonF lasso;
    Mode dragMode = Replace;
    std::function<void(Tool, Mode, QPainterPath)> shapeDone;     // a marquee or lasso let go
    std::function<void(Mode, QPoint)> clicked;                     // Pick / Wand
    std::function<void(QPointF, bool first, bool last)> stroke;    // Brush / Eraser
    double brushRadius = 12;   // texture px, for the cursor ring
    QPointF hover{-1, -1};

    Canvas() {
        setMouseTracking(true);
        setFocusPolicy(Qt::StrongFocus);
        ants.start(140);
        QObject::connect(&ants, &QTimer::timeout, this, [this] {
            ++phase;
            update();
        });
    }

    QSize sizeHint() const override { return QSize(int(tex.width() * zoom), int(tex.height() * zoom)); }
    void setZoom(double z) {
        zoom = z;
        setFixedSize(sizeHint());
        update();
    }
    void maskChanged() {
        edges = QImage();
        update();
    }

    QPointF toTex(QPointF p) const { return p / zoom; }

    static Mode modeFor(Qt::KeyboardModifiers m) {
        if (m & Qt::AltModifier) return Cut;
        if (m & Qt::ShiftModifier) return Add;
        return Replace;
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::SmoothPixmapTransform, zoom < 1.0);
        const QRectF r(0, 0, tex.width() * zoom, tex.height() * zoom);
        if (view == 1 && mask) {
            p.drawImage(r, *mask);
        } else {
            p.drawImage(r, tex);
            if (view == 2 && mask) {
                if (overlay.size() != mask->size() || overlayKey != mask->cacheKey()) rebuildOverlay();
                p.drawImage(r, overlay);
            }
        }
        // marching ants on the selection's edge
        if (mask) {
            if (edges.isNull() || edgesKey != mask->cacheKey()) rebuildEdges();
            QImage a(edges.size(), QImage::Format_ARGB32_Premultiplied);
            a.fill(Qt::transparent);
            for (int y = 0; y < edges.height(); ++y) {
                const uchar *e = edges.constScanLine(y);
                QRgb *o = reinterpret_cast<QRgb *>(a.scanLine(y));
                for (int x = 0; x < edges.width(); ++x)
                    if (e[x]) o[x] = (((x + y + phase) / 3) % 2) ? qRgba(255, 255, 255, 255) : qRgba(0, 0, 0, 255);
            }
            p.drawImage(r, a);
        }
        // the shape being dragged
        if (dragging && (tool == Rect || tool == Ellipse || tool == Lasso)) {
            QPen pen(dragMode == Cut ? QColor(255, 110, 110) : QColor(255, 211, 77), 1.5, Qt::DashLine);
            p.setPen(pen);
            p.setBrush(Qt::NoBrush);
            p.setRenderHint(QPainter::Antialiasing);
            if (tool == Lasso) {
                QPolygonF s;
                for (const QPointF &q : lasso) s << q * zoom;
                p.drawPolyline(s);
            } else {
                const QRectF box = QRectF(from * zoom, to * zoom).normalized();
                if (tool == Rect) p.drawRect(box);
                else p.drawEllipse(box);
            }
            if (dragMode != Replace) {
                p.setPen(pen.color());
                QFont f = font();
                f.setBold(true);
                p.setFont(f);
                p.drawText(to * zoom + QPointF(8, -6), dragMode == Add ? QStringLiteral("+") : QStringLiteral("−"));
            }
        }
        // the brush ring
        if ((tool == Brush || tool == Eraser) && hover.x() >= 0) {
            p.setRenderHint(QPainter::Antialiasing);
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(Qt::black, 2.5));
            p.drawEllipse(hover * zoom, brushRadius * zoom, brushRadius * zoom);
            p.setPen(QPen(Qt::white, 1.2));
            p.drawEllipse(hover * zoom, brushRadius * zoom, brushRadius * zoom);
        }
    }

    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton) return;
        const QPointF t = toTex(e->position());
        dragMode = modeFor(e->modifiers());
        if (tool == Pick || tool == Wand) {
            if (clicked) clicked(dragMode, t.toPoint());
            return;
        }
        dragging = true;
        from = to = t;
        lasso = {t};
        if ((tool == Brush || tool == Eraser) && stroke) stroke(t, true, false);
        update();
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        const QPointF t = toTex(e->position());
        hover = t;
        if (dragging) {
            if (e->modifiers() & (Qt::ShiftModifier | Qt::AltModifier)) dragMode = modeFor(e->modifiers()); // pressed mid-drag still counts
            to = t;
            if (tool == Lasso) lasso << t;
            if ((tool == Brush || tool == Eraser) && stroke) stroke(t, false, false);
        }
        update();
    }
    void mouseReleaseEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton || !dragging) return;
        dragging = false;
        to = toTex(e->position());
        if (tool == Brush || tool == Eraser) {
            if (stroke) stroke(to, false, true);
        } else if (shapeDone) {
            QPainterPath path;
            const QRectF box = QRectF(from, to).normalized();
            if (tool == Rect) path.addRect(box);
            else if (tool == Ellipse) path.addEllipse(box);
            else {
                lasso << to;
                path.addPolygon(lasso);
                path.closeSubpath();
            }
            if (tool == Lasso ? lasso.size() > 2 : (box.width() >= 1 && box.height() >= 1)) shapeDone(tool, dragMode, path);
        }
        update();
    }
    void leaveEvent(QEvent *) override {
        hover = QPointF(-1, -1);
        update();
    }

private:
    QTimer ants;
    int phase = 0;
    QImage overlay, edges;
    qint64 overlayKey = 0, edgesKey = 0;

    void rebuildOverlay() {
        overlay = QImage(mask->size(), QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < mask->height(); ++y) {
            const uchar *m = mask->constScanLine(y);
            QRgb *o = reinterpret_cast<QRgb *>(overlay.scanLine(y));
            for (int x = 0; x < mask->width(); ++x) {
                const int a = m[x] * 140 / 255; // pink, 55% at full
                o[x] = qPremultiply(qRgba(224, 42, 138, a));
            }
        }
        overlayKey = mask->cacheKey();
    }
    void rebuildEdges() {
        edges = blank(mask->size());
        const int w = mask->width(), h = mask->height();
        for (int y = 0; y < h; ++y) {
            const uchar *m = mask->constScanLine(y);
            const uchar *up = y > 0 ? mask->constScanLine(y - 1) : nullptr;
            const uchar *dn = y < h - 1 ? mask->constScanLine(y + 1) : nullptr;
            uchar *e = edges.scanLine(y);
            for (int x = 0; x < w; ++x) {
                if (m[x] < 128) continue;
                const bool edge = x == 0 || x == w - 1 || !up || !dn || m[x - 1] < 128 || m[x + 1] < 128 || up[x] < 128 || dn[x] < 128;
                e[x] = edge ? 255 : 0;
            }
        }
        edgesKey = mask->cacheKey();
    }
};

/// The tool buttons' icons, drawn (line art in the text color).
inline QIcon toolIcon(Tool t, const QColor &ink) {
    QPixmap pm(48, 48);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(ink, 3.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    QPen dash = pen;
    dash.setStyle(Qt::DashLine);
    dash.setDashPattern({1.6, 1.4});
    switch (t) {
    case Rect: p.setPen(dash); p.drawRect(QRectF(8, 11, 32, 26)); break;
    case Ellipse: p.setPen(dash); p.drawEllipse(QRectF(7, 11, 34, 26)); break;
    case Lasso: {
        p.setPen(dash);
        QPainterPath l;
        l.moveTo(14, 30);
        l.cubicTo(2, 22, 10, 8, 26, 8);
        l.cubicTo(44, 8, 46, 24, 32, 28);
        l.cubicTo(24, 31, 16, 30, 14, 30);
        p.drawPath(l);
        p.setPen(pen);
        p.drawLine(QPointF(14, 30), QPointF(11, 41));
        break;
    }
    case Pick: {
        p.setPen(pen);
        p.drawLine(QPointF(10, 38), QPointF(28, 20));
        p.drawLine(QPointF(24, 16), QPointF(32, 24));
        p.setBrush(ink);
        p.drawEllipse(QPointF(34, 14), 6, 6);
        p.drawLine(QPointF(8, 40), QPointF(12, 36));
        break;
    }
    case Wand: {
        p.setPen(pen);
        p.drawLine(QPointF(10, 40), QPointF(28, 22));
        for (int i = 0; i < 4; ++i) {
            const double a = i * 0.78539816339744831; // 45° steps
            p.drawLine(QPointF(34 + 7 * std::cos(a), 14 + 7 * std::sin(a)), QPointF(34 - 7 * std::cos(a), 14 - 7 * std::sin(a)));
        }
        break;
    }
    case Brush: {
        p.setPen(pen);
        p.drawLine(QPointF(38, 8), QPointF(22, 26));
        QPainterPath tip;
        tip.moveTo(22, 26);
        tip.cubicTo(14, 24, 10, 32, 10, 38);
        tip.cubicTo(18, 40, 26, 34, 22, 26);
        p.setBrush(ink);
        p.drawPath(tip);
        break;
    }
    case Eraser: {
        p.setPen(pen);
        QPolygonF e{{10, 30}, {26, 14}, {38, 26}, {26, 38}, {18, 38}};
        p.drawPolygon(e);
        p.drawLine(QPointF(18, 22), QPointF(30, 34));
        p.drawLine(QPointF(26, 38), QPointF(40, 38));
        break;
    }
    }
    return QIcon(pm);
}

// ------------------------------------------------------------------ the dialog

/// One map's mask and its history.
struct Track {
    QImage mask;
    std::vector<QImage> states;  // states[0] = as opened; states[i] after step i
    QStringList labels;          // labels[i] = the step that made states[i]
    int at = 0;                  // the state shown
    // the last color pick, so the sliders can adjust it
    bool lastIsPick = false;
    QRgb pickColor = 0;
    Mode pickMode = Replace;
};

class Editor : public QDialog {
public:
    /// The masks after Apply (null image = cleared), by kind.
    QImage result[3];
    bool touched[3] = {false, false, false};

    Editor(QWidget *parent, const QString &name, const QImage &texture, const QImage existing[3], int startKind)
        : QDialog(parent) {
        setWindowTitle(QStringLiteral("Edit Mask — %1").arg(name));
        tex = texture.convertToFormat(QImage::Format_ARGB32);
        for (int k = 0; k < 3; ++k) {
            Track &t = tracks[k];
            t.mask = existing[k].isNull() ? blank(tex.size())
                                          : existing[k].convertToFormat(QImage::Format_Grayscale8).scaled(tex.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            t.states = {t.mask};
            t.labels = {existing[k].isNull() ? QStringLiteral("(empty)") : QStringLiteral("(as opened)")};
        }

        auto *root = new QVBoxLayout(this);
        tabs = new QTabBar;
        for (int k = 0; k < 3; ++k) tabs->addTab(kindName(k));
        tabs->setExpanding(false);
        root->addWidget(tabs);
        auto *body = new QHBoxLayout;
        root->addLayout(body, 1);

        // tools
        auto *tools = new QVBoxLayout;
        auto *group = new QButtonGroup(this);
        struct T { Tool t; const char *tip; };
        const T list[] = {{Rect, "Rectangle marquee (M)\nDrag to select · Shift adds · Alt cuts out"},
                          {Ellipse, "Ellipse marquee (E)\nDrag to select · Shift adds · Alt cuts out"},
                          {Lasso, "Lasso (L)\nDraw around an area · Shift adds · Alt cuts out"},
                          {Pick, "Pick Color (I)\nClick a color: every pixel like it · Shift adds · Alt cuts out"},
                          {Wand, "Magic Wand (W)\nClick: the connected area of that color · Shift adds · Alt cuts out"},
                          {Brush, "Brush (B)\nPaint onto the selection"},
                          {Eraser, "Eraser (X)\nPaint the selection away"}};
        for (const T &t : list) {
            auto *b = new QToolButton;
            b->setIcon(toolIcon(t.t, palette().color(QPalette::ButtonText)));
            b->setIconSize(QSize(26, 26));
            b->setToolTip(QString::fromUtf8(t.tip));
            b->setCheckable(true);
            b->setAutoRaise(false);
            b->setFixedSize(42, 42);
            group->addButton(b, int(t.t));
            tools->addWidget(b);
            if (t.t == Lasso || t.t == Wand) tools->addSpacing(8);
        }
        tools->addStretch(1);
        group->button(int(Rect))->setChecked(true);
        body->addLayout(tools);

        // canvas
        auto *mid = new QVBoxLayout;
        auto *vrow = new QHBoxLayout;
        viewBox = new QComboBox;
        viewBox->addItems({QStringLiteral("Texture"), QStringLiteral("Mask"), QStringLiteral("Overlay")});
        viewBox->setCurrentIndex(2);
        vrow->addWidget(new QLabel(QStringLiteral("View")));
        vrow->addWidget(viewBox);
        vrow->addStretch(1);
        legend = new QLabel;
        vrow->addWidget(legend);
        mid->addLayout(vrow);
        canvas = new Canvas;
        canvas->tex = tex;
        auto *scroll = new QScrollArea;
        scroll->setWidget(canvas);
        scroll->setAlignment(Qt::AlignCenter);
        scroll->setMinimumSize(460, 460);
        scroll->setBackgroundRole(QPalette::Dark);
        mid->addWidget(scroll, 1);
        hint = new QLabel;
        hint->setWordWrap(true);
        mid->addWidget(hint);
        auto *zrow = new QHBoxLayout;
        zrow->addWidget(new QLabel(QStringLiteral("Zoom")));
        zoomSlider = new QSlider(Qt::Horizontal);
        zoomSlider->setRange(-3, 4); // 2^n
        zrow->addWidget(zoomSlider, 1);
        auto *sizeLbl = new QLabel(QStringLiteral("%1 × %2 · the mask is the texture's size").arg(tex.width()).arg(tex.height()));
        zrow->addWidget(sizeLbl);
        mid->addLayout(zrow);
        body->addLayout(mid, 1);

        // the side panel
        auto *side = new QVBoxLayout;
        auto *colorBox = new QGroupBox(QStringLiteral("By color"));
        auto *cf = new QFormLayout(colorBox);
        swatch = new QLabel(QStringLiteral("Click a color with Pick Color or the Magic Wand"));
        swatch->setWordWrap(true);
        cf->addRow(swatch);
        tolerance = new QSlider(Qt::Horizontal);
        tolerance->setRange(1, 60);
        tolerance->setValue(14);
        softness = new QSlider(Qt::Horizontal);
        softness->setRange(0, 30);
        softness->setValue(6);
        tolLbl = new QLabel;
        softLbl = new QLabel;
        auto pair = [](QSlider *s, QLabel *l) {
            auto *w = new QWidget;
            auto *h = new QHBoxLayout(w);
            h->setContentsMargins(0, 0, 0, 0);
            h->addWidget(s, 1);
            l->setMinimumWidth(40);
            h->addWidget(l);
            return w;
        };
        cf->addRow(QStringLiteral("Tolerance"), pair(tolerance, tolLbl));
        cf->addRow(QStringLiteral("Softness"), pair(softness, softLbl));
        side->addWidget(colorBox);

        auto *brushBox = new QGroupBox(QStringLiteral("Brush"));
        auto *bf = new QFormLayout(brushBox);
        brushSize = new QSlider(Qt::Horizontal);
        brushSize->setRange(1, 256);
        brushSize->setValue(std::max(4, tex.width() / 20));
        brushStrength = new QSlider(Qt::Horizontal);
        brushStrength->setRange(1, 100);
        brushStrength->setValue(100);
        brushHard = new QSlider(Qt::Horizontal);
        brushHard->setRange(0, 100);
        brushHard->setValue(70);
        sizeLbl2 = new QLabel;
        strLbl = new QLabel;
        hardLbl = new QLabel;
        bf->addRow(QStringLiteral("Size"), pair(brushSize, sizeLbl2));
        bf->addRow(QStringLiteral("Strength"), pair(brushStrength, strLbl));
        bf->addRow(QStringLiteral("Hardness"), pair(brushHard, hardLbl));
        side->addWidget(brushBox);

        auto *histBox = new QGroupBox(QStringLiteral("History"));
        auto *hv = new QVBoxLayout(histBox);
        auto *hb = new QHBoxLayout;
        undoBtn = new QPushButton(QStringLiteral("↶ Undo"));
        redoBtn = new QPushButton(QStringLiteral("↷ Redo"));
        undoBtn->setToolTip(QStringLiteral("Ctrl+Z"));
        redoBtn->setToolTip(QStringLiteral("Ctrl+Shift+Z"));
        hb->addWidget(undoBtn);
        hb->addWidget(redoBtn);
        hv->addLayout(hb);
        history = new QListWidget;
        history->setMinimumHeight(120);
        history->setToolTip(QStringLiteral("Click a step to go back to it"));
        hv->addWidget(history, 1);
        side->addWidget(histBox, 1);

        auto *prevBox = new QGroupBox(QStringLiteral("Preview"));
        auto *pv = new QHBoxLayout(prevBox);
        auto *mcol = new QVBoxLayout;
        mcol->addWidget(new QLabel(QStringLiteral("Mask")));
        maskPreview = new QLabel;
        maskPreview->setFixedSize(112, 112);
        mcol->addWidget(maskPreview);
        auto *gcol = new QVBoxLayout;
        gcol->addWidget(new QLabel(QStringLiteral("In game")));
        gamePreview = new QLabel;
        gamePreview->setFixedSize(112, 112);
        gcol->addWidget(gamePreview);
        pv->addLayout(mcol);
        pv->addLayout(gcol);
        side->addWidget(prevBox);

        auto *ib = new QHBoxLayout;
        auto *invertBtn = new QPushButton(QStringLiteral("Invert"));
        auto *allBtn = new QPushButton(QStringLiteral("Select All"));
        auto *clearBtn = new QPushButton(QStringLiteral("Clear"));
        ib->addWidget(invertBtn);
        ib->addWidget(allBtn);
        ib->addWidget(clearBtn);
        side->addLayout(ib);
        auto *bb = new QDialogButtonBox(QDialogButtonBox::Apply | QDialogButtonBox::Cancel);
        side->addWidget(bb);
        auto *sideW = new QWidget;
        sideW->setLayout(side);
        sideW->setFixedWidth(300);
        body->addWidget(sideW);

        // wiring
        QObject::connect(tabs, &QTabBar::currentChanged, this, [this](int k) { showKind(k); });
        QObject::connect(group, &QButtonGroup::idClicked, this, [this](int id) { setTool(Tool(id)); });
        QObject::connect(viewBox, &QComboBox::currentIndexChanged, this, [this](int v) {
            canvas->view = v;
            canvas->update();
        });
        QObject::connect(zoomSlider, &QSlider::valueChanged, this, [this](int z) { canvas->setZoom(std::pow(2.0, z)); });
        for (QSlider *s : {tolerance, softness})
            QObject::connect(s, &QSlider::valueChanged, this, [this] {
                labels();
                adjustPick();
            });
        for (QSlider *s : {brushSize, brushStrength, brushHard})
            QObject::connect(s, &QSlider::valueChanged, this, [this] {
                labels();
                canvas->brushRadius = brushSize->value() / 2.0;
            });
        QObject::connect(undoBtn, &QPushButton::clicked, this, [this] { go(cur().at - 1); });
        QObject::connect(redoBtn, &QPushButton::clicked, this, [this] { go(cur().at + 1); });
        QObject::connect(history, &QListWidget::currentRowChanged, this, [this](int r) {
            if (!syncing && r >= 0) go(r);
        });
        QObject::connect(invertBtn, &QPushButton::clicked, this, [this] {
            QImage m = cur().mask;
            m.invertPixels();
            push(m, QStringLiteral("Invert"));
        });
        QObject::connect(allBtn, &QPushButton::clicked, this, [this] {
            QImage m = blank(tex.size());
            m.fill(255);
            push(m, QStringLiteral("Select All"));
        });
        QObject::connect(clearBtn, &QPushButton::clicked, this, [this] { push(blank(tex.size()), QStringLiteral("Clear")); });
        QObject::connect(bb->button(QDialogButtonBox::Apply), &QPushButton::clicked, this, [this] { apply(); });
        QObject::connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
        new QShortcut(QKeySequence::Undo, this, [this] { go(cur().at - 1); });
        new QShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+Z")), this, [this] { go(cur().at + 1); });
        new QShortcut(QKeySequence(QStringLiteral("Ctrl+Y")), this, [this] { go(cur().at + 1); });
        new QShortcut(QKeySequence(QStringLiteral("Ctrl+A")), this, [this] { allBtn_(); });
        new QShortcut(QKeySequence(QStringLiteral("Ctrl+I")), this, [this] {
            QImage m = cur().mask;
            m.invertPixels();
            push(m, QStringLiteral("Invert"));
        });
        new QShortcut(QKeySequence(QStringLiteral("Ctrl+D")), this, [this] { push(blank(tex.size()), QStringLiteral("Clear")); });
        const std::pair<const char *, Tool> keys[] = {{"M", Rect}, {"E", Ellipse}, {"L", Lasso}, {"I", Pick}, {"W", Wand}, {"B", Brush}, {"X", Eraser}};
        for (const auto &k : keys)
            new QShortcut(QKeySequence(QString::fromLatin1(k.first)), this, [this, group, t = k.second] {
                group->button(int(t))->setChecked(true);
                setTool(t);
            });

        canvas->shapeDone = [this](Tool t, Mode m, QPainterPath path) {
            const QImage s = shapeMask(tex.size(), path);
            QImage mask = m == Replace ? blank(tex.size()) : cur().mask;
            combine(mask, s, m == Replace ? Add : m);
            push(mask, QStringLiteral("%1 (%2)").arg(t == Rect ? QStringLiteral("Rectangle") : t == Ellipse ? QStringLiteral("Ellipse") : QStringLiteral("Lasso"), modeWord(m)));
        };
        canvas->clicked = [this](Mode m, QPoint at) {
            if (!tex.rect().contains(at)) return;
            if (canvas->tool == Pick) {
                pickAt(tex.pixel(at), m);
            } else {
                const QImage s = wand(tex, at, tolerance->value() / 100.0);
                QImage mask = m == Replace ? blank(tex.size()) : cur().mask;
                combine(mask, s, m == Replace ? Add : m);
                showSwatch(tex.pixel(at));
                push(mask, QStringLiteral("Magic Wand %1 (%2)").arg(colorName(tex.pixel(at)), modeWord(m)));
            }
        };
        canvas->stroke = [this](QPointF p, bool first, bool last) {
            Track &t = cur();
            if (first) {
                strokeBase = t.mask;
                strokeMask = t.mask;
                lastDab = p;
                dab(strokeMask, p, brushSize->value() / 2.0, brushStrength->value() / 100.0, brushHard->value() / 100.0, canvas->tool == Brush ? 255 : 0);
            } else {
                // dabs every quarter brush along the drag
                const double step = std::max(1.0, brushSize->value() / 8.0);
                const QPointF d = p - lastDab;
                const double len = std::hypot(d.x(), d.y());
                for (double s = step; s <= len; s += step)
                    dab(strokeMask, lastDab + d * (s / len), brushSize->value() / 2.0, brushStrength->value() / 100.0, brushHard->value() / 100.0,
                        canvas->tool == Brush ? 255 : 0);
                if (len >= step) lastDab = p;
            }
            t.mask = strokeMask; // shown live; the step is recorded on release
            canvas->mask = &t.mask;
            canvas->maskChanged();
            if (last) {
                t.mask = strokeBase;
                push(strokeMask, canvas->tool == Brush ? QStringLiteral("Brush stroke") : QStringLiteral("Eraser stroke"));
            }
        };

        // a texture that's big on screen starts zoomed out
        int z = 0;
        while (tex.width() * std::pow(2.0, z) > 900 && z > -3) --z;
        while (tex.width() * std::pow(2.0, z + 1) <= 520 && z < 4) ++z;
        zoomSlider->setValue(z);
        canvas->setZoom(std::pow(2.0, z));
        canvas->brushRadius = brushSize->value() / 2.0;
        labels();
        setTool(Rect);
        tabs->setCurrentIndex(std::clamp(startKind, 0, 2));
        showKind(std::clamp(startKind, 0, 2));
        resize(1120, 760);
    }

    // ---- developer aids (screenshots): act as a click or drag would
    void devPick(QPoint at, Mode m) { pickAt(tex.pixel(at), m); }
    void devShape(Tool t, QRectF box, Mode m) {
        setTool(t);
        QPainterPath path;
        if (t == Ellipse) path.addEllipse(box);
        else path.addRect(box);
        canvas->shapeDone(t, m, path);
    }
    void devStroke(Tool t, QPointF a, QPointF b) {
        setTool(t);
        canvas->stroke(a, true, false);
        canvas->stroke(b, false, false);
        canvas->stroke(b, false, true);
    }
    void devUndo() { go(cur().at - 1); }
    void devTab(int k) { tabs->setCurrentIndex(k); }
    void devApply() { apply(); }

private:
    QImage tex;
    Track tracks[3];
    int kind = 0;
    bool syncing = false;
    QTabBar *tabs;
    Canvas *canvas;
    QComboBox *viewBox;
    QLabel *legend, *hint, *swatch, *tolLbl, *softLbl, *sizeLbl2, *strLbl, *hardLbl, *maskPreview, *gamePreview;
    QSlider *zoomSlider, *tolerance, *softness, *brushSize, *brushStrength, *brushHard;
    QPushButton *undoBtn, *redoBtn;
    QListWidget *history;
    QImage strokeBase, strokeMask;
    QPointF lastDab;

    Track &cur() { return tracks[kind]; }

    static QString modeWord(Mode m) { return m == Add ? QStringLiteral("add") : m == Cut ? QStringLiteral("cut out") : QStringLiteral("new"); }
    static QString colorName(QRgb c) { return QColor(c).name().toUpper(); }

    void allBtn_() {
        QImage m = blank(tex.size());
        m.fill(255);
        push(m, QStringLiteral("Select All"));
    }

    void labels() {
        tolLbl->setText(QStringLiteral("%1%").arg(tolerance->value()));
        softLbl->setText(QStringLiteral("%1%").arg(softness->value()));
        sizeLbl2->setText(QStringLiteral("%1 px").arg(brushSize->value()));
        strLbl->setText(QStringLiteral("%1%").arg(brushStrength->value()));
        hardLbl->setText(QStringLiteral("%1%").arg(brushHard->value()));
    }

    void setTool(Tool t) {
        canvas->tool = t;
        canvas->setCursor(t == Brush || t == Eraser ? Qt::BlankCursor : Qt::CrossCursor);
        static const char *hints[] = {"Rectangle: drag to select · <b>Shift</b> adds · <b>Alt</b> cuts out",
                                      "Ellipse: drag to select · <b>Shift</b> adds · <b>Alt</b> cuts out",
                                      "Lasso: draw around an area · <b>Shift</b> adds · <b>Alt</b> cuts out",
                                      "Pick Color: click a color to select every pixel like it · <b>Shift</b> adds · <b>Alt</b> cuts out · "
                                      "Tolerance and Softness adjust the last pick",
                                      "Brush: paint onto the selection (Size, Strength and Hardness on the right)",
                                      "Eraser: paint the selection away",
                                      "Magic Wand: click to select the connected area of that color · <b>Shift</b> adds · <b>Alt</b> cuts out"};
        hint->setText(QString::fromUtf8(hints[int(t)]) + QStringLiteral(" · Ctrl+Z undoes"));
    }

    void showSwatch(QRgb c) {
        swatch->setText(QStringLiteral("<span style='background:%1'>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</span>&nbsp; %1").arg(colorName(c)));
    }

    void pickAt(QRgb c, Mode m) {
        Track &t = cur();
        QImage mask = m == Replace ? blank(tex.size()) : t.mask;
        combine(mask, byColor(tex, c, tolerance->value() / 100.0, softness->value() / 100.0), m == Replace ? Add : m);
        showSwatch(c);
        push(mask, QStringLiteral("Pick color %1 (%2)").arg(colorName(c), modeWord(m)));
        t.lastIsPick = true;
        t.pickColor = c;
        t.pickMode = m;
    }

    /// Tolerance / Softness moved: redo the last step if it was a color pick.
    void adjustPick() {
        Track &t = cur();
        if (!t.lastIsPick || t.at < 1 || t.at != int(t.states.size()) - 1) return;
        QImage mask = t.pickMode == Replace ? blank(tex.size()) : t.states[t.at - 1];
        combine(mask, byColor(tex, t.pickColor, tolerance->value() / 100.0, softness->value() / 100.0), t.pickMode == Replace ? Add : t.pickMode);
        t.states[t.at] = mask;
        t.mask = mask;
        refresh();
    }

    void push(const QImage &m, const QString &label) {
        Track &t = cur();
        // a new step drops the undone ones after it
        t.states.resize(t.at + 1);
        t.labels = t.labels.mid(0, t.at + 1);
        t.states.push_back(m);
        t.labels << label;
        // keep memory sane: at most 60 steps (the oldest go)
        while (t.states.size() > 61) {
            t.states.erase(t.states.begin());
            t.labels.removeFirst();
            t.labels[0] = QStringLiteral("(earlier steps)");
        }
        t.at = int(t.states.size()) - 1;
        t.mask = m;
        t.lastIsPick = false;
        touched[kind] = true;
        refresh();
    }

    void go(int i) {
        Track &t = cur();
        if (i < 0 || i >= int(t.states.size()) || i == t.at) return;
        t.at = i;
        t.mask = t.states[i];
        t.lastIsPick = false;
        touched[kind] = true;
        refresh();
    }

    void showKind(int k) {
        kind = k;
        static const char *legends[] = {"pink = reflects", "pink = glows", "pink = shines"};
        legend->setText(QString::fromLatin1(legends[k]));
        refresh();
    }

    void refresh() {
        Track &t = cur();
        canvas->mask = &t.mask;
        canvas->maskChanged();
        syncing = true;
        history->clear();
        for (int i = 0; i < t.labels.size(); ++i) {
            auto *it = new QListWidgetItem(t.labels[i]);
            if (i > t.at) {
                it->setForeground(palette().color(QPalette::Disabled, QPalette::Text));
                QFont f = it->font();
                f.setItalic(true);
                it->setFont(f);
            }
            history->addItem(it);
        }
        history->setCurrentRow(t.at);
        syncing = false;
        undoBtn->setEnabled(t.at > 0);
        redoBtn->setEnabled(t.at < int(t.states.size()) - 1);
        maskPreview->setPixmap(QPixmap::fromImage(t.mask.scaled(112, 112, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)));
        gamePreview->setPixmap(QPixmap::fromImage(inGame(tex, t.mask, kind, QSize(112, 112))));
    }

    void apply() {
        for (int k = 0; k < 3; ++k) {
            const QImage &m = tracks[k].mask;
            bool any = false;
            for (int y = 0; y < m.height() && !any; ++y) {
                const uchar *s = m.constScanLine(y);
                for (int x = 0; x < m.width(); ++x)
                    if (s[x]) {
                        any = true;
                        break;
                    }
            }
            result[k] = any ? m : QImage();
        }
        accept();
    }
};

/// A texture's three masks as they are on disk (null = none).
inline void load(const QString &imageFile, QImage out[3]) {
    for (int k = 0; k < 3; ++k) {
        const QString f = fileFor(imageFile, k);
        out[k] = QFileInfo::exists(f) ? QImage(f) : QImage();
    }
}

/// Write (or remove, for a null image) a texture's mask. False on failure.
inline bool save(const QString &imageFile, int kind, const QImage &mask) {
    const QString f = fileFor(imageFile, kind);
    if (mask.isNull()) return !QFileInfo::exists(f) || QFile::remove(f);
    return mask.convertToFormat(QImage::Format_Grayscale8).save(f, "PNG");
}

/// The base texture with the shine mask in its alpha ($basemapalphaphongmask).
inline QImage withShineAlpha(const QImage &rgba, const QString &imageFile) {
    const QImage m = QImage(fileFor(imageFile, Shine));
    if (m.isNull()) return rgba;
    const QImage g = m.convertToFormat(QImage::Format_Grayscale8).scaled(rgba.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QImage out = rgba.convertToFormat(QImage::Format_RGBA8888);
    for (int y = 0; y < out.height(); ++y) {
        uchar *o = out.scanLine(y);
        const uchar *s = g.constScanLine(y);
        for (int x = 0; x < out.width(); ++x) o[x * 4 + 3] = s[x];
    }
    return out;
}

} // namespace masks
