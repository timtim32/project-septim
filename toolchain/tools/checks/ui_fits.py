#!/usr/bin/env python3
"""Whether a menu's frame and its parts lie inside the window, and whether a settings row's label runs into its arrow:
prints {"outside": N, "overlaps": M, "overlapping": [labels], "parts": [...], "screen": [W, H]}.
The parts are the visible tiles named on the command line (default: the settings page's frame, list, panel, tabs and
footer buttons); a part counts as outside when it reaches more than 1 px past an edge.
  python3 toolchain/tools/checks/ui_fits.py [NAME ...]"""
import json, os, subprocess, sys

V = os.path.join(os.path.dirname(__file__), '..', 'vibctl', 'vibctl')
names = sys.argv[1:] or ['sp_frame', 'sp_list', 'sp_panel', 'sp_tabs', 'sp_defaults', 'sp_revert', 'sp_return']
tiles = json.loads(subprocess.run([V, '--json', 'ui', 'list', '--all'], capture_output=True, text=True,
                                  check=True).stdout)['result']['tiles']
w = int(json.loads(subprocess.run([V, '--json', 'get', 'Display:iSize W'], capture_output=True, text=True).stdout)
        ['result']['value'])
h = int(json.loads(subprocess.run([V, '--json', 'get', 'Display:iSize H'], capture_output=True, text=True).stdout)
        ['result']['value'])
parts, outside = [], 0
for t in tiles:
    if t['name'] in names and t['w'] > 0:
        out = t['x'] < -1 or t['y'] < -1 or t['x'] + t['w'] > w + 1 or t['y'] + t['h'] > h + 1
        outside += out
        parts.append({'name': t['name'], 'rect': [t['x'], t['y'], t['w'], t['h']], 'outside': out})
# A row's label must end before its left arrow (the controls hang from the row's right edge). Tiles come in tree order:
# a row, then its own parts.
overlaps, row = [], None
for t in tiles:
    if t['name'] == 'sp_row':
        row = {'label': None}
    elif row is not None and t['name'] == 'sp_row_label':
        row['label'] = t
    elif row is not None and t['name'] == 'sp_row_left' and row['label'] and t['alpha'] > 0:
        lab = row['label']
        if lab['text'] and lab['x'] + lab['w'] > t['x'] + 4:
            overlaps.append(lab['text'])
        row = None
print(json.dumps({'outside': outside, 'found': len(parts), 'overlaps': len(overlaps), 'overlapping': overlaps,
                  'parts': parts, 'screen': [w, h]}))
