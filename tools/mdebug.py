import struct, sys, json
def load(path):
    d=open(path,'rb').read()
    # find .mdebug section via ELF section headers
    shoff,=struct.unpack_from('<I',d,0x20); shentsize,shnum,shstrndx=struct.unpack_from('<HHH',d,0x2e)
    secs=[struct.unpack_from('<IIIIIIIIII',d,shoff+i*shentsize) for i in range(shnum)]
    strtab=secs[shstrndx][4]
    name=lambda o:d[strtab+o:d.index(b'\0',strtab+o)].decode()
    md=[s for s in secs if name(s[0])=='.mdebug'][0][4]
    h=struct.unpack_from('<hh'+'i'*23,d,md)
    keys='magic vstamp ilineMax cbLine cbLineOffset idnMax cbDnOffset ipdMax cbPdOffset isymMax cbSymOffset ioptMax cbOptOffset iauxMax cbAuxOffset issMax cbSsOffset issExtMax cbSsExtOffset ifdMax cbFdOffset crfd cbRfdOffset iextMax cbExtOffset'.split()
    H=dict(zip(keys,h))
    def s(off):
        return d[off:d.index(b'\0',off)].decode('latin1')
    fds=[]
    for i in range(H['ifdMax']):
        f=struct.unpack_from('<iiiiiiiiiihhiiiiIii',d,H['cbFdOffset']+i*72)
        fd=dict(zip('adr rss issBase cbSs isymBase csym ilineBase cline ioptBase copt ipdFirst cpd iauxBase caux rfdBase crfd bits cbLineOffset cbLine'.split(),f))
        fd['name']=s(H['cbSsOffset']+fd['issBase']+fd['rss']) if fd['rss']>=0 else ''
        syms=[]
        for j in range(fd['csym']):
            iss,val,bits=struct.unpack_from('<iiI',d,H['cbSymOffset']+(fd['isymBase']+j)*12)
            st=bits&0x3f; sc=(bits>>6)&0x1f; idx=bits>>12
            nm=s(H['cbSsOffset']+fd['issBase']+iss) if iss>=0 else ''
            syms.append((st,sc,idx,val,nm))
        fd['syms']=syms
        fds.append(fd)
    exts=[]
    for i in range(H['iextMax']):
        flags,ifd,iss,val,bits=struct.unpack_from('<HhiiI',d,H['cbExtOffset']+i*16)
        st=bits&0x3f; sc=(bits>>6)&0x1f
        exts.append((ifd,st,sc,val,s(H['cbSsExtOffset']+iss)))
    H['exts']=exts
    return H,fds
