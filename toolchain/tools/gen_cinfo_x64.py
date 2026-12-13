# Generates src/BSHavok/bhkCinfoLayout64.inl: per bhk class, a field map from the 32-bit cinfo image in .nif files
# to the 64-bit cinfo struct. Builds x86 and x64 probe PDBs of every cinfo type and matches leaf fields by path.
#   usage: python -I toolchain\tools\gen_cinfo_x64.py [--verbose]
import glob, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import pdbtype as P
import build_x64 as B

ROOT = B.ROOT
BSH = os.path.join(ROOT, 'src', 'BSHavok')
OUTDIR = os.path.join(B.OUT, 'cinfo_probe')
OUT_INL = os.path.join(BSH, 'bhkCinfoLayout64.inl')
VERBOSE = '--verbose' in sys.argv


def parse_classes():
    classes = {}
    num = r'(0x[0-9a-fA-F]+|\d+)'
    for path in glob.glob(os.path.join(BSH, '*.h')):
        text = open(path, encoding='latin-1').read()
        for m in re.finditer(r'^class\s+(\w+)\s*:\s*public\s+(\w+)', text, re.M):
            body_end = text.find('\n};', m.end())
            body = text[m.end():body_end]
            c = classes.setdefault(m.group(1), {})
            c.update(base=m.group(2), header=os.path.basename(path))
            s = re.search(r'QCinfoSize\(\)\s*\{\s*return\s+' + num + r'\s*;', body)
            if s:
                c['size'] = int(s.group(1), 0)
    for path in glob.glob(os.path.join(BSH, '*.h')) + glob.glob(os.path.join(BSH, '*.cpp')):
        text = open(path, encoding='latin-1').read()
        for m in re.finditer(r'UInt32\s+(\w+)::QCinfoSize\(\)\s*\{\s*return\s+' + num + r'\s*;', text):
            classes.setdefault(m.group(1), {})['size'] = int(m.group(2), 0)
        for m in re.finditer(r'hkSerializableCinfo\*\s+(\w+)::CreateCinfo\(bool&\s*\w+\)\s*\{(.*?)\n\}', text, re.S):
            n = re.search(r'new\s+(\w+)', m.group(2))
            if n:
                classes.setdefault(m.group(1), {})['cinfo'] = n.group(1)
    resolved = {}
    for name, c in classes.items():
        size = cinfo = None
        k, seen = name, set()
        while k in classes and k not in seen:
            seen.add(k)
            size = size if size is not None else classes[k].get('size')
            cinfo = cinfo or classes[k].get('cinfo')
            k = classes[k].get('base')
        if size and cinfo and size > 1 and 'header' in c:
            resolved[name] = dict(size=size, cinfo=cinfo, header=c['header'])
    return resolved


def build_probe(classes):
    os.makedirs(OUTDIR, exist_ok=True)
    headers = sorted({c['header'] for c in classes.values()})
    cinfos = sorted({c['cinfo'] for c in classes.values()})
    src = ['// generated probe'] + ['#include "BSHavok/%s"' % h for h in headers] + ['extern "C" {']
    for i, t in enumerate(cinfos):
        src.append('__declspec(dllexport) %s* g_probe%d;' % (t, i))
    src.append('}')
    cpp = os.path.join(OUTDIR, 'probe.cpp')
    open(cpp, 'w').write('\n'.join(src) + '\n')
    env = B.load_env()
    unit = next(u for u in B.collect({'BSHavok'}, '') if u.project == 'BSHavok')
    pdbs = {}
    for arch, defines in (('x86', [d for d in B.EXTRA_DEFINES if d != 'VIBLIVION']),
                          ('x64', B.EXTRA_DEFINES)):
        bindir = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', arch)
        obj = os.path.join(OUTDIR, 'probe_%s.obj' % arch)
        args = ([os.path.join(bindir, 'cl.exe'), '/nologo', '/c'] + [f for f in unit.flags if f != '/O2'] + ['/Od'] +
                ['/D' + d for d in defines] + ['/I' + i for i in unit.includes] + ['/I' + os.path.join(ROOT, 'src'),
                '/Fo' + obj, cpp])
        p = subprocess.run(args, cwd=unit.pdir, env=env, capture_output=True, text=True, errors='replace')
        if p.returncode:
            sys.exit('probe compile (%s) failed:\n%s' % (arch, p.stdout[-4000:]))
        dll = os.path.join(OUTDIR, 'probe_%s.dll' % arch)
        p = subprocess.run([os.path.join(bindir, 'link.exe'), '/nologo', '/DLL', '/NOENTRY', '/NODEFAULTLIB', '/DEBUG', '/FORCE:UNRESOLVED',
                            '/MACHINE:' + ('X86' if arch == 'x86' else 'X64'), '/OUT:' + dll, obj],
                           env=env, capture_output=True, text=True, errors='replace')
        if not os.path.exists(os.path.splitext(dll)[0] + '.pdb'):
            sys.exit('probe link (%s) failed:\n%s' % (arch, p.stdout[-4000:]))
        pdbs[arch] = os.path.splitext(dll)[0] + '.pdb'
    return pdbs


class Pdb:
    def __init__(self, path, base):
        self.base = P.dbg.SymLoadModuleExW(P.H, None, path, None, base, 0x1000000, None, 0)
        if not self.base:
            sys.exit('cannot load %s' % path)

    def type_id(self, name):
        import ctypes
        buf = ctypes.create_string_buffer(88 + 2048)
        ctypes.c_uint32.from_buffer(buf, 0).value = 88
        ctypes.c_uint32.from_buffer(buf, 80).value = 1000
        if not P.dbg.SymGetTypeFromNameW(P.H, self.base, name, buf):
            return None
        return ctypes.c_uint32.from_buffer(buf, 4).value

    def length(self, tid):
        import ctypes
        return P.info(self.base, tid, P.TI_GET_LENGTH, ctypes.c_uint64) or 0

    def leaves(self, tid, path='', off=0, out=None):
        out = [] if out is None else out
        b = self.base
        tag = P.info(b, tid, P.TI_GET_SYMTAG)
        if tag == 17:  # typedef
            return self.leaves(P.info(b, tid, P.TI_GET_TYPEID), path, off, out)
        if tag == 11 and path and path.rsplit('::', 1)[-1].find('.') >= 0 and not P.has_ptr(b, tid):
            # pointer-free member struct (vectors, matrices): one leaf, same layout on both sides
            out.append((path, off, self.length(tid), False))
            return out
        if tag == 11:  # UDT
            kids = P.children(b, tid)
            if P.info(b, tid, 24) == 2:  # TI_GET_UDTKIND: union -> keep only its first member
                kids = [c for c in kids if P.info(b, c, P.TI_GET_SYMTAG) == 7][:1]
            for c in kids:
                ct = P.info(b, c, P.TI_GET_SYMTAG)
                if ct == 25:
                    continue  # vtable pointer: keep the one the constructor set, never the file's
                elif ct == 18:
                    bt = P.info(b, c, P.TI_GET_TYPEID)
                    self.leaves(bt, path + '::' + (P.name(b, bt) or '?'), off + (P.info(b, c, P.TI_GET_OFFSET) or 0), out)
                elif ct == 7 and P.info(b, c, P.TI_GET_DATAKIND) == 7:  # member data
                    self.leaves(P.info(b, c, P.TI_GET_TYPEID), path + '.' + (P.name(b, c) or '?'),
                                off + (P.info(b, c, P.TI_GET_OFFSET) or 0), out)
            return out
        if tag == 15:  # array
            et = P.info(b, tid, P.TI_GET_TYPEID)
            n = P.info(b, tid, P.TI_GET_COUNT) or 0
            es = self.length(et)
            for i in range(n):
                self.leaves(et, '%s[%d]' % (path, i), off + i * es, out)
            return out
        out.append((path, off, self.length(tid), tag == 14))
        return out


def layout(p86, p64, cinfo, size):
    t86, t64 = p86.type_id(cinfo), p64.type_id(cinfo)
    if t86 is None or t64 is None:
        return None, 'type %s not in probe PDBs' % cinfo
    l86 = {}
    for path, off, sz, ptr in p86.leaves(t86):
        l86.setdefault(path, (off, sz, ptr))
    l64 = {path: (off, sz, ptr) for path, off, sz, ptr in p64.leaves(t64)}
    fields, seen, covered = [], set(), set()
    for path, (o86, s86, ptr) in sorted(l86.items(), key=lambda kv: kv[1][0]):
        if o86 + s86 > size or path not in l64:
            continue
        o64, s64, ptr64 = l64[path]
        key = (o86, o64)
        if key in seen:
            continue  # union members / bitfields sharing a slot
        seen.add(key)
        if ptr and s86 != 4:
            return None, '%s: odd pointer size' % path
        if not ptr and s86 == 4 and s64 == 8:
            ptr = True  # user-data integer widened to hold a pointer: zero-extend
        elif not ptr and s86 != s64:
            return None, '%s: size %d vs %d' % (path, s86, s64)
        fields.append([o86, o64, s86, bool(ptr)])
        covered.update(range(o86, o86 + s86))
    # merge contiguous non-pointer runs with the same delta
    merged = []
    for f in sorted(fields):
        if merged and not f[3] and not merged[-1][3] and merged[-1][0] + merged[-1][2] == f[0] and \
                merged[-1][1] + merged[-1][2] == f[1] and merged[-1][2] + f[2] <= 255:
            merged[-1][2] += f[2]
        else:
            merged.append(list(f))
    gaps = [i for i in range(size) if i not in covered]
    note = ''
    if gaps:
        runs, start = [], gaps[0]
        for a, b in zip(gaps, gaps[1:] + [None]):
            if b != a + 1:
                runs.append('%X-%X' % (start, a)); start = b
        note = 'unmapped x86 bytes ' + ','.join(runs)
    return merged, note


def main():
    classes = parse_classes()
    pdbs = build_probe(classes)
    P.dbg.SymSetOptions(0x2)
    P.dbg.SymInitializeW(P.H, None, False)
    p86, p64 = Pdb(pdbs['x86'], 0x10000000), Pdb(pdbs['x64'], 0x20000000)
    lines = ['// Generated by toolchain/tools/gen_cinfo_x64.py -- do not edit.',
             '// 32-bit cinfo image (as stored in .nif files) -> 64-bit cinfo struct, per bhk class.', '']
    table = []
    for name in sorted(classes):
        c = classes[name]
        fields, note = layout(p86, p64, c['cinfo'], c['size'])
        if fields is None:
            print('SKIP %s: %s' % (name, note))
            continue
        if note or VERBOSE:
            print('%-36s %-36s size %3X %s' % (name, c['cinfo'], c['size'], note))
        lines.append('// %s: %s, %#x bytes%s' % (name, c['cinfo'], c['size'], ('; ' + note) if note else ''))
        lines.append('static const DiskField kCinfo_%s[] = {' % name)
        lines += ['    { 0x%X, 0x%X, %d, %s },' % (a, b, s, 'true' if p else 'false') for a, b, s, p in fields]
        lines.append('};')
        table.append('    { "%s", 0x%X, kCinfo_%s, VIBLIVION_DISK_COUNT(kCinfo_%s) },' % (name, c['size'], name, name))
    lines += ['', 'static const bhkCinfoLayout64 kCinfoLayouts64[] = {'] + table + ['};', '']
    open(OUT_INL, 'w', newline='\r\n').write('\n'.join(lines))
    print('wrote %s (%d classes)' % (OUT_INL, len(table)))


if __name__ == '__main__':
    main()
