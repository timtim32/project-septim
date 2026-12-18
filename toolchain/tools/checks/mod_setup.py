#!/usr/bin/env python3
"""add-mod-setup agent check driver (task 6.3): the launcher in a fresh launcher folder with the setup test packages
(make_test_mod.py: BAIN with a wizard, an OMOD with an OBMM script, an OMOD with a C# script, an OBSE-plugin mod) and
DarNified UI 1.3.2 from ~/Projects/viblivion-mods, each set up through its options page by the test channel; the
installed files and septim-mod.ini checked as numbers. Then in game (Save 9, 60 fps, sound off) with DarN on: the
font settings read DarN's files, the run's Oblivion.ini keeps the game's own font lines also after the game writes
its settings back, and a shot of the race menu. A second run with DarN off reads the game's own fonts again.
Prints one JSON object, which add-mod-setup.chk checks. Shots go to build/macos/review/add-mod-setup/.
  python3 -I toolchain/tools/checks/mod_setup.py [--darn PATH]"""
import argparse, glob, json, os, re, shutil, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'build', 'macos')
REVIEW = os.path.join(BUILD, 'review', 'add-mod-setup')
VIBCTL = [sys.executable, '-I', os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl.py')]
DARN = os.path.expanduser('~/Projects/viblivion-mods/DarNified UI 132 OMOD-10763.zip')


def vibctl(*args, check=True):
    p = subprocess.run(VIBCTL + list(args), cwd=ROOT, capture_output=True, text=True)
    if check and p.returncode:
        sys.exit(f'vibctl {" ".join(args)} failed: {p.stdout[-1500:]}{p.stderr[-1500:]}')
    return p.stdout


def rows(run):
    for _ in range(20):
        try:
            return {r['id']: r for r in json.load(open(os.path.join(run, 'launcher-state.json')))['rows']}
        except (OSError, ValueError):
            time.sleep(0.1)
    return {}


def click(run, ident):
    vibctl('launcher', 'click', ident)
    time.sleep(0.3)
    return rows(run)


def answer(run, pick):
    """On the options page: set the current question's choices to `pick` (labels; None keeps the presets), Next."""
    r = rows(run)
    if pick is not None:
        for k, v in r.items():
            if k.startswith('setup-choice:'):
                want = k[len('setup-choice:'):] in pick
                if (v['value'] == 'On') != want:
                    r = click(run, k)
    return click(run, 'setup-next')


def console(cmd):
    p = subprocess.run(VIBCTL + ['--json', 'console', cmd], cwd=ROOT, capture_output=True, text=True)
    try:
        return ' '.join(json.loads(p.stdout).get('result', {}).get('lines', []))
    except ValueError:
        return f'(no reply: {p.stdout.strip()[-300:]} {p.stderr.strip()[-300:]})'


def get_setting(key):
    """The game's live value of an ini setting (vibctl get Section:Key)."""
    p = subprocess.run(VIBCTL + ['--json', 'get', key], cwd=ROOT, capture_output=True, text=True)
    try:
        d = json.loads(p.stdout).get('result', {})
        return str(d['value']) if 'value' in d else '(' + json.dumps(d)[:300] + ')'
    except ValueError:
        return f'(no reply: {p.stdout.strip()[-300:]} {p.stderr.strip()[-300:]})'


def ini_lines(path, section):
    out, cur = {}, ''
    for l in open(path, encoding='latin-1'):
        l = l.strip()
        if l.startswith('['):
            cur = l.strip('[]').lower()
        elif '=' in l and cur == section.lower():
            k, v = l.split('=', 1)
            out[k.strip().lower()] = v.strip()
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--darn', default=DARN)
    a = ap.parse_args()
    os.makedirs(REVIEW, exist_ok=True)
    for f in glob.glob(os.path.join(REVIEW, '*.png')):
        os.remove(f)
    r = {}
    tmp = tempfile.mkdtemp(prefix='septim-modsetup-')
    mods = os.path.join(tmp, 'Mods')
    os.makedirs(mods)
    made = json.loads(subprocess.run([sys.executable, '-I', os.path.join(HERE, 'make_test_mod.py'), os.path.join(tmp, 'made')],
                                     capture_output=True, text=True, check=True).stdout)
    for k in ('bain', 'script', 'csharp', 'obse'):
        shutil.copy2(made[k], mods)
    r['darn_present'] = os.path.exists(a.darn)
    if r['darn_present']:
        shutil.copy2(a.darn, os.path.join(mods, 'DarNified UI.zip'))
    open(os.path.join(tmp, 'launcher.ini'), 'w').write('[Launcher]\nbSetupDone=1\n')

    vibctl('start', '--launcher', '--launcher-dir', tmp, '--save', 'Save 9', '--label', 'mod-setup',
           '--set', 'Audio:bSoundEnabled=0', '--set', 'Audio:bMusicEnabled=0', '--set', 'Display:iMaxFPS=60')
    run = sorted(glob.glob(os.path.join(BUILD, 'runs', '*-mod-setup')))[-1]
    vibctl('launcher', 'wait')
    click(run, 'tab:Mods')
    vibctl('launcher', 'wait-unpacked')
    st = rows(run)
    note = lambda n: st.get('modnote:' + n, {}).get('value', '')
    r['bain_needs_setup'] = 'needs setup' in note('SeptimTestBain')
    r['script_needs_setup'] = 'needs setup' in note('SeptimTestScript')
    r['csharp_blocked'] = 'setup cannot run here' in note('SeptimTestCSharp')
    r['csharp_installed'] = os.path.exists(os.path.join(mods, 'SeptimTestCSharp'))
    r['obse_flagged'] = 'needs OBSE plugins' in note('SeptimTestObse')
    r['obse_installed'] = os.path.exists(os.path.join(mods, 'SeptimTestObse', 'OBSE', 'Plugins', 'SeptimTest.dll'))
    vibctl('launcher', 'shot', os.path.join(REVIEW, 'mods-before.png'))

    # BAIN with a wizard: the size question, Large
    st = click(run, 'mod:SeptimTestBain')
    r['bain_question'] = st.get('setup-question', {}).get('label', '')
    st = answer(run, ['Large'])
    vibctl('launcher', 'shot', os.path.join(REVIEW, 'bain-ready.png'))
    click(run, 'setup-install')
    b = os.path.join(mods, 'SeptimTestBain')
    r['bain_core'] = os.path.exists(os.path.join(b, 'textures', 'septim', 'core.dds'))
    size = os.path.join(b, 'textures', 'septim', 'size.dds')
    r['bain_large'] = os.path.exists(size) and open(size, 'rb').read().endswith(b'large')
    rec = open(os.path.join(b, 'septim-mod.ini')).read() if os.path.exists(os.path.join(b, 'septim-mod.ini')) else ''
    r['bain_ini'] = 'Oblivion.ini|Display|fDecalLifetime=12.5' in rec
    r['bain_answers'] = 'a1=Large' in rec

    # OMOD with an OBMM script: Blue, the copy under a new name, the XML edit of a game file
    st = click(run, 'mod:SeptimTestScript')
    r['script_question'] = st.get('setup-question', {}).get('label', '')
    st = answer(run, ['Blue'])
    click(run, 'setup-install')
    s = os.path.join(mods, 'SeptimTestScript')
    chosen = os.path.join(s, 'textures', 'septim', 'chosen.dds')
    r['script_chosen_blue'] = os.path.exists(chosen) and open(chosen, 'rb').read().endswith(b'blue')
    r['script_no_red'] = not os.path.exists(os.path.join(s, 'textures', 'septim', 'red.dds'))
    xml = os.path.join(s, 'menus', 'main', 'hud_reticle.xml')
    r['script_xml_edited'] = os.path.exists(xml) and '<menufade> 0.5 </menufade>' in open(xml, encoding='latin-1').read()

    # DarNified UI through its recipe with the default answers: everything, no custom options, Normal fonts
    if r['darn_present']:
        st = click(run, 'mod:DarNified UI')
        qs = []
        for _ in range(6):
            q = st.get('setup-question', {}).get('label', '')
            if not q:
                break
            qs.append(q)
            if len(qs) == 2:
                vibctl('launcher', 'shot', os.path.join(REVIEW, 'darn-options.png'))
            st = answer(run, None)
        r['darn_questions'] = ' > '.join(qs)
        r['darn_ready_files'] = int(st.get('setup-files', {}).get('value', '0') or 0)
        vibctl('launcher', 'shot', os.path.join(REVIEW, 'darn-ready.png'))
        click(run, 'setup-install')
        d = os.path.join(mods, 'DarNified UI')
        n = sum(len(f) for _, _, f in os.walk(d)) - 1   # septim-mod.ini
        r['darn_files'] = n
        rec = open(os.path.join(d, 'septim-mod.ini')).read() if os.path.exists(os.path.join(d, 'septim-mod.ini')) else ''
        r['darn_recipe'] = 'recipe=darnified-ui-1.3.2-4C61A8A9.txt' in rec
        r['darn_font2'] = 'Oblivion.ini|Fonts|SFontFile_2=Data\\Fonts\\DarN_Kingthings_Petrock_14.fnt' in rec
    st = rows(run)
    r['darn_on'] = st.get('mod:DarNified UI', {}).get('value') == 'On'
    vibctl('launcher', 'shot', os.path.join(REVIEW, 'mods-after.png'))

    # In game with the mods on.
    vibctl('launcher', 'play')
    r['wait_in_world'] = vibctl('wait', 'in-world', check=False).strip()[-200:]
    vibctl('wait', 'seconds', '2', check=False)
    r['ingame_font2'] = get_setting('Fonts:sFontFile_2')
    r['ingame_font1'] = get_setting('Fonts:sFontFile_1')
    oini = os.path.join(run, 'My Games', 'Oblivion', 'Oblivion.ini')
    console('SetNumericINISetting "fGamma:Display" 1.15')
    console('SaveINI')
    time.sleep(1)
    fonts = ini_lines(oini, 'Fonts') if os.path.exists(oini) else {}
    disp = ini_lines(oini, 'Display') if os.path.exists(oini) else {}
    r['oblivion_ini'] = os.path.exists(oini)
    r['ini_font2'] = fonts.get('sfontfile_2', '')
    r['ini_keeps_game_fonts'] = bool(fonts) and not any('darn' in v.lower() for v in fonts.values())
    r['ini_gamma'] = disp.get('fgamma', '')
    console('ShowRaceMenu')
    vibctl('wait', 'seconds', '2')
    out = vibctl('shot')
    m = re.search(r'(\S+\.png) \d+x\d+', out)
    if m and os.path.isfile(m.group(1)):
        subprocess.run(['sips', '-Z', '1400', m.group(1), '--out', os.path.join(REVIEW, 'race-menu-darn.png')],
                       capture_output=True)
    r['shot_race'] = os.path.exists(os.path.join(REVIEW, 'race-menu-darn.png'))
    vibctl('quit', check=False)
    log = open(os.path.join(run, 'game.log'), encoding='latin-1').read() if os.path.exists(os.path.join(run, 'game.log')) else ''
    r['overlay_ini_line'] = 'mod overlay: ini sfontfile_2:fonts' in log

    # Second run, DarN off: the game's own fonts again.
    vibctl('start', '--launcher', '--launcher-dir', tmp, '--save', 'Save 9', '--label', 'mod-setup-off',
           '--set', 'Audio:bSoundEnabled=0', '--set', 'Audio:bMusicEnabled=0', '--set', 'Display:iMaxFPS=60')
    run2 = sorted(glob.glob(os.path.join(BUILD, 'runs', '*-mod-setup-off')))[-1]
    vibctl('launcher', 'wait')
    click(run2, 'tab:Mods')
    if rows(run2).get('mod:DarNified UI', {}).get('value') == 'On':
        click(run2, 'mod:DarNified UI')
    r['darn_off'] = rows(run2).get('mod:DarNified UI', {}).get('value') == 'Off'
    vibctl('launcher', 'play')
    vibctl('wait', 'in-world', check=False)
    r['off_font2'] = get_setting('Fonts:sFontFile_2')
    vibctl('quit', check=False)
    r['ingame_font2_darn'] = 'DarN_Kingthings_Petrock_14' in r['ingame_font2']
    r['off_font2_game'] = bool(r['off_font2']) and 'darn' not in r['off_font2'].lower()
    shutil.rmtree(tmp, ignore_errors=True)
    print(json.dumps(r))


if __name__ == '__main__':
    main()
