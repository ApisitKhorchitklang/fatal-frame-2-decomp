#!/usr/bin/env python3
"""Assemble, link and checksum the US build. Run from the repo root."""
import subprocess, sys, os, hashlib, re
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
CROSS = os.environ.get('CROSS', 'mips-ps2-decompals-')
# Fatal Frame II was built with Sony's ee-gcc 2.96 (decomp.me's "ee-gcc2.96"),
# compiling the game's .c files as C++.
CC = os.environ.get('EE_GCC', str(Path(__file__).resolve().parent / 'cc/ee-gcc2.96/bin/ee-gcc'))
CFLAGS = ['-x', 'c++', '-O2', '-G8', '-Iinclude']
ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / 'build/us'
LD = BUILD / 'SLUS_207.66.ld'

def objs_from_ld():
    return re.findall(r'(build/us/\S+\.o)', LD.read_text())

def build_obj(o):
    o = ROOT / o
    rel = o.relative_to(BUILD)
    src = ROOT / str(rel)[:-2]  # e.g. asm/us/game/CBuff.s
    o.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix == '.bin':
        wrap = o.with_suffix('.s')
        wrap.write_text(f'.section .data\n.incbin "{src}"\n')
        src = wrap
    if src.suffix == '.c':
        asm = o.with_suffix('.s')
        r = subprocess.run([CC, *CFLAGS, '-S', '-o', str(asm), str(src)], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            return f"{src}: {r.stderr[:2000]}"
        # Sony's own assembler: it expands `move` to `daddu` like the original
        cmd = [str(Path(CC).parent / 'ee-as'), '-EL', '-G8', '-o', str(o), str(asm)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        return f"{asm}: {r.stderr[:2000]}" if r.returncode else None
    cmd = [CROSS + 'as', '-no-pad-sections', '-EL', '-march=5900', '-mabi=eabi', '-I', str(ROOT / 'include'), '-o', str(o), str(src)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        return f"{src}: {r.stderr[:2000]}"

def patch_ld():
    # .bss starts at its own page-aligned address, not straight after .sdata
    t = LD.read_text()
    t = t.replace('.main_bss (NOLOAD) :', '.main_bss 0x344000 (NOLOAD) :')
    LD.write_text(t)

def align_data_asm():
    # gcc aligns each object's .data/.sdata/.sbss/.bss to 8 and .rodata to 8 or 16. The split
    # data files carry no alignment of their own, so after a C object that ends
    # short of the boundary the next part would start too early.
    for f in (ROOT / 'asm/us/data').rglob('*.s'):
        t = f.read_text()
        if '.align' in t.split('glabel', 1)[0]:
            continue
        m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ', t) or re.search(r'/\* ([0-9A-F]{8}) \*/', t)
        sec = re.search(r'\.section (\.\w+)[^\n]*', t)
        if not m or not sec:
            continue
        vram = int(m.group(1), 16)
        n = 4 if sec.group(1) == '.rodata' and vram % 16 == 0 else 3
        if vram % (1 << n) == 0:
            t = t.replace(sec.group(0), sec.group(0) + f'\n.align {n}', 1)
            f.write_text(t)

def main():
    patch_ld()
    align_data_asm()
    objs = objs_from_ld()
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        errs = [e for e in ex.map(build_obj, objs) if e]
    if errs:
        print('\n'.join(errs[:10])); sys.exit(1)
    elf = BUILD / 'SLUS_207.66.elf'
    t = ['-T', str(ROOT / 'config/us/undefined_syms_auto.txt')] if (ROOT / 'config/us/undefined_syms_auto.txt').exists() else []
    r = subprocess.run([CROSS + 'ld', '--no-warn-rwx-segments', '-EL', *t, '-Map', str(BUILD / 'SLUS_207.66.map'), '-T', str(LD), '-o', str(elf)], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        print(r.stderr[:4000]); sys.exit(1)
    out = BUILD / 'SLUS_207.66'
    subprocess.run([CROSS + 'objcopy', '-O', 'binary', str(elf), str(out)], check=True)
    want = (ROOT / 'SLUS_207.66').read_bytes()
    got = out.read_bytes()
    if hashlib.sha1(got).digest() == hashlib.sha1(want).digest():
        print('OK: build/us/SLUS_207.66 matches the original byte for byte'); return
    n = min(len(got), len(want))
    first = next((i for i in range(n) if got[i] != want[i]), n)
    print(f'MISMATCH: sizes {len(got):#x} vs {len(want):#x}, first difference at {first:#x}'); sys.exit(1)

if __name__ == '__main__':
    main()
