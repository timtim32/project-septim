#!/usr/bin/env python3
"""A fresh launcher folder for add-launcher.chk: Mods/ with the test mod as a folder, a zip and an OMOD
(make_test_mod.py), nothing else. Prints {"dir": PATH}.
  python3 toolchain/tools/checks/launcher_setup.py"""
import json, os, shutil, subprocess, sys, tempfile

here = os.path.dirname(os.path.abspath(__file__))
out = tempfile.mkdtemp(prefix='septim-launcher-')
mods = os.path.join(out, 'Mods')
os.makedirs(mods)
made = json.loads(subprocess.run([sys.executable, os.path.join(here, 'make_test_mod.py'), os.path.join(out, 'made')],
                                 capture_output=True, text=True, check=True).stdout)
shutil.copytree(made['folder'], os.path.join(mods, 'SeptimTestMod'))
shutil.copy2(made['zip'], mods)
shutil.copy2(made['omod'], mods)
print(json.dumps({'dir': out}))
