"""Work out which source file owns each piece of data, so data can be split
per file. Ownership comes from .mdebug (statics per file, globals with their
defining file) and, for unnamed data such as float constants, string literals
and jump tables, from which file's code refers to it."""
import struct
from bisect import bisect_right

SECTIONS = {  # name: (vram start, vram end)
    'data': (0x26b400, 0x30c010),
    'rodata': (0x330500, 0x33f558),
    'lit4': (0x33f700, 0x3408b0),
    'sdata': (0x340900, 0x343f90),
    'sbss': (0x344000, 0x3445e4),
    'bss': (0x344600, 0x418f4c),
}
SC_OK = {2, 3, 13, 14, 15}
GP = 0x3476f0
SKIP = ('__FRAME_BEGIN__', 'force_to_data', '_fbss', '_end', '_gp')

def section_of(a):
    for k, (s, e) in SECTIONS.items():
        if s <= a < e:
            return k

def named_anchors(H, fds):
    out = []  # (addr, fd index)
    for i, fd in enumerate(fds):
        for st, sc, idx, val, nm in fd['syms']:
            if st == 2 and sc in SC_OK and section_of(val) and nm not in SKIP:
                out.append((val, i))
    for ifd, st, sc, val, nm in H['exts']:
        if ifd >= 0 and st == 1 and sc in SC_OK and section_of(val) and nm not in SKIP:
            out.append((val, ifd))
    return out

LO_OPS = (0x09, 0x19, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2b, 0x31, 0x39, 0x37, 0x3f, 0x1e, 0x1f, 0x27)

def word(elf, a):
    return struct.unpack_from('<I', elf, a - 0x100000 + 0x1000)[0]

def branch_target(elf, a):
    """Target of the branch at a, or None if it is not a branch."""
    w = word(elf, a)
    op = w >> 26
    rt = (w >> 16) & 31
    off = (w & 0xffff) - 0x10000 if w & 0x8000 else w & 0xffff
    if op in (0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (op == 0x01 and rt in (0, 1, 2, 3)):
        return a + 4 + off * 4
    return None

def find_lo(elf, a, reg):
    """First use of reg as the base of an addiu/load/store from a on."""
    for k in range(8):
        w = word(elf, a + 4 * k)
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        if op in LO_OPS and rs == reg:
            imm = w & 0xffff
            return imm - 0x10000 if imm & 0x8000 else imm
        if op in LO_OPS and rt == reg and op not in (0x28, 0x29, 0x2b, 0x3f, 0x39):
            return None  # reg overwritten
    return None

def code_refs(elf, text_ranges):
    """text_ranges: sorted list of (vram start, vram end, fd index)."""
    starts = [r[0] for r in text_ranges]
    refs = []
    for s, e, fdi in text_ranges:
        hi = {}
        for a in range(s, e, 4):
            w, = struct.unpack_from('<I', elf, a - 0x100000 + 0x1000)
            op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31
            imm = w & 0xffff
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op == 0x0f:
                hi[rt] = imm << 16
                tgt = branch_target(elf, a - 4)
                if tgt is not None and s <= tgt < e:
                    # lui in a branch delay slot: the low half is at the target
                    lo = find_lo(elf, tgt, rt)
                    if lo is not None and section_of(((imm << 16) + lo) & 0xffffffff):
                        refs.append((((imm << 16) + lo) & 0xffffffff, fdi))
                continue
            if op == 0 and (w & 0x3f) in (0x21, 0x2d) and (rs in hi) != (rt in hi):
                hi[rd] = hi[rs] if rs in hi else hi[rt]
                continue
            if op in (0x09, 0x19, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2b, 0x31, 0x39, 0x37, 0x3f, 0x1e, 0x1f, 0x27):
                if rs == 28:
                    addr = (GP + simm) & 0xffffffff
                elif rs in hi:
                    addr = (hi[rs] + simm) & 0xffffffff
                else:
                    continue
                if section_of(addr):
                    refs.append((addr, fdi))
    return refs

def split(H, fds, elf, text_ranges):
    """Returns {section: [(start vram, fd index), ...]} in address order."""
    named = named_anchors(H, fds)
    named_addrs = sorted(set(a for a, _ in named))
    refs = code_refs(elf, text_ranges)
    anchors = list(named)
    for a, fdi in refs:
        if section_of(a) != 'rodata' or a % 8:
            continue  # objects start 8-aligned; anything else is a reference into one
        # unnamed data only: skip references into or near named objects
        k = bisect_right(named_addrs, a)
        below = named_addrs[k - 1] if k else None
        nxt = named_addrs[k] if k < len(named_addrs) else None
        if below is not None and section_of(below) == section_of(a) and a - below < 0x10:
            continue  # likely a field of a named object: owner is ambiguous
        anchors.append((a, fdi))
    result = {}
    for sec in SECTIONS:
        pts = sorted((a, i) for a, i in anchors if section_of(a) == sec)
        # collapse to runs of the same file; keep the file order seen first
        regions = []
        for a, i in pts:
            if not regions or regions[-1][1] != i:
                regions.append((a, i))
        result[sec] = regions
    return result
