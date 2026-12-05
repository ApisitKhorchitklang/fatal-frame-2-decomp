#!/usr/bin/env python3
"""Turn `extern float D_xxx;` lit4 pool references in a C file into float
literals plus the `/* lit4: ... */` comment that build.py uses.
usage: lit4ify.py SLUS_207.66 src/game/name.c   (run from the repo root)"""
import re, struct, subprocess, sys
LIT4_VRAM, LIT4_OFF = 0x33F700, 0x240700
elf, path = sys.argv[1], sys.argv[2]
data = open(elf, 'rb').read()
src = open(path).read()
syms = re.findall(r'^extern (?:const )?float (D_00(3[34][0-9A-F]{4}));\n', src, re.M)
vals = {}
for name, addr in syms:
    a = int(addr, 16)
    if not LIT4_VRAM <= a < 0x3408B0:
        continue
    (v,) = struct.unpack('<f', data[LIT4_OFF + a - LIT4_VRAM:][:4])
    vals['D_00' + addr] = v
    src = re.sub(r'^extern (?:const )?float D_00%s;\n' % addr, '', src, flags=re.M)
    src = re.sub(r'\bD_00%s\b' % addr, repr(v) + 'f', src)
open(path, 'w').write(src)
cc = 'tools/cc/ee-gcc2.96/bin/ee-gcc'
asm = subprocess.run([cc, '-x', 'c++', '-O2', '-G8', '-Iinclude', '-S', '-o', '-', path],
                     capture_output=True, text=True).stdout
order = []
for m in re.finditer(r'li\.s\s+\$f\d+,(\S+)', asm):
    v = float(m.group(1))
    if not struct.unpack('<I', struct.pack('<f', v))[0] & 0xFFFF:
        continue
    # gcc 2.96 reads decimal literals a few ulps off, so take the closest entry
    hit = sorted(vals, key=lambda k: abs(vals[k] - v))
    ok = hit and abs(vals[hit[0]] - v) <= abs(v) * 1e-6
    order.append(hit[0] if ok else '?%r' % v)
src = re.sub(r'/\* lit4:[^*]*\*/\n', '', src)
src = src.replace('\n', '\n/* lit4: %s */\n' % ' '.join(order), 1) if order else src
open(path, 'w').write(src)
print(' '.join(order))
