#!/usr/bin/env python3
"""Maps the shader hashes in RHI.log ("Shader usage" lines, replacement registry) to their package entries.

The hash is FNV-1a 64 over the D3D9 bytecode, as HashBytes in src/RHI/Vulkan/VkCommon.h.
Usage: shader_names.py <game Data/Shaders dir> [RHI.log ...]
With logs: prints each "Shader usage" line with its package entry. Without: prints every entry's hash.
"""
import os
import re
import struct
import sys


def fnv1a64(data):
    h = 1469598103934665603
    for b in data:
        h ^= b
        h = (h * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h


def entries(shader_dir):
    names = {}
    for file in sorted(os.listdir(shader_dir)):
        if not (file.startswith("shaderpackage") and file.endswith(".sdp")):
            continue
        with open(os.path.join(shader_dir, file), "rb") as f:
            raw = f.read()
        magic, count, size = struct.unpack_from("<III", raw, 0)
        if magic != 0x64:
            continue
        data = raw[12:12 + size]
        off = 0
        for _ in range(count):
            if off + 0x104 > len(data):
                break
            name = data[off:off + 0x100].split(b"\0", 1)[0].decode("latin-1")
            (n,) = struct.unpack_from("<I", data, off + 0x100)
            code = data[off + 0x104:off + 0x104 + n]
            names.setdefault(fnv1a64(code), set()).add(file.replace("shaderpackage", "").replace(".sdp", "") + ":" + name)
            off += 0x104 + n
    return names


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    names = entries(sys.argv[1])
    if len(sys.argv) == 2:
        for h, n in sorted(names.items()):
            print("%016x %s" % (h, " ".join(sorted(n))))
        return 0
    pat = re.compile(r"Shader usage: ps ([0-9a-f]{16}) (.*)")
    for log in sys.argv[2:]:
        print("== %s" % log)
        for line in open(log, errors="replace"):
            m = pat.search(line)
            if m:
                h = int(m.group(1), 16)
                pkgs = sorted(names.get(h, {"?"}))
                short = sorted({p.split(":", 1)[1] for p in pkgs if ":" in p}) or pkgs
                print("%-14s %s  (%s)" % (" ".join(short), m.group(2), m.group(1)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
