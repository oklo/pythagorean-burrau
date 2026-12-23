import glob,re,sys
d=sys.argv[1]; cov=[]
for f in glob.glob(d+'/tail_*.txt'):
    L=open(f).read().strip().splitlines()[-1]
    g=re.match(r'PASS j=(\d) m in \[(\d+),(\d+|inf)\]',L)
    if not g: print('NOT PASS',f,L[:80]); continue
    cov.append((int(g[1]),int(g[2]),10**9 if g[3]=='inf' else int(g[3])))
one=set()
for f in glob.glob(d+'/single_*.txt'):
    g=re.match(r'PASS m=(\d+) ',open(f).read())
    if g: one.add(int(g[1]))
    else: print('NOT PASS',f)
for f in glob.glob(d+'/exchange_m2_*.txt'):
    if open(f).read().strip().splitlines()[-1].startswith('PASS m=2:'): one.add(2)
    else: print('NOT PASS',f)
miss=[];both=[]
M=5000
for m in range(1,M):
    j=(4*m**3-m)%8
    if j not in(4,5,6,7): continue
    t=any(a==j and lo<=m<=hi for a,lo,hi in cov); s=m in one
    if not(t or s): miss.append(m)
    if t and s: both.append(m)
inf={a for a,lo,hi in cov if hi==10**9 and lo<M}
print('classes with an infinite range:',sorted(inf)); print('uncovered m:',miss,' covered twice:',both,' singles:',sorted(one))
