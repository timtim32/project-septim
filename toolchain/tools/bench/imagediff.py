# Image comparison for benchmark screenshots: per-channel means, luminance difference percentiles and clipping.
#   python3 -I imagediff.py A.png B.png [--step 2] [--rows 0.85]
#   python3 -I imagediff.py A.png B.png --composite OUT.png [--amplify 8]
# Reads PNG (or anything sips understands) by converting to BMP with macOS sips; BMP files are read directly.
# --rows keeps the top fraction of the image (0.85 leaves out the HUD); --step samples every n-th pixel.
# --composite writes A, B and their per-channel difference (times --amplify, clamped) side by side (vibctl ab).
import argparse, os, struct, subprocess, sys, tempfile


def load_bmp(path):
    d = open(path, 'rb').read()
    if d[:2] != b'BM':
        raise ValueError(f'{path}: not a BMP')
    off = struct.unpack_from('<I', d, 10)[0]
    w, h = struct.unpack_from('<ii', d, 18)
    bpp = struct.unpack_from('<H', d, 28)[0] // 8
    if bpp not in (3, 4):
        raise ValueError(f'{path}: {bpp * 8}-bit BMP not supported')
    top_down = h < 0
    h = abs(h)
    stride = (w * bpp + 3) & ~3
    return d, off, w, h, bpp, stride, top_down


def load(path, tmpdir):
    if path.lower().endswith('.bmp'):
        return load_bmp(path)
    out = os.path.join(tmpdir, os.path.basename(path) + f'.{abs(hash(path))}.bmp')
    subprocess.run(['sips', '-s', 'format', 'bmp', path, '--out', out], check=True, stdout=subprocess.DEVNULL,
                   stderr=subprocess.DEVNULL)
    return load_bmp(out)


def pct(sorted_values, p):
    if not sorted_values:
        return 0.0
    return sorted_values[min(len(sorted_values) - 1, int(p / 100.0 * len(sorted_values)))]


def stats(a_path, b_path, step=2, rows=1.0):
    """Returns a dict with the image statistics of A and B and of their difference."""
    with tempfile.TemporaryDirectory() as tmp:
        A = load(a_path, tmp)
        B = load(b_path, tmp)
        da, oa, w, h, ba, sa, ta = A
        db, ob, wb, hb, bb, sb, tb = B
        if (w, h) != (wb, hb):
            raise ValueError(f'size differs: {w}x{h} vs {wb}x{hb}')
        n = 0
        sum_a = [0.0, 0.0, 0.0]
        sum_b = [0.0, 0.0, 0.0]
        sum_d = [0.0, 0.0, 0.0]
        clip_a = clip_b = dark_a = dark_b = changed = 0
        dl = []
        for y in range(0, int(h * rows), step):
            ra = oa + (y if ta else h - 1 - y) * sa
            rb = ob + (y if tb else h - 1 - y) * sb
            for x in range(0, w, step):
                i = ra + x * ba
                j = rb + x * bb
                pa = (da[i + 2], da[i + 1], da[i])  # BMP stores BGR
                pb = (db[j + 2], db[j + 1], db[j])
                for c in range(3):
                    sum_a[c] += pa[c]
                    sum_b[c] += pb[c]
                    sum_d[c] += abs(pb[c] - pa[c])
                la = 0.2126 * pa[0] + 0.7152 * pa[1] + 0.0722 * pa[2]
                lb = 0.2126 * pb[0] + 0.7152 * pb[1] + 0.0722 * pb[2]
                d = abs(lb - la)
                dl.append(d)
                changed += d > 4.0
                clip_a += max(pa) >= 250
                clip_b += max(pb) >= 250
                dark_a += la < 20
                dark_b += lb < 20
                n += 1
        dl.sort()
        return {
            'size': [w, h], 'samples': n,
            'mean_a': [round(v / n, 2) for v in sum_a], 'mean_b': [round(v / n, 2) for v in sum_b],
            'mean_abs_diff': [round(v / n, 2) for v in sum_d],
            'luma_diff_p50': round(pct(dl, 50), 2), 'luma_diff_p95': round(pct(dl, 95), 2),
            'luma_diff_p99': round(pct(dl, 99), 2), 'luma_diff_max': round(dl[-1] if dl else 0.0, 2),
            'changed_pct': round(changed * 100.0 / n, 2),
            'clipped_pct': [round(clip_a * 100.0 / n, 2), round(clip_b * 100.0 / n, 2)],
            'dark_pct': [round(dark_a * 100.0 / n, 2), round(dark_b * 100.0 / n, 2)],
        }


def composite(a_path, b_path, out_path, amplify=8):
    """Writes A | B | |B - A| * amplify as one image (PNG through sips, or BMP); returns its size."""
    with tempfile.TemporaryDirectory() as tmp:
        da, oa, w, h, ba, sa, ta = load(a_path, tmp)
        db, ob, wb, hb, bb, sb, tb = load(b_path, tmp)
        if (w, h) != (wb, hb):
            raise ValueError(f'size differs: {w}x{h} vs {wb}x{hb}')
        lut = bytes(min(255, d * amplify) for d in range(256))
        stride = (w * 3 * 3 + 3) & ~3
        rows = []
        for y in range(h):   # top down
            ra = oa + (y if ta else h - 1 - y) * sa
            rb = ob + (y if tb else h - 1 - y) * sb
            pa, pb = da[ra:ra + w * ba], db[rb:rb + w * bb]
            if ba == 4:
                pa = b''.join(pa[i:i + 3] for i in range(0, len(pa), 4))
            if bb == 4:
                pb = b''.join(pb[i:i + 3] for i in range(0, len(pb), 4))
            diff = bytes(abs(x - y) for x, y in zip(pa, pb)).translate(lut)
            row = pa + pb + diff
            rows.append(row + b'\0' * (stride - len(row)))
        body = b''.join(rows)
        header = struct.pack('<2sIHHI', b'BM', 54 + len(body), 0, 0, 54)
        header += struct.pack('<IiiHHIIiiII', 40, w * 3, -h, 1, 24, 0, len(body), 2835, 2835, 0, 0)
        bmp = out_path if out_path.lower().endswith('.bmp') else os.path.join(tmp, 'composite.bmp')
        with open(bmp, 'wb') as f:
            f.write(header + body)
        if bmp != out_path:
            subprocess.run(['sips', '-s', 'format', 'png', bmp, '--out', out_path], check=True,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return w * 3, h


def describe(s):
    r, g, b = s['mean_a']
    r2, g2, b2 = s['mean_b']
    return (f"mean RGB A {r:.1f} {g:.1f} {b:.1f}  B {r2:.1f} {g2:.1f} {b2:.1f}  |diff| {' '.join(f'{v:.1f}' for v in s['mean_abs_diff'])}\n"
            f"luma diff p50 {s['luma_diff_p50']:.1f} p95 {s['luma_diff_p95']:.1f} p99 {s['luma_diff_p99']:.1f} "
            f"max {s['luma_diff_max']:.1f}  changed (>4) {s['changed_pct']:.1f}%\n"
            f"clipped A {s['clipped_pct'][0]:.2f}% B {s['clipped_pct'][1]:.2f}%  dark (<20) A {s['dark_pct'][0]:.2f}% B {s['dark_pct'][1]:.2f}%")


def main():
    ap = argparse.ArgumentParser(description='Compare two screenshots.')
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--step', type=int, default=2, help='sample every n-th pixel and row (default 2)')
    ap.add_argument('--rows', type=float, default=1.0, help='fraction of rows from the top to compare (0.85 skips the HUD)')
    ap.add_argument('--composite', metavar='OUT', help='write A | B | difference side by side to OUT (.png or .bmp)')
    ap.add_argument('--amplify', type=int, default=8, help='the difference\'s gain in the composite (default 8)')
    a = ap.parse_args()
    if a.composite:
        try:
            w, h = composite(a.a, a.b, a.composite, a.amplify)
        except (ValueError, OSError, subprocess.CalledProcessError) as e:
            sys.exit(f'imagediff: {e}')
        print(f'{a.composite} {w}x{h}')
        return
    try:
        s = stats(a.a, a.b, a.step, a.rows)
    except (ValueError, OSError, subprocess.CalledProcessError) as e:
        sys.exit(f'imagediff: {e}')
    print(describe(s))


if __name__ == '__main__':
    main()
