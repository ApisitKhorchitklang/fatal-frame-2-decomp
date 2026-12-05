#!/usr/bin/env python3
"""Generate the splat config and symbol list for Fatal Frame II (US) from the
ELF's own symbol table and .mdebug debug info. Run: gen_config.py SLUS_207.66"""
import struct, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from mdebug import load
import data_split

TEXT_OFF, TEXT_VRAM = 0x1000, 0x100000
off2vram = lambda o: o - TEXT_OFF + TEXT_VRAM
vram2off = lambda v: v - TEXT_VRAM + TEXT_OFF

def clean(name):
    base = name.split('/')[-1]
    base = re.sub(r'\.(c|cc|cpp|s|S)$', '', base)
    return re.sub(r'[^A-Za-z0-9_]', '_', base)

def main(elf, outdir):
    H, fds = load(elf)
    data = open(elf, 'rb').read()
    # Each object file shows up in .mdebug as a run of file descriptors that
    # share rfdBase: the .c file first, then headers with code or data in it.
    procs = {}
    for fd in fds:
        syms = fd['syms']
        for i, s in enumerate(syms):
            if s[0] in (6, 14):
                for t in syms[i + 1:]:
                    if t[0] == 8 and t[4] == s[4]:
                        procs[s[3]] = (s[4], t[3], s[0] == 14)
                        break
    objs = {}
    for i, fd in enumerate(fds):
        objs.setdefault(fd['rfdBase'], []).append(i)
    obj_of = {}
    obj_list = []
    for key in sorted(objs):
        members = objs[key]
        prim = next((i for i in members if re.search(r'\.(c|cc|cpp|s|S)$', fds[i]['name'])), members[0])
        for i in members:
            obj_of[i] = len(obj_list)
        text = [s[3] for i in members for s in fds[i]['syms'] if s[0] in (6, 14) and 0x100000 <= s[3] < 0x2618d0]
        obj_list.append({'fd': prim, 'name': fds[prim]['name'], 'text': min(text) if text else None})
    seen = {}
    for o in obj_list:
        n = clean(o['name'])
        if n in seen:
            seen[n] += 1; n = f"{n}_{seen[n]}"
        else:
            seen[n] = 0
        sub = 'lib' if o['name'].startswith(('/usr/local/sce', '../')) else 'game'
        o['path'] = f"{sub}/{n}"
    subs = sorted((o['text'], o['path']) for o in obj_list if o['text'] is not None)
    subs[0] = (0x100000, subs[0][1])  # crt0 starts at the top of .text
    root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
    lines = []
    for vram, path in subs:
        kind = 'c' if os.path.exists(os.path.join(root, 'src', path + '.c')) else 'asm'
        lines.append(f"          - [0x{vram2off(vram):x}, {kind}, {path}]")
    lines.append("          - [0x1628d0, bin, vutext]")
    lines.append("          - [0x16c330, bin, ctors_dtors_reginfo]")
    # data, split per object
    text_ranges = []
    for j, (vram, path) in enumerate(subs):
        o = next(o for o in obj_list if o['path'] == path)
        text_ranges.append((vram, subs[j + 1][0] if j + 1 < len(subs) else 0x2618d0, o['fd']))
    regions = data_split.split(H, fds, data, text_ranges)
    used = {}
    # A decompiled C file always supplies its own .rodata (strings, jump
    # tables). It supplies other sections when it says so on a line like
    #   /* owns: data sdata sbss bss */
    owns = {}
    for o in obj_list:
        src = os.path.join(root, 'src', o['path'] + '.c')
        if os.path.exists(src):
            m = re.search(r'owns:([a-z ]+)\*/', open(src).read())
            owns[o['path']] = {'rodata'} | set(m.group(1).split() if m else [])

    def emit(sec, kind):
        out = []
        start, _ = data_split.SECTIONS[sec]
        last = None
        for a, fdi in regions[sec]:
            o = obj_list[obj_of[fdi]]
            if last is o['path']:
                continue
            if not out:
                a = start
            out.append((a, o['path']))
            last = o['path']
        # drop empty parts (two owners starting at the same address)
        out = [p for k, p in enumerate(out) if k + 1 == len(out) or out[k + 1][0] != p[0]]
        for a, path in out:
            n = used.get(path, 0)
            used[path] = n + 1
            name = path if n == 0 else f"{path}_{sec}{n}"
            single = sum(1 for _, p2 in out if p2 == path) == 1
            k = kind
            if sec in owns.get(path, ()) and single:
                k, name = '.' + kind, path
            if sec in ('sbss', 'bss'):
                lines.append(f"          - {{ start: 0x244f90, type: {k}, vram: 0x{a:x}, name: {name} }}")
            else:
                lines.append(f"          - [0x{vram2off(a):x}, {k}, {name}]")
    emit('data', 'data')
    lines.append("          - [0x20d010, bin, eh_frame]")
    emit('rodata', 'rodata')
    lines.append("          - [0x240580, rodatabin, gcc_except_table]")
    lines.append("          - [0x240700, rodatabin, lit4]")
    emit('sdata', 'sdata')
    emit('sbss', 'sbss')
    emit('bss', 'bss')
    yaml = f"""name: Fatal Frame II (US)
sha1: {__import__('hashlib').sha1(data).hexdigest()}
options:
    basename: SLUS_207.66
    target_path: SLUS_207.66
    base_path: ../..
    asm_path: asm/us
    src_path: src
    build_path: build/us
    asset_path: assets/us
    ld_script_path: build/us/SLUS_207.66.ld
    compiler: EEGCC
    platform: ps2
    find_file_boundaries: False
    string_encoding: EUC-JP
    rodata_string_guesser_level: 0
    data_string_guesser_level: 0
    create_undefined_funcs_auto: False
    create_undefined_syms_auto: True
    undefined_funcs_auto_path: config/us/undefined_funcs_auto.txt
    undefined_syms_auto_path: config/us/undefined_syms_auto.txt
    symbol_addrs_path: config/us/symbol_addrs.txt
    disasm_unknown: True
    subalign: null
    named_regs_for_c_funcs: False
    gp_value: 0x3476f0
    ld_bss_is_noload: True
    ld_align_segment_start: null
    ld_align_section_vram_end: False
    ld_align_segment_vram_end: False
    use_legacy_include_asm: False
    section_order: [".text", ".data", ".rodata", ".sdata", ".sbss", ".bss"]
segments:
    - [0x0, databin, elf_header]
    - name: main
      type: code
      start: 0x1000
      vram: 0x100000
      bss_size: 0xd4f4c
      align: 1
      subsegments:
{chr(10).join(lines)}
    - [0x244f90, databin, debug_and_symbols]
    - [0x{len(data):x}]
"""
    open(os.path.join(outdir, 'ff2.us.yaml'), 'w').write(yaml)
    # symbols: every procedure from .mdebug, plus globals from .symtab
    out = []
    names = set()
    addrs = set()
    # .mdebug sometimes names a procedure after a weak template instance
    # defined in the same file; prefer the global name from .symtab.
    symfuncs = elf_global_funcs(data)
    for addr, (name, size, static) in list(procs.items()):
        if addr in symfuncs and symfuncs[addr] != name:
            procs[addr] = (symfuncs[addr], size, static)
    for addr, (name, size, static) in sorted(procs.items()):
        if not (0x100000 <= addr < 0x2618d0) or name in names:
            continue
        names.add(name); addrs.add(addr)
        out.append(f"{name} = 0x{addr:X}; // type:func size:0x{size:X}")
    # weak functions (template instances) that .mdebug does not list
    for addr, name in sorted(elf_global_funcs(data, 2).items()):
        if 0x100000 <= addr < 0x2618d0 and name not in names and addr not in addrs:
            names.add(name); addrs.add(addr)
            out.append(f"{name} = 0x{addr:X}; // type:func")
    # file-scope variables named in .mdebug (stStatic/stGlobal in data/bss classes)
    seen_names = {}
    for fd in fds:
        for st, sc, idx, val, nm in fd['syms']:
            if st in (1, 2) and sc in (2, 3, 13, 14, 15) and 0x26b400 <= val < 0x418f4c and nm and not nm.startswith(('_$', '__FRAME')):
                seen_names.setdefault(nm, set()).add(val)
    for fd in fds:
        for st, sc, idx, val, nm in fd['syms']:
            if st in (1, 2) and sc in (2, 3, 13, 14, 15) and 0x26b400 <= val < 0x418f4c and nm in seen_names:
                if len(seen_names[nm]) > 1 or nm in names or val in addrs or not re.match(r'^[A-Za-z_][\w]*$', nm):
                    continue
                names.add(nm); addrs.add(val)
                out.append(f"{nm} = 0x{val:X};")
    # .symtab objects
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2e)
    secs = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    symtab = [s for s in secs if s[1] == 2][0]
    strtab = secs[symtab[6]]
    for i in range(symtab[5] // 16):
        st_name, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', data, symtab[4] + i * 16)
        if info & 0xf != 1 or not (0x26b400 <= val < 0x418f4c):
            continue
        nm = data[strtab[4] + st_name:data.index(b'\0', strtab[4] + st_name)].decode('latin1')
        if info >> 4 != 1 and val in addrs:
            continue
        if nm in names or val in addrs or not re.match(r'^[A-Za-z_.$][\w.$]*$', nm):
            continue
        names.add(nm); addrs.add(val)
        out.append(f"{nm} = 0x{val:X}; " + (f" // size:0x{size:X}" if size else ""))
    open(os.path.join(outdir, 'symbol_addrs.txt'), 'w').write("\n".join(out) + "\n")
    print(len(subs), 'text files,', len(lines) - len(subs), 'data parts,', len(out), 'symbols')

def elf_global_funcs(data, bind=1):
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2e)
    secs = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    symtab = [s for s in secs if s[1] == 2][0]
    strtab = secs[symtab[6]]
    res = {}
    for i in range(symtab[5] // 16):
        st_name, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', data, symtab[4] + i * 16)
        if info & 0xf == 2 and info >> 4 == bind:
            res[val] = data[strtab[4] + st_name:data.index(b'\0', strtab[4] + st_name)].decode('latin1')
    return res

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
