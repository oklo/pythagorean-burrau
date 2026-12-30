"""Check exact endpoint coverage and summarize rounded displays from referee_shoot."""
from pathlib import Path
import re

pattern=r'ok c\[(.*?),(.*?)\] side (.*?) steps (.*?) d2>=(.*?) H\[(.*?),(.*?)\] nz (.*?) acc>=(.*?) X\[(.*?),(.*?)\] V\[(.*?),(.*?)\] B<=(.*?) dX\[(.*?),(.*?)\] dV>=(.*?) norm<=(.*)'
runs={}
cert=[]
for line in Path("referee_shoot.log").read_text().splitlines():
    if line.startswith("panel"):
        i=int(line.split()[1])
        if line.endswith("certified"):cert.append(i)
        else:runs[i]=[]
    elif line.startswith("ok"):
        p=re.fullmatch(pattern,line)
        assert p
        runs[i].append(list(map(float,p.groups())))
    else:assert line.startswith(('split ','refine '))
assert cert==[0,1,2,3]
print("Ranges below summarize rounded displays. Tests in referee_shoot.cpp use the intervals before printing.")
for i,rows in runs.items():
    lo,hi,*cells=rows
    orient=[1,1,-1,1][i]
    assert lo[0]==lo[1] and hi[0]==hi[1] and lo[2]==-orient and hi[2]==orient
    edges=list(map(float,Path('panel-%d.log'%i).read_text().splitlines()[0].split()[1:]))
    x=lo[0]
    for a,b,side,*_ in cells:
        assert side==0 and a==x and a<b
        x=b
    assert x==hi[0] and edges==[lo[0],hi[0]]
    print('panel',i,'interval',lo[0],hi[0],'matches submitted endpoints',edges==[lo[0],hi[0]])
    print('cells',len(cells),'plus endpoints, accepted steps',int(sum(r[3] for r in rows)))
    print('min pole d^2, min acceleration at possible zeros',min(r[4] for r in rows),min(r[8] for r in rows))
    print('join H',min(r[5] for r in rows),max(r[6] for r in rows))
    print('endpoints X, V',lo[9:13],hi[9:13])
    print('X,V,B upper',min(r[9] for r in rows),max(r[10] for r in rows),max(max(abs(r[11]),abs(r[12])) for r in rows),max(r[13] for r in rows))
    print('min oriented X derivative, min V/X derivative ratio, max transverse/X derivative ratio',
          min(r[14] for r in rows),min(r[16]/r[15] for r in rows),max(r[17]/r[14] for r in rows))
