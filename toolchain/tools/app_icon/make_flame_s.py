"""Variants of the 'Vlam' brush S (own drawings): heavy at the bottom, thin and pointed towards the top."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_brush_s import stroke, page, THEMES, FIRE

BASE = [((-62, 104), (-30, 128), (52, 120), (46, 60)), ((46, 60), (40, 4), (-44, 10), (-46, -46)),
        ((-46, -46), (-48, -96), (10, -110), (28, -142))]
PROF = [(0, 1), (.15, 30), (.4, 34), (.65, 20), (.85, 9), (1, 0.5)]

def leaf(x0, y0, x1, y1, w, bend=0):
    """A small flame tongue / spark from (x0, y0) to (x1, y1)."""
    mx, my = (x0 + x1) / 2 + bend, (y0 + y1) / 2
    return stroke([((x0, y0), (mx, my), (mx, my), (x1, y1))], [(0, 0.5), (.4, w), (1, 0.5)], n=30)

def tongue(x0, y0, cx, cy, x1, y1, w):
    """A flame tongue growing out of the letter at (x0, y0), wide at the root, pointed at the end."""
    return stroke([((x0, y0), (cx, cy), (cx, cy), (x1, y1))], [(0, w), (1, 0.5)], n=40)

G = {}
G["Vlam"] = ("Het origineel.", [stroke(BASE, PROF)])

G["Hoge vlam"] = ("De punt schiet hoger op en buigt licht naar rechts.",
    [stroke(BASE[:2] + [((-46, -46), (-50, -104), (6, -120), (20, -168))], [(0, 1), (.13, 30), (.36, 34), (.6, 18), (.82, 7), (1, 0.5)])])

G["Dubbele vlam"] = ("Een tweede vlamtong groeit uit de bovenste boog.",
    [stroke(BASE, PROF), tongue(-44, -60, -74, -96, -56, -138, 16)])

G["Met vonken"] = ("Het origineel met drie vonken erboven.",
    [stroke(BASE, PROF), leaf(48, -88, 62, -132, 18, 8), leaf(-26, -138, -18, -176, 15, 6), leaf(70, -150, 80, -180, 12, 5)])

G["Krul"] = ("De punt krult op het eind terug, als een tong vuur die omslaat.",
    [stroke(BASE[:2] + [((-46, -46), (-48, -96), (6, -112), (24, -134)), ((24, -134), (36, -150), (56, -146), (50, -128))],
            [(0, 1), (.13, 30), (.36, 34), (.58, 20), (.78, 10), (.92, 5), (1, 0.5)])])

G["Twee punten"] = ("Ook de staart onderaan loopt uit in een vlammetje.",
    [stroke([((-74, 142), (-72, 120), (-60, 110), (-40, 116)), ((-40, 116), (0, 128), (52, 116), (46, 60))] + BASE[1:],
            [(0, 0.5), (.08, 10), (.22, 30), (.45, 34), (.68, 20), (.87, 9), (1, 0.5)])])

G["Zwaar"] = ("Meer contrast: een brede voet en een haarfijne punt.",
    [stroke(BASE, [(0, 1), (.15, 40), (.38, 46), (.62, 22), (.84, 7), (1, 0.5)])])

G["Vlammentong"] = ("Uit de rug splitst een vlamtong naar rechts boven af.",
    [stroke(BASE, PROF), tongue(10, -2, 52, -20, 64, -72, 18)])

if __name__ == "__main__":
    themes = dict(THEMES); themes["vuur"] = FIRE
    page(sys.argv[1], G, themes, "Project Septim — varianten van de Vlam-S")
    print("ok", len(G))
