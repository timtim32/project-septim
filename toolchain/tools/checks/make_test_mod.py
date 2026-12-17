#!/usr/bin/env python3
"""A small test mod for the launcher and mod-overlay checks (openspec: mod-overlay), written three ways:
  python3 toolchain/tools/checks/make_test_mod.py OUT_DIR
OUT_DIR/SeptimTestMod/            a folder: SeptimTestMod.esp (one global, SeptimTestGlobal = 42, master Oblivion.esm)
                                  and textures/sky/sun.dds (a 4x4 magenta texture over the game's sun)
OUT_DIR/SeptimTestZip.zip         the same inside Data/ in a zip, so the data root has to be found
OUT_DIR/SeptimTestOmod.omod       the same as an OMOD (data and plugins as raw LZMA streams with .crc lists)
Prints {"folder": ..., "zip": ..., "omod": ..., "global": "SeptimTestGlobal", "value": 42}."""
import json, lzma, os, struct, sys, zipfile, zlib


def sub(kind, data):
    return kind + struct.pack('<H', len(data)) + data


def record(kind, form_id, data, flags=0):
    return kind + struct.pack('<IIII', len(data), flags, form_id, 0) + data


def esp():
    hedr = sub(b'HEDR', struct.pack('<fiI', 1.0, 1, 0x801))
    tes4 = record(b'TES4', 0, hedr + sub(b'CNAM', b'Project Septim checks\0') + sub(b'MAST', b'Oblivion.esm\0')
                  + sub(b'DATA', struct.pack('<Q', 0)))
    glob = record(b'GLOB', 0x01000800, sub(b'EDID', b'SeptimTestGlobal\0') + sub(b'FNAM', b'f')
                  + sub(b'FLTV', struct.pack('<f', 42.0)))
    grup = b'GRUP' + struct.pack('<I', 20 + len(glob)) + b'GLOB' + struct.pack('<iI', 0, 0) + glob
    return tes4 + grup


def dds():
    # 4x4 A8R8G8B8, no mips
    pf = struct.pack('<II4sIIIII', 32, 0x41, b'\0\0\0\0', 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000)
    head = struct.pack('<IIIIIII', 124, 0x100F, 4, 4, 16, 0, 1) + b'\0' * 44 + pf + struct.pack('<IIIII', 0x1000, 0, 0, 0, 0)
    return b'DDS ' + head + b'\xff\x00\xff\xff' * 16


def crc_list(files):
    out = b''
    for name, data in files:
        n = name.encode()
        ln, enc = len(n), b''
        while True:
            b = ln & 0x7F
            ln >>= 7
            enc += bytes([b | (0x80 if ln else 0)])
            if not ln:
                break
        out += enc + n + struct.pack('<Iq', zlib.crc32(data) & 0xFFFFFFFF, len(data))
    return out


def lzma_raw(data):
    # .lzma (alone) is props(5) + size(8) + stream; OMODs keep props + stream only
    alone = lzma.compress(data, format=lzma.FORMAT_ALONE, filters=[{'id': lzma.FILTER_LZMA1, 'dict_size': 1 << 20}])
    return alone[:5] + alone[13:]


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    plugin, tex = esp(), dds()
    folder = os.path.join(out, 'SeptimTestMod')
    os.makedirs(os.path.join(folder, 'textures', 'sky'), exist_ok=True)
    open(os.path.join(folder, 'SeptimTestMod.esp'), 'wb').write(plugin)
    open(os.path.join(folder, 'textures', 'sky', 'sun.dds'), 'wb').write(tex)
    zpath = os.path.join(out, 'SeptimTestZip.zip')
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('SeptimTestZip/readme.txt', 'A test mod.\n')
        z.writestr('SeptimTestZip/Data/SeptimTestZip.esp', plugin)
        z.writestr('SeptimTestZip/Data/textures/sky/sun.dds', tex)
    opath = os.path.join(out, 'SeptimTestOmod.omod')
    data_files = [('textures\\sky\\sun.dds', tex)]
    plugin_files = [('SeptimTestOmod.esp', plugin)]
    with zipfile.ZipFile(opath, 'w', zipfile.ZIP_STORED) as z:
        z.writestr('config', b'\x04')
        z.writestr('data.crc', crc_list(data_files))
        z.writestr('data', lzma_raw(b''.join(d for _, d in data_files)))
        z.writestr('plugins.crc', crc_list(plugin_files))
        z.writestr('plugins', lzma_raw(b''.join(d for _, d in plugin_files)))
        z.writestr('script', b'\x00; a script, which the launcher does not run\n')
    print(json.dumps({'folder': folder, 'zip': zpath, 'omod': opath, 'global': 'SeptimTestGlobal', 'value': 42}))


if __name__ == '__main__':
    main()
