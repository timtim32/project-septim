#!/usr/bin/env python3
"""Mean absolute difference (0-1, over RGB) of two shots of the same size, leaving out a rectangle (the menu, say):
prints {"diff": D, "max": M, "pixels": N}. Plain-Python PNG reading (8-bit RGB/RGBA, as vibctl shot writes), so take
the shots scaled (--scale 0.25) to keep it quick. The rectangle is in the shots' pixels, or in back buffer pixels
with --scale S (the shots' scale), or the visible tile of that name in the open menu with --tile NAME.
  python3 toolchain/tools/checks/shot_diff.py A.png B.png [--exclude X Y W H | --tile sp_frame] [--scale 0.25]"""
import argparse, json, os, struct, subprocess, zlib


def read_png(path):
    data = open(path, 'rb').read()
    assert data[:8] == b'\x89PNG\r\n\x1a\n', path
    pos, idat, w = 8, b'', 0
    while pos < len(data):
        n, kind = struct.unpack('>I4s', data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if kind == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', body[:10])
            assert depth == 8 and ctype in (2, 6), (path, depth, ctype)
            bpp = 3 if ctype == 2 else 4
        elif kind == b'IDAT':
            idat += body
        pos += 12 + n
    raw, stride = zlib.decompress(idat), w * bpp
    rows, prev = [], bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + b) & 255
            elif f == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    return w, h, bpp, rows


ap = argparse.ArgumentParser()
ap.add_argument('a')
ap.add_argument('b')
ap.add_argument('--exclude', nargs=4, type=float)
ap.add_argument('--tile')
ap.add_argument('--scale', type=float, default=1.0)
o = ap.parse_args()
wa, ha, bpa, ra = read_png(o.a)
wb, hb, bpb, rb = read_png(o.b)
assert (wa, ha) == (wb, hb), 'shots differ in size'
ex = o.exclude
if o.tile:
    V = os.path.join(os.path.dirname(__file__), '..', 'vibctl', 'vibctl')
    tiles = json.loads(subprocess.run([V, '--json', 'ui', 'list', '--all'], capture_output=True, text=True,
                                      check=True).stdout)['result']['tiles']
    t = next(t for t in tiles if t['name'] == o.tile)
    ex = [t['x'], t['y'], t['w'], t['h']]
if ex:
    ex = [v * o.scale for v in ex]
total, worst, n = 0, 0, 0
for y in range(ha):
    for x in range(wa):
        if ex and ex[0] <= x < ex[0] + ex[2] and ex[1] <= y < ex[1] + ex[3]:
            continue
        d = sum(abs(ra[y][x * bpa + k] - rb[y][x * bpb + k]) for k in range(3)) / 765.0
        total += d
        worst = max(worst, d)
        n += 1
print(json.dumps({'diff': round(total / max(n, 1), 5), 'max': round(worst, 4), 'pixels': n}))
