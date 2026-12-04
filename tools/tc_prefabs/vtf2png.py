import struct, sys, os, glob
from PIL import Image
def decode(f):
    b = open(f, 'rb').read()
    w, h = struct.unpack_from('<HH', b, 16)
    fmt = struct.unpack_from('<i', b, 52)[0]
    bpp = 4 if fmt == 0 else 3
    data = b[-w * h * bpp:]
    if fmt == 0: return Image.frombytes('RGBA', (w, h), data)
    return Image.frombytes('RGB', (w, h), data, 'raw', 'BGR')
if __name__ == '__main__':
    os.makedirs('png', exist_ok=True)
    for f in sorted(glob.glob('vtf/*.vtf')):
        decode(f).save('png/' + os.path.basename(f)[:-4] + '.png')
    ims = [Image.open(p).convert('RGBA') for p in sorted(glob.glob('png/*.png'))]
    sheet = Image.new('RGBA', (140 * len(ims), 270), (255, 0, 255, 255))
    for i, im in enumerate(ims):
        im.thumbnail((128, 256)); sheet.alpha_composite(im, (i * 140 + 6, 6))
    sheet.save('sheet.png'); print(sorted(glob.glob('png/*.png')))
