"""Independent finite coverage and integration driver. Run after compiling validate.cpp."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from contextlib import redirect_stdout
from io import StringIO
from fractions import Fraction
import subprocess
import re, hashlib
from bounds import boxes

release=[4,5,7,10,12,13,15,18,20,21,23,26,28]
singletons={4:(28,[180,72,56,45,40,32,26,22,19]),
            5:(31,[70,50,40,32,28]),
            6:(26,[95,65,50,40,32,26]),
            7:(29,[100,80,60,50,40,34])}
forever={4:(100,20,16),5:(70,22,12),6:(70,26,14),7:(70,32,20)}
jobs=[(j,a+8*i,a+8*i,n,1) for j,(a,counts) in singletons.items() for i,n in enumerate(counts)]
jobs.extend((j,a,0,n,k) for j,(a,n,k) in forever.items())
assert all((4*m**3-m)%8 in range(4,8) for m in release)
for r in (2,4,5,7):
    j=(4*r**3-r)%8
    for m in range(4,forever[j][0]):
        if m%8==r:
            assert m in release or any(j==a and u==v==m for a,u,v,_,_ in jobs)

def run(args):
    job,data=args
    j,m,n,ns,nx=job
    p=subprocess.run(['./validate'],input=data,text=True,capture_output=True,timeout=420)
    lines=p.stdout.splitlines()
    Path('checks/%d_%d_%d.txt'%(j,m,n)).write_text(p.stdout)
    if p.returncode:
        return ('FAILED',job,p.returncode,lines[-1:] or p.stderr[-300:])
    assert len(lines)==ns*nx
    return stats(job,lines)
def stats(job,lines):
    minima=[Fraction(10**20)]*3
    steps=0
    for i,line in enumerate(lines):
        prefix='box %d/%d'%(i+1,len(lines)) if job!='release' else 'release %d'%release[i]
        t=re.fullmatch(prefix+r' PASS steps=(\d+) s=\S+ dist2=(\S+) delta=(\S+) gap=(\S+) width=\S+',line)
        assert t and int(t[1])>0
        minima=[min(x,Fraction(v)) for x,v in zip(minima,t.groups()[1:])]
        steps+=int(t[1])
    assert min(minima)>0
    return (job,len(lines),steps,*map(float,minima))
def main():
    Path('checks').mkdir(exist_ok=True)
    tasks=[]
    for job in jobs:
        with redirect_stdout(StringIO()) as f:
            boxes(*job)
        data=f.getvalue()
        assert len(data.splitlines())==1+job[-1]*job[-2]
        tasks.append((job,data))
    with ThreadPoolExecutor(max_workers=4) as pool:
        result=[]
        for row in pool.map(run,tasks):
            print(row,flush=True)
            result.append(row)
    assert all(r[0]!='FAILED' for r in result)
    records=Path('releases.txt').read_text().splitlines()
    assert len(records)==len(release)
    print(stats('release',records))
    print('tails',sum(r[1] for r in result),'steps',sum(r[2] for r in result))
    files=[Path(s) for s in ('validate.cpp','bounds.py','sweep.py','validate','releases.txt','audit.txt')]
    files.extend(sorted(Path('checks').glob('*.txt')))
    Path('checks/SHA256SUMS').write_text(''.join(hashlib.sha256(f.read_bytes()).hexdigest()+'  '+str(f)+'\n' for f in files))
if __name__=='__main__': main()
