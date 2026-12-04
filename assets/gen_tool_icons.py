# Bonk T&C Edition tool icons, drawn in Towns & Cities' style: flat colour,
# isometric where it fits, every shape on a thick off-white "sticker" outline.
import os, sys
OUT = sys.argv[1]
W = '#f4f1ea'          # the sticker outline
CREAM, TAN, BROWN = '#ecdcb8', '#d9c8a4', '#b5824e'
WOOD = '#c98a4a'
TEAL, BLUE, SLATE = '#5cc8a8', '#6fb3e8', '#4f7290'
CORAL, GOLD, GREEN, GREY, DARK = '#ef6b5b', '#f2b33d', '#7fae5f', '#9aa0a8', '#3a3f47'

def s(d, fill, w=6, extra=''):
    """A sticker shape: an off-white outline under the coloured fill."""
    return (f'<path d="{d}" fill="{W}" stroke="{W}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round"/>'
            f'<path d="{d}" fill="{fill}" {extra}/>')
def line(d, col, w=3.5, extra=''):
    return (f'<path d="{d}" fill="none" stroke="{W}" stroke-width="{w + 4}" stroke-linejoin="round" stroke-linecap="round" {extra}/>'
            f'<path d="{d}" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round" {extra}/>')
def dashed(d, w=3.2):
    return f'<path d="{d}" fill="none" stroke="{W}" stroke-width="{w}" stroke-dasharray="6 4.5" stroke-linejoin="round" stroke-linecap="round"/>'
def rect(x, y, w, h):
    return f'M{x} {y} H{x+w} V{y+h} H{x} Z'
def cube(cx, top, r, h, cols=(CREAM, BROWN, TAN), outline=True):
    """Isometric cube: top diamond centred on cx, half-width r, height h."""
    t = f'M{cx} {top} L{cx+r} {top+r/2} L{cx} {top+r} L{cx-r} {top+r/2} Z'
    l = f'M{cx-r} {top+r/2} L{cx} {top+r} L{cx} {top+r+h} L{cx-r} {top+r/2+h} Z'
    rr = f'M{cx} {top+r} L{cx+r} {top+r/2} L{cx+r} {top+r/2+h} L{cx} {top+r+h} Z'
    whole = f'M{cx} {top} L{cx+r} {top+r/2} L{cx+r} {top+r/2+h} L{cx} {top+r+h} L{cx-r} {top+r/2+h} L{cx-r} {top+r/2} Z'
    o = f'<path d="{whole}" fill="{W}" stroke="{W}" stroke-width="6" stroke-linejoin="round"/>' if outline else ''
    return o + f'<path d="{t}" fill="{cols[0]}"/><path d="{l}" fill="{cols[1]}"/><path d="{rr}" fill="{cols[2]}"/>'
def plus(cx, cy, r=7):
    return (f'<circle cx="{cx}" cy="{cy}" r="{r+2.5}" fill="{W}"/><circle cx="{cx}" cy="{cy}" r="{r}" fill="{GOLD}"/>'
            f'<path d="M{cx-r*0.55} {cy} H{cx+r*0.55} M{cx} {cy-r*0.55} V{cy+r*0.55}" stroke="#ffffff" stroke-width="2.6" stroke-linecap="round"/>')
def x_mark(cx, cy, r=5):
    return line(f'M{cx-r} {cy-r} L{cx+r} {cy+r} M{cx+r} {cy-r} L{cx-r} {cy+r}', CORAL, 3.2)
POINTER = 'M20 8 L20 46 L29 37.5 L35.5 52 L42.5 49 L36 34.5 L48 34.5 Z'

icons = {}
icons['select'] = s(POINTER, BLUE) + f'<path d="M10 10 V20 M5 15 H15" stroke="{GOLD}" stroke-width="3.2" stroke-linecap="round"/>'
icons['block'] = cube(30, 8, 22, 22) + plus(51, 50)
icons['vertex'] = (s('M14 18 L50 12 L44 46 L10 50 Z', TAN) +
    ''.join(f'<rect x="{x}" y="{y}" width="11" height="11" rx="2" fill="{W}"/><rect x="{x+2}" y="{y+2}" width="7" height="7" rx="1.2" fill="{GOLD}"/>'
            for x, y in [(8.5, 12.5), (44.5, 6.5), (38.5, 40.5), (4.5, 44.5)]))
HALF_L, HALF_R = 'M10 14 L40 14 L16 50 L10 50 Z', 'M48 14 L54 14 L54 50 L24 50 Z'
CUT = line('M51 3 L13 61', CORAL, 2.6, 'stroke-dasharray="5 4"')
GHOST = lambda d: f'<path d="{d}" fill="{W}" fill-opacity="0.12" stroke="{W}" stroke-opacity="0.7" stroke-width="2.5" stroke-dasharray="3.5 3" stroke-linejoin="round"/>'
icons['bisect-split'] = s(HALF_L, CREAM) + s(HALF_R, BLUE) + CUT
icons['bisect-delete'] = s(HALF_L, CREAM) + GHOST(HALF_R) + x_mark(45, 34) + CUT
icons['bisect-delete-larger'] = GHOST(HALF_L) + x_mark(20, 30) + s(HALF_R, CREAM) + CUT
BOX = dashed(rect(6, 6, 52, 52))
icons['box-enter'] = BOX + line('M44 18 V38 H20 M28 30 L20 38 L28 46', BLUE, 4)
icons['box-instant'] = BOX + s('M36 14 L22 34 L32 34 L28 50 L42 28 L32 28 Z', GOLD, 5)
icons['box-inside'] = dashed(rect(7, 7, 50, 50)) + cube(32, 18, 13, 12)
icons['box-touch'] = dashed(rect(6, 6, 36, 36)) + cube(44, 26, 13, 12)
icons['car'] = (s('M4 34 L60 34 L60 44 L4 44 Z', CORAL) + s('M42 27 L57 29 L60 34 L42 34 Z', CORAL) +
    line('M18 34 L20 14 L42 14 L46 30', '#e9e4da', 3) +
    f'<rect x="24" y="24" width="14" height="10" rx="2" fill="{DARK}"/>' +
    ''.join(f'<circle cx="{c}" cy="47" r="10" fill="{W}"/><circle cx="{c}" cy="47" r="7.5" fill="{DARK}"/><circle cx="{c}" cy="47" r="2.8" fill="{GREY}"/>' for c in (16, 48)))
MANNEQUIN = [(25, 4, 12, 12), (21, 19, 20, 21), (13, 20, 6, 18), (43, 20, 6, 18), (22, 42, 8, 18), (32, 42, 8, 18)]
icons['mannequin'] = (''.join(f'<rect x="{x-3}" y="{y-3}" width="{w+6}" height="{h+6}" rx="4" fill="{W}"/>' for x, y, w, h in MANNEQUIN) +
    ''.join(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="2" fill="{BLUE}"/>' for x, y, w, h in MANNEQUIN) +
    f'<rect x="31" y="8" width="8" height="3.5" rx="1.5" fill="{DARK}"/>')
TILE = 'M32 10 L62 25 L32 40 L2 25 Z'
SLAB = 'M2 25 L32 40 L62 25 L62 31 L32 46 L2 31 Z'
def iso(u, v):  # a point on the tile, u and v from 0 to 1
    return (32 + (u - v) * 30, 10 + (u + v) * 15)
def gl(u0, v0, u1, v1):
    (x0, y0), (x1, y1) = iso(u0, v0), iso(u1, v1)
    return f'M{x0:.1f} {y0:.1f} L{x1:.1f} {y1:.1f}'
icons['grid'] = (f'<path d="M2 25 L32 10 L62 25 L62 31 L32 46 L2 31 Z" fill="{W}" stroke="{W}" stroke-width="6" stroke-linejoin="round"/>'
    f'<path d="{TILE}" fill="{CREAM}"/><path d="{SLAB}" fill="{TAN}"/>'
    f'<g stroke="{BLUE}" stroke-width="1.3" stroke-linecap="round">' + ''.join(f'<path d="{gl(t, 0, t, 1)}"/><path d="{gl(0, t, 1, t)}"/>' for t in (0.25, 0.75)) + '</g>'
    f'<g stroke="{BLUE}" stroke-width="2.8" stroke-linecap="round"><path d="{gl(0.5, 0, 0.5, 1)}"/><path d="{gl(0, 0.5, 1, 0.5)}"/></g>'
    + '<g fill="#ffffff">' + ''.join(f'<circle cx="{iso(u, v)[0]:.1f}" cy="{iso(u, v)[1]:.1f}" r="2"/>' for u, v in [(0.5, 0.5), (0, 0.5), (0.5, 0), (1, 0.5), (0.5, 1)]) + '</g>'
    + f'<path d="M14 52 H50 M14 48 V56 M50 48 V56" stroke="{W}" stroke-width="2.6" stroke-linecap="round"/>')
icons['walls'] = (f'<path d="M6 42 L6 16 L32 3 L58 16 L58 42 L32 55 Z" fill="{W}" stroke="{W}" stroke-width="6" stroke-linejoin="round"/>'
    f'<path d="M6 42 L32 29 L58 42 L32 55 Z" fill="{CREAM}"/>'
    f'<path d="M6 42 L6 16 L32 3 L32 29 Z" fill="{BROWN}"/>'
    f'<path d="M32 29 L32 3 L58 16 L58 42 Z" fill="#e3d5b8"/>'
    f'<path d="M6 16 L32 3 L58 16" fill="none" stroke="{W}" stroke-width="3" stroke-linejoin="round"/>'
    f'<path d="M32 3 V29" stroke="#00000022" stroke-width="1"/>'
    + '<g fill="#ffffff">' + ''.join(f'<circle cx="{x}" cy="{y}" r="2.6"/>' for x, y in [(6, 42), (32, 29), (58, 42)]) + '</g>')
FRONT = '#6bed8c'
icons['origin'] = (f'<path d="M32 12 L62 27 L32 42 L2 27 Z" fill="{W}" stroke="{W}" stroke-width="6" stroke-linejoin="round"/>'
    f'<path d="M32 12 L62 27 L32 42 L2 27 Z" fill="{CREAM}"/>'
    + line('M32 27 L32 6', BLUE, 3) +
    s('M30 26 L35 30 L22 46 L27 49 L12 56 L15 41 L19 44 Z', FRONT, 5) +
    f'<circle cx="32" cy="27" r="7.5" fill="{W}"/><circle cx="32" cy="27" r="4.8" fill="{GOLD}"/>')
icons['face'] = (cube(29, 6, 20, 22, (CREAM, BROWN, TEAL)) +
    s('M41 33 L41 57 L46.5 51.5 L50.5 60 L54.5 58 L50.5 49.5 L58 49.5 Z', '#ffffff', 5, f'stroke="{DARK}" stroke-width="1.4" stroke-linejoin="round"'))
CHECK = [(15, 15), (37.7, 15), (26.3, 26.3), (15, 37.7), (37.7, 37.7)]
icons['texture'] = ('<g transform="rotate(-12 32 32)">' + s('M12 12 H52 V52 H12 Z', CREAM, 6, '') +
    ''.join(f'<rect x="{x}" y="{y}" width="11.3" height="11.3" fill="{WOOD}"/>' for x, y in CHECK) + '</g>')
icons['ignore-groups'] = (f'<rect x="7" y="9" width="42" height="36" rx="4" fill="none" stroke="{W}" stroke-opacity="0.8" stroke-width="3" stroke-dasharray="6 4.5"/>' +
    s(rect(15, 17, 13, 13), TAN) + s(rect(30, 28, 24, 24), GOLD))
icons['axis-lock'] = (line('M6 46 L58 46 M14 39 L6 46 L14 53 M50 39 L58 46 L50 53', BLUE, 3.5) +
    line('M26 20 V14 A6 6 0 0 1 38 14 V20', GREY, 3.2) + s(rect(21, 19, 22, 17), GOLD, 5) +
    f'<circle cx="32" cy="26.5" r="2.4" fill="{DARK}"/><rect x="31" y="27" width="2" height="5" fill="{DARK}"/>')
BLOCKS = [(8, 26, 22, 30), (30, 34, 26, 22), (18, 8, 28, 18)]
icons['collision-solid'] = ''.join(s(rect(*b), c, 5) for b, c in zip(BLOCKS, [CORAL, BLUE, GREEN]))
icons['collision-ghost'] = ''.join(f'<path d="{rect(*b)}" fill="#ff8f29" fill-opacity="0.3" stroke="#ffb066" stroke-width="3" stroke-linejoin="round" stroke-dasharray="5 3.5"/>' for b in BLOCKS)
icons['overlap'] = s(rect(8, 8, 32, 32), CREAM) + s(rect(24, 24, 32, 32), BLUE) + f'<rect x="24" y="24" width="16" height="16" fill="{CORAL}"/>'
# the paint cursor: its tip stays at the bottom left (the cursor's hot spot)
icons['paint-cursor'] = (s('M58 6 L36 30 L42 36 L60 10 Z', WOOD, 5) + s('M34 28 L44 38 L40 42 L30 32 Z', GREY, 5) +
    s('M30 32 L40 42 C34 50 24 56 10 58 C14 46 20 38 30 32 Z', '#ff7eb6', 5))

head = ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64" width="64" height="64">\n'
        '  <!-- SPDX-License-Identifier: GPL-3.0-or-later -->\n'
        '  <!-- Towns & Cities style: flat colour on an off-white sticker outline (assets/gen_tool_icons.py) -->\n')
for name, body in icons.items():
    with open(os.path.join(OUT, name + '.svg'), 'w') as f:
        f.write(head + '  ' + body + '\n</svg>\n')
print(len(icons), 'icons')
