#!/usr/bin/env python3
"""The settings page's layout as numbers, for check files (openspec: settings-page). Prints one JSON object:
  outside       parts (frame, list, panel, scroll bar, footer buttons) reaching more than 2 px past the window
  value_spread  px between the leftmost and rightmost value anchor of the visible rows (one value column: about 0)
  scroll_gap    px from the rows' right arrows to the scroll bar
  rows          visible rows and headings in the list (the preset row not counted)
  highlighted   visible selection bars on rows (one highlighted row: 0 or 1)
  panel_title   the description panel's title
  footer        {button: x} of the shown footer buttons
  window        [w, h] of the back buffer
Modes:
  settings_layout.py                          the numbers above
  settings_layout.py --resolution 1280x960    steps the Display tab's Resolution row to that size (Apply not pressed)
  settings_layout.py --slider LABEL SHARE     clicks a slider row's bar at SHARE (0..1) of its width; prints its text
  python3 toolchain/tools/checks/settings_layout.py [...]"""
import json, os, subprocess, sys, tempfile

V = os.path.join(os.path.dirname(__file__), '..', 'vibctl', 'vibctl')


def vib(*args):
    p = subprocess.run([V, '--json'] + list(args), capture_output=True, text=True)
    if p.returncode:
        sys.exit(f'vibctl {" ".join(args)}: {p.stdout.strip()} {p.stderr.strip()}')
    return json.loads(p.stdout)['result']


def tiles():
    return vib('ui', 'list', '--all')['tiles']


def rows_with_parts(ts):
    """Rows in tree order with their parts: [{'row': tile, 'label': .., 'value': .., 'left': .., 'right': .., ...}]."""
    out, cur = [], None
    for t in ts:
        if t['name'] == 'sp_row':
            cur = {'row': t}
            out.append(cur)
        elif cur is not None and t['name'].startswith('sp_row_'):
            cur[t['name'][len('sp_row_'):]] = t
    return out


def window_size():
    with tempfile.TemporaryDirectory() as d:
        r = vib('shot', '--scale', '0.25', '--out', os.path.join(d, 's.png'))
    return [round(r['width'] / 0.25), round(r['height'] / 0.25)]


def measure():
    ts = tiles()
    w, h = window_size()
    named = {t['name']: t for t in ts}
    outside = 0
    for name in ('sp_frame', 'sp_list', 'sp_panel', 'sp_scroll', 'sp_defaults', 'sp_revert', 'sp_apply', 'sp_keep',
                 'sp_return'):
        t = named.get(name)
        if t and t['w'] > 0:
            outside += t['x'] < -2 or t['y'] < -2 or t['x'] + t['w'] > w + 2 or t['y'] + t['h'] > h + 2
    rows = rows_with_parts(ts)
    anchors = [r['value']['x'] for r in rows if 'value' in r and r['value']['text']]
    rights = [r['right']['x'] + r['right']['w'] for r in rows if 'right' in r and r['row']['id'] != 10990]
    scroll = named.get('sp_scroll')
    list_rows = [r for r in rows if r['row']['id'] != 10990]
    headings = [t for t in ts if t['name'] == 'sp_heading']
    sel = [r for r in rows if 'sel' in r]
    footer = {n: named[n]['x'] for n in ('sp_defaults', 'sp_revert', 'sp_apply', 'sp_keep', 'sp_return') if n in named}
    title = named.get('sp_help_title', {}).get('text', '')
    return {'outside': outside, 'value_spread': (max(anchors) - min(anchors)) if anchors else -1,
            'scroll_gap': (scroll['x'] - max(rights)) if scroll and rights else -1,
            'rows': len(list_rows) + len(headings), 'highlighted': len(sel), 'panel_title': title, 'footer': footer,
            'window': [w, h]}


def resolution(target):
    for _ in range(40):
        row = next((r for r in rows_with_parts(tiles()) if r['row']['text'].endswith('| Resolution')), None)
        if row is None:
            sys.exit('no Resolution row on the shown tab')
        if row['row']['text'].split(' | ')[0].split(' ')[0] == target:
            return {'resolution': target}
        vib('ui', 'click', '#%d' % (row['row']['id'] + 1))
    sys.exit(f'{target} not reached')


def slider(label, share):
    row = next((r for r in rows_with_parts(tiles()) if r['row']['text'].endswith('| ' + label)), None)
    if row is None or 'drag' not in row:
        sys.exit(f'no slider row {label}')
    d = row['drag']
    at = [str(round(d['x'] + d['w'] * float(share))), str(round(d['y'] + d['h'] * 0.5))]
    # After pad input the first mouse click only hands the menus back to the mouse (as in the retail game): a second
    # click at the same place sets the same value.
    if vib('state').get('pad_ui'):
        vib('click', *at)
    vib('click', *at)
    vib('wait', 'frames', '3')
    row = next(r for r in rows_with_parts(tiles()) if r['row']['text'].endswith('| ' + label))
    return {'text': row['row']['text'], 'value': row['row']['text'].split(' | ')[0]}


if __name__ == '__main__':
    if len(sys.argv) > 2 and sys.argv[1] == '--resolution':
        print(json.dumps(resolution(sys.argv[2])))
    elif len(sys.argv) > 3 and sys.argv[1] == '--slider':
        print(json.dumps(slider(sys.argv[2], sys.argv[3])))
    else:
        print(json.dumps(measure()))
