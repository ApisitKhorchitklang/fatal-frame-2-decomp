import subprocess,sys,re,random
name=sys.argv[1]; pat=re.compile(sys.argv[2]); seeds=int(sys.argv[3])
path='/tmp/zero2/src/'+name+'.c'
orig=open(path).read().split('\n')
blocks=[];i=0
while i<len(orig):
    if pat.match(orig[i]):
        j=i
        while j<len(orig) and pat.match(orig[j]): j+=1
        if j-i>1: blocks.append((i,j))
        i=j
    else: i+=1
def score(s):
    open(path,'w').write('\n'.join(s))
    out=subprocess.run(['/tmp/ff2scripts/check.sh',name],capture_output=True,text=True).stdout
    return 0 if 'MATCH' in out else int(out.split()[1])
gbest=(score(orig),orig)
for seed in range(seeds):
    random.seed(seed)
    cur=orig[:]
    for (a,b) in blocks:
        seg=cur[a:b]; random.shuffle(seg); cur[a:b]=seg
    bs=score(cur); improved=True
    while improved and bs>0:
        improved=False
        for (a,b) in blocks:
            for x in range(a,b):
                for y in range(a,b):
                    if x==y: continue
                    c=cur[:]; l=c.pop(x); c.insert(y,l)
                    sc=score(c)
                    if sc<bs: cur,bs=c,sc; improved=True
    print(seed,bs,flush=True)
    if bs<gbest[0]: gbest=(bs,cur)
    if bs==0: break
open(path,'w').write('\n'.join(gbest[1]))
print('final',gbest[0])
