#!/bin/bash
# Quick check of one source file against the original, ignoring relocation values.
# The full build (tools/build.py) is the real test.
# usage: check.sh game/Name  -> compares src/game/Name.c to its range in the yaml
ROOT=$(cd "$(dirname "$0")/../.." && pwd); cd "$ROOT"
read S E < <(python3 -I - "$1" <<'PY'
import re,sys
y=open('config/us/ff2.us.yaml').read()
ents=[(int(a,16),p) for a,k,p in re.findall(r'- \[0x([0-9a-f]+), (asm|c), (\S+)\]',y)]
ends=[e[0] for e in ents[1:]]+[0x1628d0]
for (a,p),e in zip(ents,ends):
    if p==sys.argv[1]: print(hex(a-0x1000+0x100000), hex(e-0x1000+0x100000))
PY
)
tools/dev/cmp.sh tools/cc/ee-gcc2.96 src/$1.c $S $E -Iinclude
