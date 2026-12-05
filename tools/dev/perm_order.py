# usage: perm_gen.py game/name regex   -- hill-climb order of contiguous lines matching regex
import subprocess,sys,re
name=sys.argv[1]; pat=re.compile(sys.argv[2])
path='/tmp/zero2/src/'+name+'.c'
src=open(path).read().split('\n')
blocks=[];i=0
while i<len(src):
    if pat.match(src[i]):
        j=i
        while j<len(src) and pat.match(src[j]): j+=1
        if j-i>1: blocks.append((i,j))
        i=j
    else: i+=1
def score(s):
    open(path,'w').write('\n'.join(s))
    out=subprocess.run(['/tmp/ff2scripts/check.sh',name],capture_output=True,text=True).stdout
    return 0 if 'MATCH' in out else int(out.split()[1])
best=src[:];bs=score(best)
improved=True
while improved and bs>0:
    improved=False
    for (a,b) in blocks:
        for x in range(a,b):
            for y in range(a,b):
                if x==y: continue
                c=best[:]; l=c.pop(x); c.insert(y,l)
                sc=score(c)
                if sc<bs: best,bs=c,sc; improved=True; print(bs,flush=True)
score(best); print('final',bs)
