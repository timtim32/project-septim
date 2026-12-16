#!/usr/bin/env python3
"""The newest issue report bundle of the current vibctl run, once it is complete (report.json, repro.chk and the save
in it), as one JSON line for a check's `sh` (issue-report.chk): its folder, files, state and crosshair pick, and
whether the run's Saves folder holds no report save. Waits up to 40 s.
  report_bundle.py BUILD_DIR [--copy DEST]"""
import glob
import json
import os
import shutil
import sys
import time

build = sys.argv[1]
run = json.load(open(os.path.join(build, 'runs', 'current.json')))['run']
t0 = time.time()
while True:
    dirs = sorted(glob.glob(os.path.join(run, 'Viblivion-reports', '*-*')))
    d = dirs[-1] if dirs else ''
    if d and os.path.isfile(os.path.join(d, 'repro.chk')) and glob.glob(os.path.join(d, '*.ess')):
        break
    if time.time() - t0 > 40:
        print(json.dumps({'dir': d, 'complete': False}))
        sys.exit(1)
    time.sleep(0.5)
r = json.load(open(os.path.join(d, 'report.json')))
saves = os.listdir(os.path.join(run, 'My Games', 'Oblivion', 'Saves'))
out = {'dir': d, 'name': os.path.basename(d), 'complete': True, 'files': sorted(os.listdir(d)),
       'saves_clean': not any(f.startswith('vibreport-') for f in saves), 'state': r.get('state', {}),
       'pick': r.get('pick', {}), 'casters': r.get('casters', {})}
if '--copy' in sys.argv:
    dest = sys.argv[sys.argv.index('--copy') + 1]
    shutil.rmtree(dest, ignore_errors=True)
    shutil.copytree(d, dest)
print(json.dumps(out))
