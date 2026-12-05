#!/bin/bash
# usage: cmp.sh <compiler dir> <src.c> <start vram> <end vram> [extra flags]
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
CCDIR=$1; SRC=$2; S=$3; E=$4; shift 4
GCC=$(ls $CCDIR/bin/ee-gcc* $CCDIR/bin/*gcc 2>/dev/null | head -1)
$GCC -x c++ -O2 -G8 -S -o /tmp/cmp.s "$@" $SRC 2>/tmp/cmp.err || { head -5 /tmp/cmp.err; exit 1; }
$CCDIR/bin/ee-as -EL -G8 -o /tmp/cmp.o /tmp/cmp.s 2>>/tmp/cmp.err || { head -5 /tmp/cmp.err; exit 1; }
norm() { sed -E 's/^\s*[0-9a-f]+:\s+//; s/\.\.\.\./nop/; s/0x[0-9a-f]+|-?[0-9]+\(gp\)|<[^>]*>|\b[0-9a-f]{4,}\b//g; s/,-?[0-9]*$/,/; s/\s+/ /g; s/ +$//; s/,([0-9][0-9a-f]*|[b-f][0-9a-f]*|a[4-9a-f][0-9a-f]*|a[0-9a-f]{2,}) ?$/,/; s/^(jal|b|j) [0-9a-f]+ ?$/\1/' | grep -v '^\s*$'; }
mips-ps2-decompals-objdump -d --no-show-raw-insn /tmp/cmp.o | grep -E '^\s+[0-9a-f]+:' | norm > /tmp/cmp.mine
mips-ps2-decompals-objdump -d --no-show-raw-insn --start-address=$S --stop-address=$E $ROOT/SLUS_207.66 | grep -E '^\s+[0-9a-f]+:' | norm > /tmp/cmp.want
if diff -q /tmp/cmp.want /tmp/cmp.mine >/dev/null; then echo MATCH; else echo "DIFF $(diff /tmp/cmp.want /tmp/cmp.mine | grep -c '^[<>]') lines ($(wc -l </tmp/cmp.want) vs $(wc -l </tmp/cmp.mine))"; fi
