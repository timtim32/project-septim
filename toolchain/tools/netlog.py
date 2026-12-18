# Summarises a co-op netlog (openspec: coop-transport "Netlog"): bytes and bytes per second per direction, lane and
# message type, and the totals.
#
#   python -I netlog.py <run folder or coop-netlog.bin> [--from SECONDS] [--to SECONDS] [--json]
#
# A netlog is an 8-byte header ("SPNL", version 1) and 28-byte records: time in ms (double), frame, direction (0 sent,
# 1 received), lane (0 reliable, 1 unreliable), message type, peer, payload size, reserved (src/Coop/core/Netlog.h).
import argparse, json, os, struct, sys

TYPES = {1: 'Hello', 2: 'Welcome', 3: 'Refuse', 4: 'TimeWeather', 5: 'PlayerState', 6: 'PlayerJoined',
         7: 'PlayerLeft'}
LANES = {0: 'reliable', 1: 'unreliable'}
DIRS = {0: 'sent', 1: 'received'}
RECORD = struct.Struct('<dIBBHIII')


def read(path):
    if os.path.isdir(path):
        path = os.path.join(path, 'coop-netlog.bin')
    with open(path, 'rb') as f:
        data = f.read()
    if data[:4] != b'SPNL' or struct.unpack_from('<I', data, 4)[0] != 1:
        sys.exit(f'netlog: {path} is not a version 1 netlog')
    recs = []
    for off in range(8, len(data) - RECORD.size + 1, RECORD.size):
        t, frame, direction, lane, mtype, peer, size, _ = RECORD.unpack_from(data, off)
        recs.append(dict(time_ms=t, frame=frame, direction=direction, lane=lane, type=mtype, peer=peer, size=size))
    return recs


def summarise(recs, t_from=None, t_to=None):
    if not recs:
        return dict(seconds=0, records=0, totals={}, by_type=[])
    t0 = recs[0]['time_ms']
    sel = [r for r in recs if (t_from is None or r['time_ms'] - t0 >= t_from * 1000)
           and (t_to is None or r['time_ms'] - t0 <= t_to * 1000)]
    if not sel:
        return dict(seconds=0, records=0, totals={}, by_type=[])
    secs = max((sel[-1]['time_ms'] - sel[0]['time_ms']) / 1000.0, 1e-3)
    groups, totals = {}, {}
    for r in sel:
        key = (DIRS[r['direction']], LANES.get(r['lane'], str(r['lane'])), TYPES.get(r['type'], str(r['type'])))
        g = groups.setdefault(key, [0, 0])
        g[0] += 1
        g[1] += r['size']
        tk = f"{key[0]} {key[1]}"
        totals[tk] = totals.get(tk, 0) + r['size']
    by_type = [dict(direction=k[0], lane=k[1], type=k[2], messages=v[0], bytes=v[1],
                    bytes_per_sec=round(v[1] / secs, 1)) for k, v in sorted(groups.items())]
    return dict(seconds=round(secs, 3), records=len(sel),
                totals={k: dict(bytes=v, bytes_per_sec=round(v / secs, 1)) for k, v in sorted(totals.items())},
                by_type=by_type)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('path')
    ap.add_argument('--from', dest='t_from', type=float)
    ap.add_argument('--to', dest='t_to', type=float)
    ap.add_argument('--json', action='store_true')
    a = ap.parse_args()
    s = summarise(read(a.path), a.t_from, a.t_to)
    if a.json:
        print(json.dumps(s, indent=1))
        return
    print(f"{s['records']} messages over {s['seconds']} s")
    for k, v in s['totals'].items():
        print(f"  {k:<20} {v['bytes']:>10} B  {v['bytes_per_sec']:>10.1f} B/s")
    for g in s['by_type']:
        print(f"    {g['direction']:<8} {g['lane']:<10} {g['type']:<13} {g['messages']:>7} msgs {g['bytes']:>10} B"
              f" {g['bytes_per_sec']:>10.1f} B/s")


if __name__ == '__main__':
    main()
