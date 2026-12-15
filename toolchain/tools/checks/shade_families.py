#!/usr/bin/env python3
"""Shadow per shader family, from a grid of `vibctl pick`s on the running game: for each family (or replacement class)
on screen, how many sampled pixels are in the sun's shadow (sunVis < 0.1) and in full sun (sunVis > 0.9), how many
have no sun term at all, and the mean `world` luminance of each group. The shadow ratio (shaded / lit luminance) of a
family can then be compared with the ground's: a face, a leaf or grass in shadow should darken about as much.

    shade_families.py [--grid 32x18] [--box X0 Y0 X1 Y1] [--by family|class]

Prints one JSON object: {"families": {NAME: {...}}, "samples": N}, for check files with `sh`:
    sh python3 toolchain/tools/checks/shade_families.py --grid 32x18
    expect sh.families.SKIN.no_sun == 0
"""
import argparse, json, os, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
VIBCTL = os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl')


def vibctl(*words):
    p = subprocess.run([VIBCTL, '--json', *words], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(f'vibctl {" ".join(words)}: {p.stderr.strip() or p.stdout.strip()}')
    return json.loads(p.stdout)['result']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--grid', default='32x18')
    ap.add_argument('--box', nargs=4, type=int)
    ap.add_argument('--by', choices=['family', 'class'], default='family')
    a = ap.parse_args()
    gx, gy = (int(v) for v in a.grid.split('x'))
    first = vibctl('pick')   # turns probe mode on; gives the screen size
    w, h = first['screen_w'], first['screen_h']
    x0, y0, x1, y1 = a.box or (0, 0, w, h)
    fam = {}
    n = 0
    for j in range(gy):
        for i in range(gx):
            x = x0 + int((i + 0.5) * (x1 - x0) / gx)
            y = y0 + int((j + 0.5) * (y1 - y0) / gy)
            r = vibctl('pick', str(x), str(y))
            d = r.get('draw') or {}
            sh = d.get('shader') or {}
            rep = d.get('replacement') or {}
            if not sh:
                continue
            if a.by == 'class':
                name = rep.get('class') if d.get('drawn_with') == 'replacement' else 'original:' + sh.get('family', '?')
            else:
                name = sh.get('family') or sh.get('name', '?')
            t = r.get('terms') or {}
            sv = (t.get('sunVis') or {}).get('value')
            lum = (t.get('world') or {}).get('luminance')
            e = fam.setdefault(name, {'n': 0, 'no_sun': 0, 'shaded': 0, 'lit': 0, 'lum_shaded': 0.0, 'lum_lit': 0.0,
                                      'original': 0})
            e['n'] += 1
            n += 1
            if d.get('drawn_with') != 'replacement':
                e['original'] += 1
            if sv is None:
                e['no_sun'] += 1
            elif sv < 0.1:
                e['shaded'] += 1
                e['lum_shaded'] += lum or 0.0
            elif sv > 0.9:
                e['lit'] += 1
                e['lum_lit'] += lum or 0.0
    for e in fam.values():
        e['lum_shaded'] = round(e['lum_shaded'] / e['shaded'], 4) if e['shaded'] else None
        e['lum_lit'] = round(e['lum_lit'] / e['lit'], 4) if e['lit'] else None
        e['ratio'] = round(e['lum_shaded'] / e['lum_lit'], 3) if e['lum_shaded'] and e['lum_lit'] else None
    print(json.dumps({'samples': n, 'families': fam}))


if __name__ == '__main__':
    sys.exit(main())
