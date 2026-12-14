#!/usr/bin/env python3
"""Generates src/RHI/Vulkan/ReplacementTable.inc: every pixel shader the engine compiles for lit world geometry, with
the HLSL file and macros its permutation was built from (replace-lighting-shader-families, design D2), and the
vertex shaders of the SpeedTree leaves and fronds, which sum their lights per vertex (design D5; entries *.vso).

The macro tables are the engine's own (src/BSShader/*Shader.cpp: an array of {pFilename, pMacros[]} next to each
CompilePixelShaderHLSL call that names a package entry); the bytecode and its FNV-1a 64 hash come from the game's
shader package (013, the one the game loads with 3.0 shaders and HDR on, RendererInfo.txt "Shader Package: 13"; the
lit SLS, PAR, SKIN, ... entries have the same bytecode in 010-019; HashBytes in src/RHI/Vulkan/VkCommon.h).

Usage: gen_replacement_table.py <game Data/Shaders dir> [--check]
  --check   compare with the checked-in include instead of writing it (exit 1 on a difference)
"""
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = os.path.join(ROOT, 'src', 'RHI', 'Vulkan', 'ReplacementTable.inc')
PACKAGE = 'shaderpackage013.sdp'
# The shader classes whose pixel shaders light world geometry, and their package prefixes.
SOURCES = [
    ('ShadowLightShader.cpp', 'SLS2'),
    ('ParallaxShader.cpp', 'PAR2'),
    ('SkinShader.cpp', 'SKIN2'),
    ('HairShader.cpp', 'HAIR2'),
    ('TallGrassShader.cpp', 'GRASS2'),
    ('DistantLODShader.cpp', 'DISTLOD2'),
    ('SpeedTreeLeafShader.cpp', 'STLEAF2'),
    ('SpeedTreeFrondShader.cpp', 'STFROND2'),
]
# Lighting30Shader::LoadPixelShaders at shader model 5 (package 013): these SM3Lighting.p entries compile with
# MAXLIGHTS=7, and every SM3LL entry (the few-lights version of 0-19) with MAXLIGHTS=4.
SM3_MODEL5_SEVEN = {0, 4, 5, 8, 0xB, 0xE, 0xF, 0x10, 0x11, 9, 0xC, 0x12, 0x13, 6, 7}
SLS2_LANDLO = 1   # ShadowLightShader.cpp: 1 from 1.2.0214 on (the LANDLO entry shifts the later entries by one)


def fnv1a64(data):
    h = 1469598103934665603
    for b in data:
        h ^= b
        h = (h * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h


def package(shader_dir):
    with open(os.path.join(shader_dir, PACKAGE), 'rb') as f:
        raw = f.read()
    magic, count, size = struct.unpack_from('<III', raw, 0)
    if magic != 0x64:
        sys.exit('not a shader package: ' + PACKAGE)
    data, off, out = raw[12:12 + size], 0, {}
    for _ in range(count):
        name = data[off:off + 0x100].split(b'\0', 1)[0].decode('latin-1')
        (n,) = struct.unpack_from('<I', data, off + 0x100)
        out[name] = data[off + 0x104:off + 0x104 + n]
        off += 0x104 + n
    return out


def dxso_info(code):
    """(sampler mask, float constant count) as the translator reports them (DxsoTranslator: samplers that an
    instruction reads, and the highest constant read that no def instruction defines, plus one; at least one)."""
    words = struct.unpack('<%dI' % (len(code) // 4), code[:len(code) // 4 * 4])
    major = (words[0] >> 8) & 0xFF
    defs, reads, mask, i = set(), 0, 0, 1
    while i < len(words):
        tok = words[i]
        op = tok & 0xFFFF
        if op == 0xFFFF:
            break
        if op == 0xFFFE:   # comment
            i += 1 + ((tok >> 16) & 0x7FFF)
            continue
        n = (tok >> 24) & 0xF if major >= 2 else None
        if n is None:
            sys.exit('ps_1_x is not handled')
        params = words[i + 1:i + 1 + n]
        if op == 0x51:   # def
            defs.add(params[0] & 0x7FF)
        elif op not in (0x1F, 0x30, 0x52):   # dcl, defb, defi
            for t in params:
                reg = ((t >> 28) & 7) | ((t >> 8) & 0x18)
                if reg == 2 and (t & 0x7FF) not in defs:
                    reads = max(reads, (t & 0x7FF) + 1)
                elif reg == 10:
                    mask |= 1 << (t & 0x7FF)
        i += 1 + n
    return mask, max(reads, 1)


def normalize(text):
    return re.sub(r'(\w)\s*\n\s*\[', r'\1[', text)   # identifiers split from their subscript across lines


def tables(text):
    """Array name -> index -> (file, [(macro, definition)]), for every {pFilename, pMacros} assignment in text."""
    idx = r'(\w+)\[(\d+)(\s*\+\s*SLS2_LANDLO)?\]'
    out = {}

    def slot(arr, i, landlo):
        return out.setdefault(arr, {}).setdefault(int(i) + (SLS2_LANDLO if landlo else 0), {'f': None, 'm': {}})

    for m in re.finditer(idx + r'\.pFilename\s*=\s*(?:"([^"]*)"|0)', text):
        slot(m.group(1), m.group(2), m.group(3))['f'] = m.group(4)
    for m in re.finditer(idx + r'\.pMacros\[(\d+)\]\.(Name|Definition)\s*=\s*(?:"([^"]*)"|(0))', text):
        e = slot(m.group(1), m.group(2), m.group(3))['m'].setdefault(int(m.group(4)), [None, ''])
        if m.group(5) == 'Name':
            e[0] = m.group(6) or ''   # 0: the table's terminator
        else:
            e[1] = m.group(6) or ''
    return out


def macro_string(e):
    names = []
    for k in sorted(e['m']):
        n, d = e['m'][k]
        if not n:
            break   # the terminator ends the list (later slots are leftovers)
        names.append(n + ('=' + d if d else ''))
    return ' '.join(names)


def entries(src_dir, prefix_file, prefix):
    """Package name -> (hlsl file, macro string) for one shader class."""
    text = normalize(open(os.path.join(src_dir, prefix_file), encoding='latin-1').read())
    # Each compile names its entry with sprintf(buf, "PREFIX%03i.pso", i or N) and reads ARRAY[i or N].pMacros; the
    # table is the one filled in the same function (the files reuse array names for the vertex shaders).
    rx = re.compile(r'sprintf\(\s*\w+\s*,\s*"' + prefix + r'%03i\.pso"\s*,\s*(\w+)\s*\);\s*[\w:]+\[[^\]]*\]\s*=\s*'
                    r'BSShader::CompilePixelShaderHLSL\([^,]+,\s*(\w+)\[(\w+)\]\.pMacros')
    out = {}
    for m in rx.finditer(text):
        arr = m.group(2)
        start = text.rfind('\n}\n', 0, m.start())
        found = tables(text[start if start >= 0 else 0:m.start()])
        loop = re.findall(r'for \((?:SInt32 )?' + re.escape(m.group(1)) + r' = (\w+); \w+ < (\w+);',
                          text[max(0, m.start() - 400):m.start()])
        if m.group(1).isdigit():
            idxs = [int(m.group(1))]
        elif loop:
            lo, hi = loop[-1]
            idxs = range(int(lo, 0), int(hi, 0))
        else:
            idxs = sorted(found.get(arr, {}))
        for i in idxs:
            e = found.get(arr, {}).get(i)
            if not e or not e['f']:
                continue
            out['%s%03d.pso' % (prefix, i)] = (e['f'].replace('\\\\', '/').replace('\\', '/'), macro_string(e))
    return out


# The vertex shaders that light per vertex and get a replacement (design D5): source file, package prefix.
VERTEX_SOURCES = [
    ('SpeedTreeLeafShader.cpp', 'STLEAF'),
    ('SpeedTreeFrondShader.cpp', 'STFROND'),
]


def vertex_entries(src_dir, prefix_file, prefix):
    """Package name -> (hlsl file, macro string) for one class's vertex shaders: sprintf(buf, "PREFIX%03i.vso", i)
    in a loop over the table whose pFilename the compile reads (the table filled in the same function)."""
    text = normalize(open(os.path.join(src_dir, prefix_file), encoding='latin-1').read())
    m = re.search(r'sprintf\(\s*\w+\s*,\s*"' + prefix + r'%03i\.vso"\s*,\s*(\w+)\s*\);\s*[\w:]+\[[^\]]*\]\s*=\s*'
                  r'BSShader::CompileVertexShaderHLSL\([^,]+,\s*(\w+)\[(\w+)\]\.pMacros', text)
    if not m:
        sys.exit('no vertex shader compile in ' + prefix_file)
    start = text.rfind('\n}\n', 0, m.start())
    found = tables(text[start if start >= 0 else 0:m.start()]).get(m.group(2), {})
    out = {}
    for i, e in sorted(found.items()):
        if e and e['f']:
            out['%s%03d.vso' % (prefix, i)] = (e['f'].replace('\\\\', '/').replace('\\', '/'), macro_string(e))
    return out


def lighting30(src_dir):
    """Package name -> (hlsl file, macro string) for Lighting30Shader's SM3Lighting.p entries (0-19 and SM3LL)."""
    text = normalize(open(os.path.join(src_dir, 'Lighting30Shader.cpp'), encoding='latin-1').read())
    a = text.index('void Lighting30Shader::LoadPixelShaders()')
    found = tables(text[a:text.index('const char* pcProfile', a)])['pshader']
    out = {}
    for i in range(20):
        e = found[i]
        hlsl = e['f'].replace('\\\\', '/').replace('\\', '/')
        macros = macro_string(e).split()
        for count, prefix in ((7 if i in SM3_MODEL5_SEVEN else None, 'SM3'), (4, 'SM3LL')):
            m = [('MAXLIGHTS=%d' % count if count and x.startswith('MAXLIGHTS=') else x) for x in macros]
            out['%s%03d.pso' % (prefix, i)] = (hlsl, ' '.join(m))
    return out


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    pkg = package(sys.argv[1])
    src_dir = os.path.join(ROOT, 'src', 'BSShader')
    rows = []
    groups = [entries(src_dir, file, prefix) for file, prefix in SOURCES] + [lighting30(src_dir)]
    groups += [vertex_entries(src_dir, file, prefix) for file, prefix in VERTEX_SOURCES]
    for group in groups:
        for name, (hlsl, macros) in sorted(group.items()):
            if name not in pkg:
                continue
            family = os.path.basename(hlsl).split('.')[0]
            # The vertex rows' replacements are patched translations: no sampler or constant layout to check.
            info = (0, 0) if name.endswith('.vso') else dxso_info(pkg[name])
            rows.append((fnv1a64(pkg[name]), name, family, macros) + info)
    lines = ['// Generated by toolchain/tools/gen_replacement_table.py from src/BSShader/*Shader.cpp and %s;' % PACKAGE,
             '// do not edit. {FNV-1a 64 of the bytecode, package entry, HLSL family, macros,',
             '// sampler mask, float constant count (0, 0 for the vertex shaders)}']
    seen = set()
    for h, name, family, macros, samplers, consts in rows:
        dup = ' // same bytecode as an earlier entry' if h in seen else ''
        seen.add(h)
        lines.append('{0x%016xull, "%s", "%s", "%s", 0x%02X, %d},%s' % (h, name, family, macros, samplers, consts, dup))
    text = '\n'.join(lines) + '\n'
    if '--check' in sys.argv:
        old = open(OUT).read() if os.path.exists(OUT) else ''
        print('up to date' if old == text else 'differs: run without --check')
        return 0 if old == text else 1
    open(OUT, 'w').write(text)
    print('%s: %d entries' % (os.path.relpath(OUT, ROOT), len(rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
