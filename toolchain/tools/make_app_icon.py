#!/usr/bin/env python3
"""Project Septim's app icon, from assets/icon/septim.svg: zwaar-goud.svg of
  python3 -I toolchain/tools/app_icon/make_flame_s.py OUTDIR   (the "Zwaar" flame-brush S in gold; own drawing)
Then:
  python3 -I toolchain/tools/make_app_icon.py
Needs macOS (qlmanage renders the SVG, iconutil makes the .icns). Writes, all committed:
  assets/icon/png/septim-<size>.png   16 ... 1024 (the window icon embeds septim-256.png, see embed_icon.py)
  assets/icon/septim.ico              16, 24, 32, 48, 64, 128 as 32-bit DIBs, 256 as PNG
  assets/icon/septim.icns             macOS
  build/link/Oblivion.res             its icons replaced (group 101, the exe's icon); the rest kept as it was."""
import os, shutil, struct, subprocess, sys, tempfile, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from embed_icon import read_png

ICON = os.path.join(ROOT, 'assets', 'icon')
SIZES = (16, 24, 32, 48, 64, 128, 256, 512, 1024)
ICO_SIZES = (16, 24, 32, 48, 64, 128, 256)


def ql(svg, size):
    """qlmanage's rendering: opaque, on white."""
    tmp = tempfile.mkdtemp(prefix='icon-')
    try:
        subprocess.run(['qlmanage', '-t', '-s', str(size), '-o', tmp, svg], check=True, capture_output=True)
        w, h, rgba = read_png(os.path.join(tmp, os.path.basename(svg) + '.png'))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    if (w, h) != (size, size):
        sys.exit(f'{svg}: rendered {w}x{h}, wanted {size}')
    return rgba


def write_png(path, w, h, rgba):
    rows = b''.join(b'\0' + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    def chunk(kind, body):
        return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body) & 0xffffffff)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                           + chunk(b'IDAT', zlib.compress(rows, 9)) + chunk(b'IEND', b''))


def render(svg, size, out):
    """qlmanage draws on white, so the icon's rounded corners came out white. Render it on white and on black
    (the same SVG with a black square behind it) and take the alpha from the difference: on white a pixel is
    a*c + (1-a)*255, on black a*c."""
    on_white = ql(svg, size)
    src = open(svg).read()
    tmp = tempfile.mkdtemp(prefix='icon-')
    try:
        black = os.path.join(tmp, os.path.basename(svg))
        i = src.index('>', src.index('<svg')) + 1
        open(black, 'w').write(src[:i] + '<rect width="512" height="512" fill="#000"/>' + src[i:])
        on_black = ql(black, size)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    out_px = bytearray(len(on_white))
    for p in range(0, len(on_white), 4):
        d = max(on_white[p + k] - on_black[p + k] for k in range(3))
        a = 255 - max(0, min(255, d))
        out_px[p + 3] = a
        for k in range(3):
            out_px[p + k] = min(255, round(on_black[p + k] * 255 / a)) if a else 0
    write_png(out, size, size, bytes(out_px))


def dib(png):
    """A 32-bit BGRA icon image (bottom-up, with the empty AND mask) for the sizes Windows XP-era code reads."""
    w, h, rgba = read_png(png)
    head = struct.pack('<IiiHHIIiiII', 40, w, h * 2, 1, 32, 0, 0, 0, 0, 0, 0)
    rows = []
    for y in range(h - 1, -1, -1):
        row = bytearray()
        for x in range(w):
            r, g, b, a = rgba[(y * w + x) * 4:(y * w + x) * 4 + 4]
            row += bytes((b, g, r, a))
        rows.append(bytes(row))
    mask = b'\0' * (((w + 31) // 32) * 4 * h)
    return head + b''.join(rows) + mask


def images():
    out = []
    for s in ICO_SIZES:
        p = os.path.join(ICON, 'png', f'septim-{s}.png')
        out.append((s, open(p, 'rb').read() if s == 256 else dib(p)))
    return out


def write_ico(path, imgs):
    head = struct.pack('<HHH', 0, 1, len(imgs))
    off = 6 + 16 * len(imgs)
    entries, blobs = b'', b''
    for s, data in imgs:
        entries += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(data), off + len(blobs))
        blobs += data
    open(path, 'wb').write(head + entries + blobs)


def write_icns(path):
    tmp = tempfile.mkdtemp(prefix='icns-')
    try:
        iconset = os.path.join(tmp, 'septim.iconset')
        os.makedirs(iconset)
        for s in (16, 32, 128, 256, 512):
            shutil.copyfile(os.path.join(ICON, 'png', f'septim-{s}.png'), os.path.join(iconset, f'icon_{s}x{s}.png'))
            shutil.copyfile(os.path.join(ICON, 'png', f'septim-{s * 2}.png'),
                            os.path.join(iconset, f'icon_{s}x{s}@2x.png'))
        subprocess.run(['iconutil', '-c', 'icns', '-o', path, iconset], check=True)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


# --- Oblivion.res: a .res file is a list of entries, each a header (type, name, flags) and its data ---
def res_id(data, o):
    if struct.unpack_from('<H', data, o)[0] == 0xFFFF:
        return struct.unpack_from('<H', data, o + 2)[0], o + 4
    s = ''
    while True:
        c = struct.unpack_from('<H', data, o)[0]
        o += 2
        if c == 0:
            return s, o
        s += chr(c)


def read_res(path):
    data, o, out = open(path, 'rb').read(), 0, []
    while o < len(data):
        size, hsize = struct.unpack_from('<II', data, o)
        typ, p = res_id(data, o + 8)
        name, p = res_id(data, p)
        p = (p + 3) & ~3
        version, flags, lang, dver, chars = struct.unpack_from('<IHHII', data, p)
        out.append((typ, name, flags, lang, data[o + hsize:o + hsize + size]))
        o = (o + hsize + size + 3) & ~3
    return out


def res_entry(typ, name, flags, lang, body):
    def enc(v):
        return struct.pack('<HH', 0xFFFF, v) if isinstance(v, int) else (v + '\0').encode('utf-16-le')
    head = enc(typ) + enc(name)
    head += b'\0' * ((4 - (8 + len(head)) % 4) % 4)
    head += struct.pack('<IHHII', 0, flags, lang, 0, 0)
    entry = struct.pack('<II', len(body), 8 + len(head)) + head + body
    return entry + b'\0' * ((4 - len(entry) % 4) % 4)


RT_ICON, RT_GROUP_ICON, GROUP = 3, 14, 101


def write_res(path, imgs):
    old = read_res(path)
    lang = next(e[3] for e in old if e[0] == RT_GROUP_ICON)
    out = b''
    for typ, name, flags, lg, body in old:
        if typ == RT_ICON:
            continue   # the original game's icons
        if typ == RT_GROUP_ICON and name == GROUP:
            for i, (s, data) in enumerate(imgs, 1):
                out += res_entry(RT_ICON, i, 0x1010, lang, data)
            group = struct.pack('<HHH', 0, 1, len(imgs))
            for i, (s, data) in enumerate(imgs, 1):
                group += struct.pack('<BBBBHHIH', s % 256, s % 256, 0, 0, 1, 32, len(data), i)
            out += res_entry(RT_GROUP_ICON, GROUP, flags, lang, group)
            continue
        out += res_entry(typ, name, flags, lg, body)
    open(path, 'wb').write(out)


def main():
    svg = os.path.join(ICON, 'septim.svg')
    os.makedirs(os.path.join(ICON, 'png'), exist_ok=True)
    for s in SIZES:
        render(svg, s, os.path.join(ICON, 'png', f'septim-{s}.png'))
    imgs = images()
    write_ico(os.path.join(ICON, 'septim.ico'), imgs)
    write_icns(os.path.join(ICON, 'septim.icns'))
    write_res(os.path.join(ROOT, 'build', 'link', 'Oblivion.res'), imgs)
    for typ, name, flags, lang, body in read_res(os.path.join(ROOT, 'build', 'link', 'Oblivion.res')):
        print(f'  res {typ!s:>4} {name!s:>4} {len(body):>7,}')
    print('wrote', os.path.relpath(ICON, ROOT))


if __name__ == '__main__':
    main()
