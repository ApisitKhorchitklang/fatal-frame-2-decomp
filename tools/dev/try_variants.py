import sys, subprocess, re
# usage: try.py game/name funcname variants_file  (variants separated by lines '----')
path, fn, vf = sys.argv[1:4]
src_p = f'src/{path}.c'
base = open(src_p).read()
# find function body by signature line containing fn( ... ) up to matching closing brace at col 0
m = re.search(r'^[^\n]*\b' + re.escape(fn) + r'\([^\n]*\)\n\{.*?^\}\n', base, re.S | re.M)
old = m.group(0)
best = None
for i, v in enumerate(open(vf).read().split('----\n')):
    open(src_p, 'w').write(base.replace(old, v.strip('\n') + '\n'))
    r = subprocess.run(['tools/dev/check.sh', path], capture_output=True, text=True).stdout.strip()
    d = subprocess.run(['diff', '/tmp/cmp.want', '/tmp/cmp.mine'], capture_output=True, text=True).stdout
    n = sum(1 for l in d.splitlines() if l[:1] in '<>' and l[2:] != 'nop')
    print(i, r, 'real diffs:', n)
    if best is None or n < best[0]:
        best = (n, v)
open(src_p, 'w').write(base.replace(old, best[1].strip('\n') + '\n'))
print('kept variant with', best[0], 'diffs')
