"""Color grading LUT strips (toolchain/luts) for sColorLUT: ReShade layout, n*n x n RGB PNG, blue picks the tile, red
runs across it, green down. Releases ship them as Data/LUTs. Pure Python, no dependencies.

usage: python -I toolchain/tools/make_luts.py
"""
import math, os, struct, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, 'toolchain', 'luts')


def clamp(x, lo=0.0, hi=1.0):
    return lo if x < lo else hi if x > hi else x


def neutral(r, g, b):
    return r, g, b


def cyrodiil(r, g, b):
    """A subtle look for Oblivion: less green cast, contrast that spares the shadows, vibrance that spares skin and
    near-grey pixels, warm highlights."""
    # White balance in linear light: a little warmer, a little less green; greys stay neutral to slightly warm.
    lr, lg, lb = r ** 2.2 * 1.02, g ** 2.2 * 0.985, b ** 2.2 * 0.965
    r, g, b = clamp(lr) ** (1 / 2.2), clamp(lg) ** (1 / 2.2), clamp(lb) ** (1 / 2.2)
    # Contrast without darker shadows: a shoulder above the midtones plus a slight mid lift. Hue kept by scaling RGB.
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    t = clamp((y - 0.25) / 0.75)
    y2 = y + 0.06 * math.sin(math.pi * t) * (1 - t) + (0.02 * math.sin(math.pi * clamp(y / 0.5)) if y < 0.5 else 0.0)
    k = y2 / y if y > 1e-4 else 1.0
    r, g, b = r * k, g * k, b * k
    # Vibrance: dull colours gain more than vivid ones; skin hues (around 25 degrees) and near-grey pixels (where a
    # colour cast lives) are left mostly alone.
    mx, mn = max(r, g, b), min(r, g, b)
    sat = mx - mn
    h = 0.0
    if sat > 1e-4:
        if mx == r:
            h = ((g - b) / sat) % 6
        elif mx == g:
            h = (b - r) / sat + 2
        else:
            h = (r - g) / sat + 4
        h *= 60
    skin = max(0.0, 1 - abs(((h - 25 + 180) % 360) - 180) / 45)
    amt = 0.28 * (1 - sat) * (1 - 0.85 * skin) * clamp((sat - 0.04) / 0.10)
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    r, g, b = (y + (c - y) * (1 + amt) for c in (r, g, b))
    # Split tone: warm highlights, a hint of cool in deep shadows, nothing at black or white.
    y = clamp(0.2126 * r + 0.7152 * g + 0.0722 * b)
    hi = y * y * (1 - y) * 2.0
    lo = (1 - y) * (1 - y) * y * 2.0
    return clamp(r + 0.012 * hi - 0.004 * lo), clamp(g + 0.006 * hi), clamp(b - 0.016 * hi + 0.008 * lo)


def write_lut(path, n, look):
    raw = bytearray()
    for gi in range(n):
        raw.append(0)   # PNG row filter: none
        for bi in range(n):
            for ri in range(n):
                raw += bytes(round(clamp(v) * 255) for v in look(ri / (n - 1), gi / (n - 1), bi / (n - 1)))

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', n * n, n, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    write_lut(os.path.join(OUT, 'Neutral.png'), 32, neutral)     # the starting strip for grading in an editor
    write_lut(os.path.join(OUT, 'Cyrodiil.png'), 64, cyrodiil)
    print('wrote', ', '.join(sorted(os.listdir(OUT))), 'to', OUT)
