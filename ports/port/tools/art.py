"""The ports' art, made from port/data/art: CvS Pro's logo and icon, and background.png (Capcom's blue, SNK's gold) for
the setup screens' ground.

usage: art.py KIND OUT

KIND             OUT
win-ico          the Windows icon: 16, 24, 32, 48 and 64 as bitmaps, 256 as a PNG
png256           the icon as a 256x256 PNG (the Linux AppImage's)
c-logo           the logo, 112 high, as a C header for the setup screens (port/sdl/front_art.c)
c-ground-WxH     background.png fitted to W by H, as a C header for their ground (port/sdl/front_ground.c)
"""
import os
import struct
import sys
import zlib

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'data', 'art')

BACK = (0x20, 0x18, 0x30)


def png_read(path):
    """an 8-bit RGBA PNG's width, height and rows of R, G, B, A bytes"""
    d = open(path, 'rb').read()
    i, idat = 8, b''
    while i < len(d):
        n, t = struct.unpack_from('>I4s', d, i)
        if t == b'IHDR':
            w, h, depth, kind, _, _, lace = struct.unpack_from('>IIBBBBB', d, i + 8)
            assert depth == 8 and kind == 6 and not lace, path
        elif t == b'IDAT':
            idat += d[i + 8:i + 8 + n]
        i += 12 + n
    raw, stride, rows = zlib.decompress(idat), w * 4, []
    prev = bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a = line[x - 4] if x >= 4 else 0
            b = prev[x]
            c = prev[x - 4] if x >= 4 else 0
            if f == 1:
                line[x] = (line[x] + a) & 255
            elif f == 2:
                line[x] = (line[x] + b) & 255
            elif f == 3:
                line[x] = (line[x] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    return w, h, rows


def png_bytes(w, h, px):
    """px: w*h (R, G, B, A) tuples"""
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        for r, g, b, a in px[y * w:(y + 1) * w]:
            raw += bytes((r, g, b, a))

    def chunk(t, b):
        return struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b) & 0xFFFFFFFF)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
            chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))


def premultiplied(path):
    w, h, rows = png_read(path)
    px = []
    for line in rows:
        for x in range(w):
            r, g, b, a = line[x * 4:x * 4 + 4]
            px.append((r * a / 255, g * a / 255, b * a / 255, a / 1.0))
    return w, h, px


def resize(w, h, px, nw, nh):
    """premultiplied pixels to nw by nh: each new pixel the mean of the old ones it covers (bilinear when larger)"""
    def weights(n, nn):
        out, s = [], n / nn
        for i in range(nn):
            if s >= 1:
                a, b, ws = i * s, (i + 1) * s, []
                for j in range(int(a), min(n, int(b) + 1)):
                    c = min(b, j + 1) - max(a, j)
                    if c > 0:
                        ws.append((j, c / s))
            else:
                p = max(0.0, min(n - 1.0, (i + 0.5) * s - 0.5))
                j = min(int(p), n - 2)
                ws = [(j, 1 - (p - j)), (j + 1, p - j)]
            out.append(ws)
        return out
    wx, wy = weights(w, nw), weights(h, nh)
    rows = []
    for y in range(h):
        line = px[y * w:(y + 1) * w]
        rows.append([tuple(sum(line[j][k] * c for j, c in ws) for k in range(4)) for ws in wx])
    out = []
    for ws in wy:
        for x in range(nw):
            out.append(tuple(sum(rows[j][x][k] * c for j, c in ws) for k in range(4)))
    return out


def over(base, w, layer, lw, lh, x0, y0):
    """premultiplied layer laid on premultiplied base at x0, y0"""
    for y in range(lh):
        for x in range(lw):
            r, g, b, a = layer[y * lw + x]
            if a <= 0:
                continue
            i = (y0 + y) * w + x0 + x
            k = 1 - a / 255
            br, bg, bb, ba = base[i]
            base[i] = (r + br * k, g + bg * k, b + bb * k, a + ba * k)


def unpremultiplied(px):
    out = []
    for r, g, b, a in px:
        if a <= 0:
            out.append((0, 0, 0, 0))
        else:
            out.append(tuple(max(0, min(255, round(v * 255 / a))) for v in (r, g, b)) + (max(0, min(255, round(a))),))
    return out


def background(w, h):
    """background.png fitted to w by h whole (its words stand near its edges), opaque"""
    bw, bh, px = premultiplied(os.path.join(ART, 'background.png'))
    return [(r * 255 / a, g * 255 / a, b * 255 / a, 255) if a else (0, 0, 0, 255) for r, g, b, a in resize(bw, bh, px, w, h)]


def c_ground(out, w, h):
    """the background w by h as a C header for port/sdl/front_ground.c: each pixel's R, G and B"""
    flat = [max(0, min(255, round(v))) for p in background(w, h) for v in p[:3]]
    lines = ['/* the ground, %dx%d: port/data/art/background.png fitted to it, made by port/tools/art.py c-ground;' % (w, h),
             '   R, G and B bytes */',
             '#define FRONT_GROUND_W %d' % w, '#define FRONT_GROUND_H %d' % h,
             'static const unsigned char front_ground_rgb[] = {']
    for i in range(0, len(flat), 36):
        lines.append(','.join(str(v) for v in flat[i:i + 36]) + ',')
    lines.append('};')
    open(out, 'w', newline='\n').write('\n'.join(lines) + '\n')


def icon(size, opaque):
    """cvspro_icon.png at size; with opaque, on a dark ground"""
    iw, ih, im = premultiplied(os.path.join(ART, 'cvspro_icon.png'))
    px = resize(iw, ih, im, size, size)
    if opaque:
        ground = [BACK + (255,)] * (size * size)
        over(ground, size, px, size, size, 0, 0)
        px = ground
    return unpremultiplied(px)


def write_png(out, w, h, px):
    open(out, 'wb').write(png_bytes(w, h, px))


def ico(out):
    sizes, images = (16, 24, 32, 48, 64, 256), []
    for s in sizes:
        px = icon(s, False)
        if s == 256:
            images.append(png_bytes(s, s, px))
            continue
        # a bottom-up BGRA bitmap twice as high as the picture, for its AND mask (all clear: the alpha decides)
        bits = bytearray()
        for y in range(s - 1, -1, -1):
            for r, g, b, a in px[y * s:(y + 1) * s]:
                bits += bytes((b, g, r, a))
        mask = b'\0' * (((s + 31) // 32 * 4) * s)
        images.append(struct.pack('<IiiHHIIiiII', 40, s, s * 2, 1, 32, 0, len(bits) + len(mask), 0, 0, 0, 0) +
                      bytes(bits) + mask)
    head = struct.pack('<HHH', 0, 1, len(sizes))
    at = len(head) + 16 * len(sizes)
    for s, im in zip(sizes, images):
        head += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(im), at)
        at += len(im)
    open(out, 'wb').write(head + b''.join(images))


def c_logo(out, h):
    """the logo h high as a C header for port/sdl/front_art.c: its size and straight RGBA bytes"""
    lw, lh, logo = premultiplied(os.path.join(ART, 'cvspro_logo.png'))
    w = round(lw * h / lh)
    px = unpremultiplied(resize(lw, lh, logo, w, h))
    lines = ['/* CvS Pro\'s logo, %dx%d RGBA, made by port/tools/art.py c-logo from port/data/art/cvspro_logo.png */' % (w, h),
             '#define FRONT_LOGO_W %d' % w, '#define FRONT_LOGO_H %d' % h,
             'static const unsigned char front_logo_rgba[] = {']
    flat = [v for p in px for v in p]
    for i in range(0, len(flat), 32):
        lines.append(','.join(str(v) for v in flat[i:i + 32]) + ',')
    lines.append('};')
    open(out, 'w', newline='\n').write('\n'.join(lines) + '\n')


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    kind, out = sys.argv[1:3]
    if kind == 'win-ico':
        ico(out)
    elif kind == 'png256':
        write_png(out, 256, 256, icon(256, False))
    elif kind == 'c-logo':
        c_logo(out, 112)
    elif kind.startswith('c-ground-'):
        w, h = kind[len('c-ground-'):].split('x')
        c_ground(out, int(w), int(h))
    else:
        sys.exit(__doc__)


main()
