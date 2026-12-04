#!/usr/bin/env python3
"""Towns & Cities windows and doors as Bonk prefabs.
Reads openings.json (dumped from the addon's walls/sh_walls.lua by dump.lua)
and the addon's own door / trim / glass textures (png/), writes the prefab set
into OUT: Doors/*.bpfab, Windows/*.bpfab (+ .json) and _shared.textures/."""
import json, os, sys, random, shutil
from PIL import Image, ImageDraw, ImageFilter

OUT = sys.argv[1]
D = json.load(open('openings.json'))
BACK = D['back']
TEX = os.path.join(OUT, '_shared.textures', 'towns_cities')
shutil.rmtree(OUT, ignore_errors=True)
os.makedirs(TEX)
K = 'towns_cities/'

def sidecar(name, **kv):
    with open(os.path.join(TEX, name + '.bonkmat'), 'w') as f:
        f.write('// Bonk! material properties for %s.png\n"BonkMaterial"\n{\n' % name)
        for k, v in kv.items(): f.write('\t"%s" "%s"\n' % (k, v))
        f.write('}\n')

def save(im, name, **kv):
    im.save(os.path.join(TEX, name + '.png'), optimize=True)
    if kv: sidecar(name, **kv)

WOODKV = dict(surfaceprop='wood', phong=1, phongboost=0.6, phongexp=18)
# --- the addon's own textures
save(Image.open('png/sthc_trim.png').convert('RGB'), 'trim', surfaceprop='plaster', phong=1, phongboost=0.7, phongexp=16)
save(Image.open('png/sthc_glass.png').convert('RGBA'), 'glass', surfaceprop='glass', transparency=2, nocull=1, envmap=1, envtint=0.3, phong=1, phongboost=3, phongexp=90, preset='glass')
save(Image.open('png/sthc_door_knob.png').convert('RGB'), 'knob', surfaceprop='metal', phong=1, phongboost=2, phongexp=20)
save(Image.open('png/garage_section.png').convert('RGB'), 'garage_section', surfaceprop='metal', phong=1, phongboost=2, phongexp=28)
save(Image.new('RGB', (16, 16), (62, 64, 68)), 'frame_dark', surfaceprop='metal', phong=1, phongboost=1.5, phongexp=24)
save(Image.new('RGB', (16, 16), (175, 178, 182)), 'handle_metal', surfaceprop='metal', phong=1, phongboost=2, phongexp=28)
OWN = ['oak_shaker', 'mahogany_craftsman', 'navy_front', 'red_glass_panel', 'farmhouse_plank', 'c17_green', 'c17_brown', 'c17_metal']
for n in OWN:
    im = Image.open('png/%s.png' % n).convert('RGBA')
    bg = Image.new('RGBA', im.size, (20, 22, 26, 255)); bg.alpha_composite(im)
    save(bg.convert('RGB'), 'door_' + n, **(WOODKV if 'metal' not in n else dict(surfaceprop='metal', phong=1, phongboost=1.2, phongexp=20)))

# --- painted stand-ins for the door pictures that live in the Workshop packs
Wd, Hd = 256, 512
def bevel(d, box, base, depth=1.0):
    x0, y0, x1, y1 = box
    dk = tuple(int(c * (1 - 0.28 * depth)) for c in base); lt = tuple(min(255, int(c * (1 + 0.10 * depth) + 6)) for c in base)
    mid = tuple(int(c * (1 - 0.06 * depth)) for c in base)
    d.rectangle(box, fill=mid)
    for i in range(4):
        d.line([(x0 + i, y0 + i), (x1 - i, y0 + i)], fill=dk); d.line([(x0 + i, y0 + i), (x0 + i, y1 - i)], fill=dk)
        d.line([(x0 + i, y1 - i), (x1 - i, y1 - i)], fill=lt); d.line([(x1 - i, y0 + i), (x1 - i, y1 - i)], fill=lt)
    d.rectangle((x0 + 12, y0 + 12, x1 - 12, y1 - 12), fill=tuple(min(255, int(c * 1.02)) for c in base))
    for i in range(2):
        d.line([(x0 + 12 + i, y0 + 12 + i), (x1 - 12 - i, y0 + 12 + i)], fill=lt); d.line([(x0 + 12 + i, y0 + 12 + i), (x0 + 12 + i, y1 - 12 - i)], fill=lt)
        d.line([(x0 + 12 + i, y1 - 12 - i), (x1 - 12 - i, y1 - 12 - i)], fill=dk); d.line([(x1 - 12 - i, y0 + 12 + i), (x1 - 12 - i, y1 - 12 - i)], fill=dk)
def knob(d, col=(196, 164, 92)):
    d.ellipse((222, 300, 244, 322), fill=tuple(int(c * 0.6) for c in col)); d.ellipse((225, 303, 241, 319), fill=col)
    d.ellipse((229, 306, 235, 312), fill=tuple(min(255, c + 50) for c in col))
def noise(im, amt, seed):
    r = random.Random(seed); px = im.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            n = r.randint(-amt, amt); p = px[x, y]; px[x, y] = tuple(max(0, min(255, c + n)) for c in p)
    return im
def sixpanel(base, seed, arched=False):
    im = Image.new('RGB', (Wd, Hd), base); d = ImageDraw.Draw(im)
    rows = [(34, 124), (146, 304), (326, 480)]
    for (y0, y1) in rows:
        for (x0, x1) in ((30, 118), (138, 226)): bevel(d, (x0, y0, x1, y1), base)
    if arched:   # two arched top panels: round the top corners off with the door colour
        for (x0, x1) in ((30, 118), (138, 226)):
            m = Image.new('L', (x1 - x0 + 1, 46), 255); md = ImageDraw.Draw(m)
            md.pieslice((0, 0, x1 - x0, 90), 180, 360, fill=0)
            im.paste(Image.new('RGB', m.size, base), (x0, 34), m)
            d.arc((x0, 34, x1, 124), 180, 360, fill=tuple(int(c * 0.72) for c in base), width=4)
    d.rectangle((0, 0, Wd - 1, Hd - 1), outline=tuple(int(c * 0.8) for c in base))
    knob(d)
    return noise(im, 3, seed)
PAINT = dict(surfaceprop='wood', phong=1, phongboost=0.5, phongexp=14)
save(sixpanel((150, 153, 156), 1), 'door_sixpanel_gray', **PAINT)
save(sixpanel((236, 236, 230), 2), 'door_sixpanel_white', **PAINT)
save(sixpanel((44, 44, 48), 3), 'door_sixpanel_black', **PAINT)
save(sixpanel((226, 220, 204), 4, arched=True), 'door_arched', **PAINT)

# --- the built wood doors (flush / panel / glass layouts) in the three woods
grain = Image.open('png/sthc_door_wood.png').convert('L').resize((Wd, Hd), Image.LANCZOS)
WOODS = {'walnut': (112, 74, 48), 'cherry': (168, 84, 52), 'grey': (126, 122, 118)}
def wood_im(col, rot=False):
    g = grain.rotate(90, expand=True).resize((Wd, Hd)) if rot else grain
    avg = sum(g.getdata()) / (Wd * Hd)
    return Image.merge('RGB', [g.point(lambda v, c=c: max(0, min(255, int(c * (0.55 + 0.45 * v / avg))))) for c in col])
def layout_im(name, wood):
    L = D['layouts'][name]; col = WOODS[wood]
    im = wood_im(col); d = ImageDraw.Draw(im)
    st = L.get('stile', 0)
    if st > 0:
        horiz = wood_im(col, True)
        for r in L['rails']: im.paste(horiz.crop((st, r[0], Wd - st, r[1])), (st, r[0]))
        for r in L['rails']:
            if r[0] > 0: d.line([(st, r[0]), (Wd - st, r[0])], fill=(0, 0, 0))
            if r[1] < Hd: d.line([(st, r[1] - 1), (Wd - st, r[1] - 1)], fill=(0, 0, 0))
        d.line([(st, 0), (st, Hd)], fill=tuple(int(c * 0.5) for c in col)); d.line([(Wd - st, 0), (Wd - st, Hd)], fill=tuple(int(c * 0.5) for c in col))
        for p in L['panels']:
            sub = im.crop(tuple(p)); sub = sub.point(lambda v: int(v * 0.86)); im.paste(sub, (p[0], p[1]))
            for i in range(3):
                d.line([(p[0] + i, p[1] + i), (p[2] - i, p[1] + i)], fill=tuple(int(c * 0.42) for c in col)); d.line([(p[0] + i, p[1] + i), (p[0] + i, p[3] - i)], fill=tuple(int(c * 0.42) for c in col))
                d.line([(p[0] + i, p[3] - i), (p[2] - i, p[3] - i)], fill=tuple(min(255, int(c * 1.25)) for c in col)); d.line([(p[2] - i, p[1] + i), (p[2] - i, p[3] - i)], fill=tuple(min(255, int(c * 1.25)) for c in col))
    return im
for lay in ('flush', 'panel', 'glass'):
    for w in WOODS: save(layout_im(lay, w), 'door_%s_%s' % (lay, w), **WOODKV)

# ------------------------------------------------------------------ brushes
def num(v):
    s = ('%.4f' % v).rstrip('0').rstrip('.')
    return '0' if s in ('-0', '') else s

class Fab:
    def __init__(self, name):
        self.name, self.brushes, self.lo = name, [], 1e9
    def box(self, mn, mx, mat, tex=None, color=(0.8, 0.8, 0.8)):
        """tex: None (world default) or f(normal_axis) -> 't' string or None"""
        x0, y0, z0 = [min(a, b) for a, b in zip(mn, mx)]; x1, y1, z1 = [max(a, b) for a, b in zip(mn, mx)]
        if x1 - x0 < 1e-4 or y1 - y0 < 1e-4 or z1 - z0 < 1e-4: return
        self.lo = min(self.lo, z0)
        v = [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0), (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)]
        # outward faces, counter-clockwise seen from outside: (indices, axis)
        faces = [((0, 3, 2, 1), 2), ((4, 5, 6, 7), 2), ((0, 1, 5, 4), 1), ((2, 3, 7, 6), 1), ((1, 2, 6, 5), 0), ((3, 0, 4, 7), 0)]
        self.brushes.append((v, faces, mat, tex, color))
    def text(self):
        o = ['// Bonk! Model Prop-inator! clipboard', '"BonkModel"', '{', '\t"format"\t"3"', '\t"clipboard"\t"1"', '\t"source_textures"\t""',
             '\t"group"', '\t{', '\t\t"id"\t"1"', '\t\t"name"\t"%s"' % self.name.replace('"', "'"), '\t}']
        for i, (v, faces, mat, tex, color) in enumerate(self.brushes):
            o += ['\t"brush"', '\t{', '\t\t"id"\t"%d"' % (i + 1), '\t\t"layer"\t"1"', '\t\t"group"\t"1"',
                  '\t\t"color"\t"%s %s %s"' % tuple(num(c) for c in color), '\t\t"rotation"\t"0 0 0"']
            o += ['\t\t"v"\t"%s %s %s"' % tuple(num(c) for c in p) for p in v]
            for idx, axis in faces:
                o.append('\t\t"f"\t"%s"' % ' '.join(map(str, idx)))
                o.append('\t\t"mat"\t"%s"' % mat)
                t = tex(axis) if tex else None
                if t: o.append('\t\t"t"\t"%s"' % t)
            o.append('\t}')
        o.append('}')
        return '\n'.join(o) + '\n'
    def write(self, folder):
        d = os.path.join(OUT, folder); os.makedirs(d, exist_ok=True)
        base = os.path.join(d, self.name)
        open(base + '.bpfab', 'w').write(self.text())
        json.dump({'lift': round(self.lo, 3), 'format': 1}, open(base + '.json', 'w'))

TRIM, GLASS = K + 'trim', K + 'glass'
C_TRIM, C_GLASS, C_DOOR, C_METAL = (0.92, 0.92, 0.9), (0.55, 0.75, 0.9), (0.7, 0.5, 0.3), (0.75, 0.7, 0.5)

def picture_map(px, pz, sx, w, h, S, T):
    """The whole door picture (256 x 512) across a leaf: u = 0 at the hinge side
    .. 1 at the free edge (times the style's S, T), top of the picture at the top."""
    span = w + BACK
    ku = Wd * S * sx / span                       # texels per unit along +X
    su = Wd * (S * (-px * sx + BACK) / span + T)
    ax, sc = ('1 0 0', 1 / ku) if ku > 0 else ('-1 0 0', -1 / ku)
    sv = Hd * (1 + pz / h)
    def tex(axis):
        if axis != 1: return None
        return '%s %s 0 0 -1 %s %s %s 0' % (ax, num(su), num(sv), num(sc), num(h / Hd))
    return tex

def leaf(fab, e, i, lf, mat, uv):
    (px, py, pz), yaw = lf[0], lf[1]
    sx = 1 if yaw == 0 else -1
    w, h, t = e['leafSize']; ht = t / 2
    X = lambda lx: px + sx * lx
    tex = picture_map(px, pz, sx, w, h, uv[0], uv[1])
    lites = [l for l in (e.get('lites') or [[]] * 9)[i]] if e.get('lites') else []
    xs = sorted(set([-BACK, w] + [c for l in lites for c in l[:2]])); zs = sorted(set([0, h] + [c for l in lites for c in l[2:]]))
    def glassy(cx, cz): return any(l[0] < cx < l[1] and l[2] < cz < l[3] for l in lites)
    rows = []
    for j in range(len(zs) - 1):
        runs, cur = [], None
        for k in range(len(xs) - 1):
            g = glassy((xs[k] + xs[k + 1]) / 2, (zs[j] + zs[j + 1]) / 2)
            if g: cur = None; continue
            if cur: cur[1] = xs[k + 1]
            else: cur = [xs[k], xs[k + 1]]; runs.append(cur)
        rows.append((zs[j], zs[j + 1], [tuple(r) for r in runs]))
    merged = []      # [x0, x1, z0, z1], rows with the same run joined upwards
    for z0, z1, runs in rows:
        for r in runs:
            for m in merged:
                if m[0] == r[0] and m[1] == r[1] and abs(m[3] - z0) < 1e-6: m[3] = z1; break
            else: merged.append([r[0], r[1], z0, z1])
    for m in merged: fab.box((X(m[0]), py - ht, pz + m[2]), (X(m[1]), py + ht, pz + m[3]), mat, tex, C_DOOR)
    for l in lites: fab.box((X(l[0]), py - 0.15, pz + l[2]), (X(l[1]), py + 0.15, pz + l[3]), GLASS, None, C_GLASS)
    for kb in (e.get('knob') or []):
        fab.box((X(kb[0][0]), py + kb[0][1], pz + kb[0][2]), (X(kb[1][0]), py + kb[1][1], pz + kb[1][2]), K + 'knob', None, C_METAL)

def framed_leaf(fab, e, lf, fr, handle):
    (px, py, pz), yaw = lf[0], lf[1]
    sx = 1 if yaw == 0 else -1
    w, h, t = e['leafSize']; ht = t / 2; b = -BACK
    def box(mat, x0, y0, z0, x1, y1, z1, col):
        fab.box((px + sx * x0, py + sx * y0, pz + z0), (px + sx * x1, py + sx * y1, pz + z1), mat, None, col)
    S = min(fr.get('stile', 3), (w + BACK) / 4); T = min(fr.get('top', S), h / 4); B = min(fr.get('bottom', S), h / 4)
    F, C = K + 'frame_dark', (0.3, 0.3, 0.32)
    box(F, b, -ht, 0, b + S, ht, h, C); box(F, w - S, -ht, 0, w, ht, h, C)
    box(F, b + S, -ht, h - T, w - S, ht, h, C); box(F, b + S, -ht, 0, w - S, ht, B, C)
    box(GLASS, b + S, -0.3, B, w - S, 0.3, h - T, C_GLASS)
    if handle:
        hx, hz0, hz1 = w - S / 2, min(h * 0.3, 30), min(h * 0.62, 62)
        M, CM = K + 'handle_metal', (0.7, 0.7, 0.72)
        def bar(sy):
            f, o = sy * ht, sy * (ht + 2.2)
            box(M, hx - 0.45, min(o, o - sy * 0.9), hz0, hx + 0.45, max(o, o - sy * 0.9), hz1, CM)
            box(M, hx - 0.3, min(f, o - sy * 0.9), hz0 + 2, hx + 0.3, max(f, o - sy * 0.9), hz0 + 3, CM)
            box(M, hx - 0.3, min(f, o - sy * 0.9), hz1 - 3, hx + 0.3, max(f, o - sy * 0.9), hz1 - 2, CM)
        bar(-1)
        if handle == 'bar': bar(1)
        else: box(M, hx - 0.5, ht, hz0, hx + 0.5, ht + 0.15, hz1, CM)

PACK = {'house_textures/fixtures/door_a': 'door_sixpanel_gray', 'buildingspack_enhanced/interior/door_a': 'door_sixpanel_white',
        'buildingspack_enhanced/interior/door_b': 'door_sixpanel_black', 'house_textures/fixtures/door_b': 'door_arched'}
count = {'Doors': 0, 'Windows': 0}
standins = []
for e in D['items']:
    d = e['def']; fab = Fab(d['name'])
    for b in e['casing']: fab.box(b[0], b[1], TRIM, None, C_TRIM)
    for b in e['mullions']: fab.box(b[0], b[1], TRIM, None, C_TRIM)
    if d.get('glass'):
        fab.box((d['x0'], -0.25, d['z0']), (d['x1'], 0.25, d['z1']), GLASS, None, C_GLASS)
    if d.get('garage'):
        (px, py, pz) = e['leaves'][0][0]; w, h, t = e['leafSize']; n = D['garage']['sections']; ph = h / n
        U = max(1, round(w / 30)) / 8
        def gtex(axis, px=px, pz=pz, w=w, ph=ph, U=U):
            if axis != 1: return None
            return '1 0 0 %s 0 0 -1 %s %s %s 0' % (num(-px * 512 * U / w), num(pz * 64 / ph), num(w / (512 * U)), num(ph / 64))
        for s in range(n):
            fab.box((px, py - t / 2, pz + s * ph), (px + w, py + t / 2, pz + (s + 1) * ph), K + 'garage_section', gtex, (0.85, 0.85, 0.85))
        hz = pz + ph * 0.35
        for sg in (1, -1):
            fab.box((px + w / 2 - 5, py + sg * t / 2, hz - 0.9), (px + w / 2 + 5, py + sg * (t / 2 + 1.2), hz + 0.9), K + 'knob', None, C_METAL)
    elif d.get('isDoor'):
        s = e.get('style') or {}
        for i, lf in enumerate(e['leaves']):
            if s.get('frame'):
                framed_leaf(fab, e, lf, s['frame'], None if (len(lf) > 4 and lf[4] == 'fixed') else 'flush')
                continue
            uv = e['uv'][i]
            if s.get('layout'): mat, uv = 'door_%s_%s' % (s['layout'], s['wood']), (1, 0)
            elif s.get('tex', '').startswith('models/st_homeconstruct/doors/'): mat = 'door_' + s['tex'].rsplit('/', 1)[1]
            else:
                mat, uv = PACK[s['tex']], (1, 0)
                if i == 0: standins.append(d['name'])
            assert os.path.exists(os.path.join(TEX, mat + '.png')), mat
            leaf(fab, e, i, lf, K + mat, uv)
    folder = 'Windows' if d['cat'] == 'windows' else 'Doors'
    fab.write(folder); count[folder] += 1
print(count, 'stand-in pictures:', standins)
