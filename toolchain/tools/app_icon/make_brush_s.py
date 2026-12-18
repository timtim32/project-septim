"""Original narrow, sharp brush-stroke S letters (own drawings, no font), in five materials.
A stroke is a chain of cubic beziers plus a width profile; it is drawn as a union of discs along the line, so the
width can run from a hairline to a blade and back without the outline folding over itself."""
import math, os, sys

CX, CY, R = 256, 256, 190 * 0.88

def bez(p0, p1, p2, p3, n):
    return [tuple(((1-t)**3)*a + 3*((1-t)**2)*t*b + 3*(1-t)*t*t*c + t**3*d for a, b, c, d in zip(p0, p1, p2, p3))
            for t in (i / n for i in range(n + 1))]

def stroke(segs, profile, n=90):
    """segs: bezier chain; profile: [(t, width)] knots over the whole chain, t in 0..1. Returns [(x, y, r)]."""
    pts = []
    for s in segs:
        pts += bez(*s, n)[(1 if pts else 0):]
    # arc-length parameter, so the profile follows the line evenly
    L = [0.0]
    for a, b in zip(pts, pts[1:]):
        L.append(L[-1] + math.dist(a, b))
    out = []
    for (x, y), l in zip(pts, L):
        t = l / L[-1]
        for (t0, w0), (t1, w1) in zip(profile, profile[1:]):
            if t0 <= t <= t1:
                u = (t - t0) / (t1 - t0) if t1 > t0 else 0
                u = u * u * (3 - 2 * u)  # smooth step between knots
                out.append((x, y, (w0 + (w1 - w0) * u) / 2))
                break
    return out

def discs_path(discs, grow=0.0):
    d = []
    for x, y, r in discs:
        r += grow
        if r <= 0.05:
            continue
        d.append(f"M{x - r:.1f},{y:.1f}a{r:.1f},{r:.1f} 0 1 0 {2*r:.1f},0a{r:.1f},{r:.1f} 0 1 0 {-2*r:.1f},0")
    return "".join(d)

G = {}
G["Penseel"] = ("Eén snelle penseelstreek: haardun aan de uiteinden, dik in de rug.",
    [stroke([((40, -104), (24, -126), (-46, -122), (-44, -70)), ((-44, -70), (-42, -22), (44, -18), (44, 44)),
             ((44, 44), (44, 108), (-30, 124), (-46, 96))],
            [(0, 1), (.12, 10), (.42, 30), (.6, 26), (.85, 12), (1, 0.5)])])

G["Kling"] = ("Scherpe knik bovenaan, onderaan een staart die als een kling uitloopt.",
    [stroke([((52, -132), (40, -112), (30, -104), (18, -110)), ((18, -110), (-28, -132), (-52, -96), (-38, -62)),
             ((-38, -62), (-22, -26), (48, -18), (42, 42)), ((42, 42), (36, 98), (-22, 110), (-92, 132))],
            [(0, 1), (.08, 12), (.16, 6), (.32, 18), (.5, 30), (.7, 24), (.86, 14), (1, 0.5)])])

G["Twee halen"] = ("Twee losse streken die elkaar in de rug kruisen, als kalligrafie.",
    [stroke([((46, -96), (30, -126), (-50, -124), (-44, -66)), ((-44, -66), (-40, -30), (10, -16), (30, 6))],
            [(0, 1), (.25, 14), (.7, 26), (1, 1)]),
     stroke([((-24, -16), (8, -2), (50, 14), (44, 60)), ((44, 60), (38, 112), (-36, 124), (-56, 86))],
            [(0, 1), (.3, 28), (.75, 14), (1, 0.5)])])

G["Zigzag"] = ("Rechte, schuine rug met scherpe bochten boven en onder.",
    [stroke([((46, -112), (30, -122), (-10, -124), (-40, -100)), ((-40, -100), (-52, -88), (-50, -70), (-38, -58)),
             ((-38, -58), (-10, -30), (10, 30), (38, 58)), ((38, 58), (50, 70), (52, 88), (40, 100)),
             ((40, 100), (10, 124), (-30, 122), (-50, 108))],
            [(0, 1), (.15, 10), (.3, 16), (.5, 30), (.7, 16), (.85, 10), (1, 0.5)])])

G["Vlam"] = ("Zwaar onderaan, en naar boven toe dun en spits als een vlam.",
    [stroke([((-62, 104), (-30, 128), (52, 120), (46, 60)), ((46, 60), (40, 4), (-44, 10), (-46, -46)),
             ((-46, -46), (-48, -96), (10, -110), (28, -142))],
            [(0, 1), (.15, 30), (.4, 34), (.65, 20), (.85, 9), (1, 0.5)])])

G["Klauw"] = ("Een smalle S met een weerhaak aan de staart en een punt erboven.",
    [stroke([((42, -100), (26, -124), (-46, -122), (-42, -68)), ((-42, -68), (-38, -22), (44, -18), (42, 44)),
             ((42, 44), (40, 104), (-26, 120), (-50, 92))],
            [(0, 1), (.15, 12), (.45, 28), (.7, 22), (.92, 10), (1, 0.5)]),
     stroke([((-50, 92), (-46, 80), (-40, 72), (-28, 70))], [(0, 10), (1, 0.5)], n=20),
     stroke([((14, -150), (16, -144), (18, -140), (20, -132))], [(0, 0.5), (.5, 14), (1, 0.5)], n=20)])

THEMES = {
    "goud":     dict(bg=("#7a1824", "#24060a"), metal=("#f6dc90", "#d6a646", "#7c5318"), edge="#5a3a0e", border="#d6a646", shadow="#000", glow=False),
    "ijzer":    dict(bg=("#3d3836", "#0c0b0b"), metal=("#d4d7db", "#7d8288", "#2c2e31"), edge="#0e0e0f", border="#8a8d92", shadow="#000", glow=False),
    "gloeiend": dict(bg=("#2a0703", "#050101"), metal=("#fff1b8", "#ff7d1e", "#b3170c"), edge="#5a0a04", border="#ff5a1a", shadow="#ff4a0a", glow=True),
    "been":     dict(bg=("#3e2c22", "#120b08"), metal=("#fbf5e6", "#dccfae", "#8f7d5c"), edge="#3b3024", border="#dccfae", shadow="#000", glow=False),
    "brons":    dict(bg=("#24463f", "#0a1514"), metal=("#ecbd86", "#a86b36", "#4a2c14"), edge="#2c5a50", border="#6fae9e", shadow="#000", glow=False),
}
FIRE = dict(bg=("#240804", "#030101"), metal=("#7a0c04", "#ff6a00", "#ffe680"), edge="#3a0602", border="#ff7a1a", shadow="#ff5a00", glow=True, grad=(0, 140, 0, -140))


def icon(strokes, th):
    discs = [d for s in strokes for d in s]
    x0 = min(x - r for x, y, r in discs); x1 = max(x + r for x, y, r in discs)
    y0 = min(y - r for x, y, r in discs); y1 = max(y + r for x, y, r in discs)
    mx, my = (x0 + x1) / 2, (y0 + y1) / 2
    k = R / max(math.hypot(x - mx, y - my) + r for x, y, r in discs)
    tf = f"translate({CX} {CY}) scale({k:.4f}) translate({-mx:.1f} {-my:.1f})"
    edge = 1.6 / k * 1.0 + 1.0
    m = th["metal"]; g = th.get("grad", (-140, -140, 140, 140))
    body = discs_path(discs)
    if th["glow"]:
        under = f'<g opacity=".9" filter="url(#glow)"><path transform="{tf}" d="{discs_path(discs, 4)}" fill="{th["shadow"]}"/></g>'
    else:
        under = f'<g opacity=".5" filter="url(#drop)"><path transform="translate(4 8) {tf}" d="{body}" fill="{th["shadow"]}"/></g>'
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 512 512"><defs>'
            f'<radialGradient id="bg" cx="50%" cy="35%" r="75%"><stop offset="0" stop-color="{th["bg"][0]}"/><stop offset="1" stop-color="{th["bg"][1]}"/></radialGradient>'
            f'<linearGradient id="metal" gradientUnits="userSpaceOnUse" x1="{g[0]}" y1="{g[1]}" x2="{g[2]}" y2="{g[3]}"><stop offset="0" stop-color="{m[0]}"/><stop offset=".55" stop-color="{m[1]}"/><stop offset="1" stop-color="{m[2]}"/></linearGradient>'
            '<filter id="drop" x="-20%" y="-20%" width="140%" height="140%"><feGaussianBlur stdDeviation="5"/></filter>'
            '<filter id="glow" x="-30%" y="-30%" width="160%" height="160%"><feGaussianBlur stdDeviation="14"/></filter></defs>'
            '<rect width="512" height="512" rx="112" fill="url(#bg)"/>'
            f'<rect x="34" y="34" width="444" height="444" rx="86" fill="none" stroke="{th["border"]}" stroke-width="12" opacity=".5"/>'
            + under +
            f'<g transform="{tf}"><path d="{discs_path(discs, edge)}" fill="{th["edge"]}"/><path d="{body}" fill="url(#metal)"/></g></svg>\n')

def page(OUT, G, THEMES, title):
  os.makedirs(OUT, exist_ok=True)
  cards = ""
  for name, (desc, strokes) in G.items():
      slug = name.lower().replace(" ", "-")
      big = small = ""
      for tname, th in THEMES.items():
          f = f"{slug}-{tname}.svg"
          open(os.path.join(OUT, f), "w").write(icon(strokes, th))
          big += f'<figure><img src="{f}" width="150" height="150"><figcaption>{tname}</figcaption></figure>'
          small += f'<span><img src="{f}" width="32" height="32"><img src="{f}" width="16" height="16"></span>'
      cards += (f'<div class="card"><h2>{name}</h2><p>{desc}</p><div class="themes">{big}</div>'
                f'<div class="row light">{small}</div><div class="row dark">{small}</div></div>')
  open(os.path.join(OUT, "index.html"), "w").write(
      f'<!DOCTYPE html><html><head><meta charset="utf-8"><title>{title}</title><style>'
      'body{font-family:Georgia,serif;background:#1b1416;color:#efe2c0;margin:24px}h1{font-weight:normal}'
      '.card{background:#2a1d20;border-radius:16px;padding:14px;margin-bottom:20px}'
      'h2{font-size:20px;margin:0 0 2px}p{margin:0 0 10px;font-size:13px;opacity:.8}.themes{display:flex;flex-wrap:wrap;gap:12px}'
      'figure{margin:0;text-align:center;font-size:13px}figcaption{opacity:.8}'
      '.row{display:flex;flex-wrap:wrap;gap:18px;padding:8px;border-radius:10px;margin-top:8px}.row span{display:flex;gap:6px;align-items:flex-end}'
      '.light{background:#ececec}.dark{background:#111}img{max-width:100%;height:auto}</style></head><body>'
      f'<h1>{title}</h1>{cards}</body></html>')
if __name__ == "__main__":
    page(sys.argv[1], G, THEMES, "Project Septim — eigen smalle penseel-S, in vijf materialen")
    print("ok", len(G))
